# Network: sending a game's state to other programs

A running simulation may want to tell other programs what it is doing: a dashboard, a script, a second simulation. It may also want to listen to them. The usual way is a post office: a program in the middle takes in messages and passes each one on to whoever asked for it. This page shows how a game sends and receives such messages without ever making a frame wait, and what happens when the connection is lost.

## Table of contents

- [How messages travel](#how-messages-travel)
- [One frame with a client](#one-frame-with-a-client)
- [When the connection is lost](#when-the-connection-is-lost)
- [When there is too much](#when-there-is-too-much)
- [Leaving](#leaving)
- [Testing without a network](#testing-without-a-network)
- [Invariants and contracts](#invariants-and-contracts)
- [Changing and testing the library](#changing-and-testing-the-library)

[Project overview](Project-overview) · [Documentation index](Home)

Subpages: [The broker inside a program](Engine-network-broker) · [Packets and topics](Engine-network-packets)

## How messages travel

The program in the middle is called a *broker*, and the language spoken with it is MQTT, here version 3.1.1. Every message has a *topic*, a name with levels such as `floor/robot/7`. A program *subscribes* to the topics it wants, and may use a pattern: `floor/robot/+` is every robot.

```mermaid
flowchart LR
    Game["Your game:<br/>a client"] <-->|"floor/robot/7"| Broker
    Broker <--> Dashboard["A dashboard:<br/>a client"]
    Broker <--> Script["A script:<br/>a client"]
```

*Takeaway:* the programs do not know each other. Each knows only the broker and the topics.

Two more ideas come back on these pages. A *retained* message is kept by the broker, one per topic, and given to everyone who subscribes later, so a newcomer sees the last state at once. Publishing an empty text on that topic removes it. A *last will* is a message that a client hands over in advance; the broker sends it when that client disappears without saying goodbye.

The library is `Kinetra::Network`, namespace `kinetra::mqtt`. It has no thread, uses no other library, and needs no window. The broker can be any that speaks MQTT 3.1.1, such as Mosquitto, or [the small one in this library](Engine-network-broker).

## One frame with a client

A frame loop cannot stop to wait for an answer from the network. So all the work with the connection happens in one call, `poll(now)`, which does what is possible at that moment and returns:

```cpp
using namespace kinetra::mqtt;

Client client{ClientOptions{
    .host = "192.168.0.10",
    .client_id = "floor",
    .will = Will{.topic = "floor/online", .payload = "0", .retain = true}}};
client.subscribe("floor/command/#");

// once per frame
for (const Message &message : client.poll(std::chrono::steady_clock::now()))
    handle(message);
client.publish({.topic = "floor/robot/7", .payload = "driving", .retain = true});
```

Poll once, handle what it returned, then publish. What you publish leaves at the *next* `poll`. Subscribe whenever you like, also before there is a connection, and as often as you like: each pattern is asked for once per connection.

The host is an IPv4 address or `localhost`. Any other name is refused with an exception, because looking up a name can hold a frame.

You pass the time in yourself. The library has no clock of its own, so a test can let ten seconds pass without waiting for them.

## When the connection is lost

The client tries again by itself. The pause between attempts doubles from half a second to thirty seconds, and starts small again only after a connection that lasted at least thirty. Your subscriptions are repeated on the new connection.

Your messages are not. While there is no connection, `publish` returns `false` and keeps nothing, because an old state is worth nothing later. A new broker may also have forgotten what it retained. So watch `connections()`, which goes up at each new connection, and send your whole state again when it does:

```cpp
if (client.connections() != seen) {
    seen = client.connections();
    publish_everything(client);
}
```

A broker can also fall silent without closing anything. When nothing was sent or nothing came in for `keep_alive` (15 seconds), the client asks for a sign of life. If none comes within `reply_timeout` (5 seconds), it treats the connection as lost. `problem()` tells in words what went wrong last.

## When there is too much

**Too much to send.** What the connection cannot take yet waits in a backlog of at most `max_backlog_bytes` (1 MiB). When a message no longer fits, that newest message is refused: `publish` returns `false` and `dropped()` counts it. What was accepted before stays whole and in order. Send a newer state in a later frame.

**Too much coming in.** One `poll` reads and writes about 256 KiB each at most, so a flood spreads over several frames. A message above `max_packet_bytes` (64 KiB) is skipped and counted in `oversized()`, and the connection stays. Otherwise one large retained message would keep the client out forever.

## Leaving

There are two ways to go, and they mean different things to the others.

**Destroy the client** and it is gone without a word, so the broker sends its last will. That is the safe default: a program that crashes is reported in the same way.

**Say goodbye** with `disconnect()`, and no will is sent. The call only starts it. Keep polling until `state()` is `ClientState::closed`; each `poll` sends what was still waiting, then the goodbye, and then waits for the broker to close. `left_cleanly()` tells whether that worked. A broker that does not cooperate is given up after `reply_timeout`.

## Testing without a network

Rules such as "send everything again after a new connection" should not need a real network in their test. `Client` therefore shares an interface, `Messenger`, with a stand-in that lives in memory. Write your code against `Messenger`:

```cpp
MemoryBus bus;
MemoryMessenger game{bus};
MemoryMessenger dashboard{bus};
dashboard.subscribe("floor/#");
game.publish({.topic = "floor/robot/7", .payload = "driving"});
// dashboard.poll(now) returns the message
```

A `MemoryMessenger` is connected from the start. `drop()` plays a lost connection, will included, and `restore()` a new one. `MemoryBus::retained(topic)` shows what is kept. The bus must outlive its messengers.

In a browser this stand-in works, but there is no TCP there: the constructors of `Client` and `Broker` throw `std::runtime_error`.

## Invariants and contracts

- `poll` never waits, and nothing is sent or received outside it.
- A message is delivered at most once (MQTT's *QoS 0*). There is no confirmation and nothing is sent again, so what was under way when a connection breaks may be lost.
- A new subscription is sent before any message published after it.
- Time that runs backwards counts as time that stands still.
- A wrong topic, pattern or option throws `std::invalid_argument`: that is a mistake of the program. What comes from the network never throws; it ends the connection, with the reason in `problem()`.
- There is no option for a user name or a password, and nothing is encrypted.

On a link so slow that the system's own send buffer takes longer than `reply_timeout` to empty, a healthy broker can be taken for a dead one. Give a larger `reply_timeout` there.

## Changing and testing the library

**What differs per system belongs in one file,** [tcp.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/network/tcp.cpp). The [port of Control](Engine-control-connecting#the-socket) uses it too, so a change there also runs [Control's suites](Engine-control-tests#tests).

| Suite | What it guards |
| --- | --- |
| `kinetra_mqtt_packet` | Every packet both ways, cut-off and damaged bytes, topics |
| `kinetra_mqtt_client` | The client against a scripted broker: timeouts, pauses, full backlogs, leaving |
| `kinetra_mqtt_broker` | The broker against scripted clients, and each of its limits |
| `kinetra_mqtt_memory` | The stand-in keeps the same rules |
| `kinetra_mqtt_mosquitto` | Both sides against the real Mosquitto and its tools; not on Windows |

The last suite exists because our own client and broker could share a mistake. Without Mosquitto installed its cases are listed as skipped. Set `KINETRA_REQUIRE_MOSQUITTO` and a missing Mosquitto is a failure, as in CI.

```sh
ctest --preset dev -R '^kinetra_mqtt'
```

The headers are in [include/kinetra/network](https://github.com/SMB-M87/Kinetra/tree/main/include/kinetra/network).
