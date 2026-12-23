#include <kinetra/network/detail/tcp.h>
#include <kinetra/network/mqtt_broker.h>
#include <kinetra/network/mqtt_client.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cerrno>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <fcntl.h>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <memory>
#include <optional>
#include <ranges>
#include <spawn.h>
#include <sstream>
#include <string>
#include <string_view>
#include <sys/wait.h>
#include <system_error>
#include <thread>
#include <unistd.h>
#include <utility>
#include <vector>

extern char **environ;

using namespace std::chrono_literals;
using namespace kinetra::mqtt;

namespace {

namespace fs = std::filesystem;
using Names = std::vector<std::string>;
using Arguments = std::vector<std::string>;

std::optional<std::string> program(const std::string &name) {
    const char *path = std::getenv("PATH");
    std::istringstream folders(std::string(path ? path : "") +
                               ":/usr/sbin:/usr/local/sbin:/opt/homebrew/sbin");
    for (std::string folder; std::getline(folders, folder, ':');) {
        const auto file = fs::path(folder) / name;
        if (!folder.empty() && ::access(file.c_str(), X_OK) == 0)
            return file.string();
    }
    return std::nullopt;
}

bool mosquitto_installed() {
    for (const auto *name : {"mosquitto", "mosquitto_sub", "mosquitto_pub"}) {
        if (program(name))
            continue;
        if (std::getenv("KINETRA_REQUIRE_MOSQUITTO"))
            FAIL("KINETRA_REQUIRE_MOSQUITTO is set, but this program was not found: ", name);
        MESSAGE("left out: Mosquitto is not installed (no ", name, ")");
        return false;
    }
    return true;
}

class Folder {
  public:
    Folder() {
        auto name = (fs::temp_directory_path() / "kinetra-mosquitto-XXXXXX").string();
        REQUIRE(::mkdtemp(name.data()) != nullptr);
        path_ = name;
    }
    ~Folder() {
        std::error_code ignored;
        fs::remove_all(path_, ignored);
    }
    Folder(const Folder &) = delete;
    Folder &operator=(const Folder &) = delete;

    fs::path file(const std::string &name) const { return path_ / name; }
    fs::path next_file() { return file("output-" + std::to_string(++files_)); }

  private:
    fs::path path_{};
    int files_{};
};

class Process {
  public:
    Process(const std::string &name, Arguments arguments, fs::path output) : output_(std::move(output)) {
        const auto file = program(name);
        REQUIRE(file.has_value());
        arguments.insert(arguments.begin(), *file);
        std::vector<char *> words;
        for (auto &argument : arguments)
            words.push_back(argument.data());
        words.push_back(nullptr);
        posix_spawn_file_actions_t actions;
        REQUIRE(::posix_spawn_file_actions_init(&actions) == 0);
        ::posix_spawn_file_actions_addopen(&actions, STDIN_FILENO, "/dev/null", O_RDONLY, 0);
        ::posix_spawn_file_actions_addopen(&actions, STDOUT_FILENO, output_.c_str(),
                                           O_WRONLY | O_CREAT | O_TRUNC, 0600);
        ::posix_spawn_file_actions_adddup2(&actions, STDOUT_FILENO, STDERR_FILENO);
        const int problem = ::posix_spawn(&id_, file->c_str(), &actions, nullptr, words.data(), environ);
        ::posix_spawn_file_actions_destroy(&actions);
        REQUIRE(problem == 0);
        running_ = true;
    }
    ~Process() { kill(); }
    Process(const Process &) = delete;
    Process &operator=(const Process &) = delete;

    bool running() {
        int status = 0;
        if (running_ && ::waitpid(id_, &status, WNOHANG) == id_)
            ended(status);
        return running_;
    }
    void kill() {
        if (!running())
            return;
        ::kill(id_, SIGKILL);
        int status = 0;
        while (::waitpid(id_, &status, 0) < 0 && errno == EINTR) {
        }
        ended(status);
    }
    int exit_code() const { return exit_code_; }
    std::string output() const {
        std::ifstream file(output_, std::ios::binary);
        return {std::istreambuf_iterator<char>(file), {}};
    }

  private:
    void ended(int status) {
        running_ = false;
        exit_code_ = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
    }

    fs::path output_;
    pid_t id_{};
    int exit_code_ = -1;
    bool running_{};
};

ClientOptions client_options(std::string identifier, std::uint16_t port) {
    ClientOptions options;
    options.port = port;
    options.client_id = std::move(identifier);
    options.first_pause = 20ms;
    options.longest_pause = 100ms;
    return options;
}

struct Listener {
    explicit Listener(ClientOptions options) : client(std::move(options)) {}

    void poll() {
        for (auto &message : client.poll(std::chrono::steady_clock::now() + ahead))
            heard.push_back(std::move(message));
    }
    bool has(const Message &message) const { return std::ranges::find(heard, message) != heard.end(); }

    Client client;
    std::vector<Message> heard{};
    std::chrono::seconds ahead{};
};

void wait_for(std::string_view what, const std::function<void()> &poll, const std::function<bool()> &done) {
    const auto deadline = std::chrono::steady_clock::now() + 20s;
    while (!done()) {
        if (std::chrono::steady_clock::now() >= deadline)
            FAIL("waited in vain for: ", what);
        poll();
        std::this_thread::yield();
    }
}

std::uint16_t free_port() {
    const kinetra::tcp::Library library;
    return kinetra::tcp::Socket::listen(0, 1).port();
}

struct Mosquitto {
    Folder folder{};
    std::uint16_t port = free_port();
    std::unique_ptr<Process> process{};

    void start() {
        const auto settings = folder.file("mosquitto.conf");
        std::ofstream(settings) << "listener " << port
                                << " 127.0.0.1\nallow_anonymous true\npersistence false\nlog_type all\n";
        process =
            std::make_unique<Process>("mosquitto", Arguments{"-c", settings.string()}, folder.next_file());
    }

    std::ptrdiff_t log_count(std::string_view text) const {
        const auto log = process->output();
        std::ptrdiff_t count = 0;
        for (auto at = log.find(text); at != std::string::npos; at = log.find(text, at + 1))
            ++count;
        return count;
    }
};

struct OurBroker {
    Folder folder{};
    Broker broker{BrokerOptions{.port = 0}};
    Listener watcher{client_options("watcher", broker.port())};

    OurBroker() {
        watcher.client.subscribe("#");
        until("our own client", [&] {
            watcher.client.publish({"ready", "", false});
            return !watcher.heard.empty();
        });
    }

    void poll() {
        broker.poll(std::chrono::steady_clock::now());
        watcher.poll();
    }
    void until(std::string_view what, const std::function<bool()> &done) {
        wait_for(what, [&] { poll(); }, done);
    }
    std::unique_ptr<Process> run(const std::string &name, Arguments arguments) {
        for (const auto &word :
             {std::to_string(broker.port()), std::string("-p"), std::string("127.0.0.1"), std::string("-h")})
            arguments.insert(arguments.begin(), word);
        return std::make_unique<Process>(name, std::move(arguments), folder.next_file());
    }
    void publish(Arguments arguments) {
        const auto sender = run("mosquitto_pub", std::move(arguments));
        until("mosquitto_pub to end", [&] { return !sender->running(); });
        CHECK_MESSAGE(sender->exit_code() == 0, sender->output());
    }
    bool knows(const std::string &identifier) const {
        return std::ranges::count(broker.identifiers(), identifier) == 1;
    }
};

}

TEST_CASE("our client works with Mosquitto: messages, retained ones, a last will and a new start") {
    if (!mosquitto_installed())
        return;
    Mosquitto mosquitto;
    auto options = client_options("plant", mosquitto.port);
    options.will = Will{"plant/status", "gone", Qos::at_most_once, true};
    auto plant = std::make_unique<Listener>(options);
    Listener bidder(client_options("bidder", mosquitto.port));
    bidder.client.subscribe("plant/#");
    plant->client.subscribe("job/+/bid/+");
    const auto until = [&](std::string_view what, const std::function<bool()> &done) {
        const auto poll = [&] {
            if (!mosquitto.process->running())
                FAIL(mosquitto.process->output());
            if (plant)
                plant->poll();
            bidder.poll();
        };
        wait_for(what, poll, done);
    };

    for (std::size_t start = 1; start <= 2; ++start) {
        CAPTURE(start);
        mosquitto.start();
        until("both connections",
              [&] { return plant->client.connections() == start && bidder.client.connections() == start; });
        plant->heard.clear();
        bidder.heard.clear();
        until("a bid", [&] {
            bidder.client.publish({"job/1/bid/2", R"({"v": 1})", false});
            return !plant->heard.empty();
        });
        CHECK(plant->heard.front() == Message{"job/1/bid/2", R"({"v": 1})", false});
        CHECK(plant->client.publish({"plant/status", "online", true}));
        const std::string bulk(60'000, 'x');
        CHECK(plant->client.publish({"plant/bulk", bulk, false}));
        until("the bulk", [&] { return bidder.has({"plant/bulk", bulk, false}); });
        CHECK(std::ranges::any_of(bidder.heard, [](const Message &message) {
            return message.topic == "plant/status" && message.payload == "online";
        }));
        if (start == 1) {
            mosquitto.process->kill();
            wait_for(
                "a lost broker",
                [&] {
                    plant->poll();
                    bidder.poll();
                },
                [&] { return !plant->client.connected() && !bidder.client.connected(); });
        }
    }

    Listener late(client_options("late", mosquitto.port));
    late.client.subscribe("plant/#");
    until("the retained status", [&] {
        late.poll();
        return !late.heard.empty();
    });
    CHECK(late.heard == std::vector<Message>{{"plant/status", "online", true}});

    bidder.heard.clear();
    plant.reset();
    until("the last will", [&] { return !bidder.heard.empty(); });
    CHECK(bidder.heard == std::vector<Message>{{"plant/status", "gone", false}});
}

TEST_CASE("Mosquitto answers our client's pings, and its goodbye leaves no will") {
    if (!mosquitto_installed())
        return;
    Mosquitto mosquitto;
    mosquitto.start();
    auto options = client_options("mover", mosquitto.port);
    options.keep_alive = 60s;
    options.reply_timeout = 1h;
    options.will = Will{"will", "gone", Qos::at_most_once, false};
    Listener mover(options);
    Listener watcher(client_options("watcher", mosquitto.port));
    watcher.client.subscribe("#");
    const auto poll = [&] {
        mover.poll();
        watcher.poll();
    };
    wait_for("the connections", poll, [&] { return mover.client.connected() && watcher.client.connected(); });
    for (std::ptrdiff_t ping = 1; ping <= 3; ++ping) {
        CAPTURE(ping);
        INFO("mover: ", mover.client.connections(), " connections, problem: ", mover.client.problem(),
             "\nMosquitto: ", mosquitto.process->output());
        mover.ahead += options.keep_alive;
        wait_for("a ping and its answer", poll,
                 [&] { return mosquitto.log_count("Sending PINGRESP to mover") >= ping; });
    }
    CHECK(mover.client.connections() == 1);
    CHECK(mover.client.connected());
    mover.client.disconnect();
    wait_for("the end of the client", poll, [&] { return mover.client.state() == ClientState::closed; });
    CHECK(mover.client.left_cleanly());
    wait_for("a later message", poll, [&] {
        watcher.client.publish({"later", "", false});
        return watcher.has({"later", "", false});
    });
    CHECK_FALSE(watcher.has({"will", "gone", false}));
}

TEST_CASE("mosquitto_pub reaches our broker with QoS 0 and 1, retained and cleared") {
    if (!mosquitto_installed())
        return;
    OurBroker ours;
    ours.publish({"-t", "a", "-m", "zero"});
    ours.publish({"-t", "a", "-m", "one", "-q", "1"});
    ours.publish({"-t", "kept", "-m", "state", "-q", "1", "-r"});
    ours.until("the messages", [&] { return ours.watcher.has({"kept", "state", false}); });
    CHECK(ours.watcher.has({"a", "zero", false}));
    CHECK(ours.watcher.has({"a", "one", false}));
    CHECK(ours.broker.retained() == 1);
    ours.publish({"-t", "kept", "-n", "-r"});
    ours.until("the empty message", [&] { return ours.watcher.has({"kept", "", false}); });
    CHECK(ours.broker.retained() == 0);
    CHECK(ours.broker.dropped() == 0);
}

TEST_CASE("mosquitto_pub with QoS 2 loses the connection and its message goes nowhere") {
    if (!mosquitto_installed())
        return;
    OurBroker ours;
    const auto sender = ours.run("mosquitto_pub", {"-i", "exact", "-t", "a", "-m", "two", "-q", "2"});
    ours.until("a dropped sender", [&] { return ours.broker.dropped() > 0; });
    CHECK(ours.broker.problem() == "exact: QoS 2 is not supported");
    sender->kill();
    ours.until("only our own client", [&] { return ours.broker.identifiers() == Names{"watcher"}; });
    ours.publish({"-t", "a", "-m", "after"});
    ours.until("the later message", [&] { return ours.watcher.has({"a", "after", false}); });
    CHECK_FALSE(ours.watcher.has({"a", "two", false}));
}

TEST_CASE("mosquitto_sub hears retained and live messages from our broker, whatever QoS it asks for") {
    if (!mosquitto_installed())
        return;
    for (const auto *qos : {"0", "1", "2"}) {
        CAPTURE(qos);
        OurBroker ours;
        ours.watcher.client.publish({"plant/status", "online", true});
        const auto reader = ours.run("mosquitto_sub", {"-i", "reader", "-t", "plant/#", "-t", "job/+/open",
                                                       "-q", qos, "-C", "3", "-F", "%r %q %t %p"});
        ours.until("the retained message", [&] { return !reader->output().empty(); });
        CHECK(ours.broker.identifiers() == Names{"watcher", "reader"});
        ours.watcher.client.publish({"elsewhere", "no", false});
        ours.watcher.client.publish({"job/7/open", "station 3", false});
        ours.publish({"-t", "plant/a", "-m", "last", "-q", "1"});
        ours.until("mosquitto_sub to end", [&] { return !reader->running(); });
        CHECK(reader->exit_code() == 0);
        CHECK(reader->output() == "1 0 plant/status online\n0 0 job/7/open station 3\n0 0 plant/a last\n");
        CHECK(ours.broker.dropped() == 0);
    }
}

TEST_CASE("the last will of a mosquitto_sub that is killed goes out, and none after a normal end") {
    if (!mosquitto_installed())
        return;
    OurBroker ours;
    const Arguments with_will{"-i", "reader", "-t", "x", "--will-topic", "will", "--will-payload", "gone"};
    const auto killed = ours.run("mosquitto_sub", with_will);
    ours.until("mosquitto_sub", [&] { return ours.knows("reader"); });
    killed->kill();
    ours.until("the will", [&] { return ours.watcher.has({"will", "gone", false}); });
    ours.watcher.heard.clear();

    auto ending = with_will;
    ending.insert(ending.end(), {"-E"});
    const auto ended = ours.run("mosquitto_sub", ending);
    ours.until("mosquitto_sub to end", [&] { return !ended->running(); });
    CHECK(ended->exit_code() == 0);
    ours.until("only our own client", [&] { return ours.broker.identifiers() == Names{"watcher"}; });
    ours.publish({"-t", "later", "-m", "x"});
    ours.until("the later message", [&] { return ours.watcher.has({"later", "x", false}); });
    CHECK_FALSE(ours.watcher.has({"will", "gone", false}));
}

TEST_CASE("a mosquitto_sub that speaks an older MQTT is told that our broker does not") {
    if (!mosquitto_installed())
        return;
    OurBroker ours;
    const auto reader = ours.run("mosquitto_sub", {"-V", "mqttv31", "-i", "old", "-t", "x"});
    ours.until("mosquitto_sub to end", [&] { return !reader->running(); });
    CHECK(reader->exit_code() != 0);
    CHECK_MESSAGE(reader->output().find("rotocol version") != std::string::npos, reader->output());
}
