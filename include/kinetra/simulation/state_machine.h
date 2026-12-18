#pragma once

#include <concepts>
#include <cstddef>
#include <list>
#include <stdexcept>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>

namespace kinetra {

struct NoMemory {};

template <class State>
concept StateWithMemory = requires(State &state) {
    typename State::Memory;
    requires std::same_as<std::remove_cvref_t<decltype(state.memory)>, typename State::Memory>;
};

namespace detail {
template <class State> struct MemoryOf {
    using type = NoMemory;
};
template <StateWithMemory State> struct MemoryOf<State> {
    using type = typename State::Memory;
};

template <class T, class... Ts> constexpr std::size_t count_of = (std::size_t{std::same_as<T, Ts>} + ... + 0);

template <class T, class First, class... Rest> constexpr std::size_t index_in() {
    if constexpr (std::same_as<T, First>)
        return 0;
    else
        return 1 + index_in<T, Rest...>();
}

template <class... Ts> constexpr bool distinct = ((count_of<Ts, Ts...> == 1) && ...);
}

template <class State> using memory_of = typename detail::MemoryOf<State>::type;

template <class State>
concept MachineState = std::is_object_v<State> && std::is_nothrow_move_constructible_v<State> &&
                       std::is_nothrow_move_assignable_v<State>;

template <MachineState... States>
    requires(sizeof...(States) > 0 && detail::distinct<States...>)
class StateMachine {
  public:
    static constexpr std::size_t size = sizeof...(States);
    template <class State>
        requires(detail::count_of<State, States...> == 1)
    static constexpr std::size_t index_of = detail::index_in<State, States...>();

    StateMachine()
        requires std::default_initializable<std::tuple_element_t<0, std::tuple<States...>>>
    = default;
    template <class Initial>
        requires(detail::count_of<Initial, States...> == 1)
    explicit StateMachine(Initial initial) : state_(std::in_place_type<Initial>, std::move(initial)) {}

    template <class Next, class Context, class... Args>
        requires(detail::count_of<Next, States...> == 1) && std::constructible_from<Next, Args...>
    Next &change(Context &context, Args &&...args) {
        if (changing_)
            throw std::logic_error("kinetra::StateMachine: a hook changed the state");
        Next next(std::forward<Args>(args)...);
        const ChangeScope scope{changing_};
        std::visit([&](auto &leaving) { exit_hook(leaving, context); }, active());
        std::visit([&](auto &leaving) { keep_memory(leaving); }, active());
        give_memory(next);
        Next &entered = install<Next>(std::move(next));
        enter_hook(entered, context);
        return entered;
    }

    template <class Visitor> decltype(auto) visit(Visitor &&visitor) {
        const VisitScope scope{*this};
        return std::visit(std::forward<Visitor>(visitor), active());
    }
    template <class Visitor> decltype(auto) visit(Visitor &&visitor) const {
        const VisitScope scope{*this};
        return std::visit(std::forward<Visitor>(visitor), active());
    }

    template <class State>
        requires(detail::count_of<State, States...> == 1)
    bool is() const {
        return std::holds_alternative<State>(active());
    }
    std::size_t index() const { return active().index(); }
    template <class State>
        requires(detail::count_of<State, States...> == 1)
    State *get_if() {
        return std::get_if<State>(&active());
    }
    template <class State>
        requires(detail::count_of<State, States...> == 1)
    const State *get_if() const {
        return std::get_if<State>(&active());
    }

    template <StateWithMemory State>
        requires(detail::count_of<State, States...> == 1)
    typename State::Memory &memory() {
        if (auto *state = get_if<State>())
            return state->memory;
        return std::get<index_of<State>>(memories_);
    }
    template <StateWithMemory State>
        requires(detail::count_of<State, States...> == 1)
    const typename State::Memory &memory() const {
        if (const auto *state = get_if<State>())
            return state->memory;
        return std::get<index_of<State>>(memories_);
    }

  private:
    using Variant = std::variant<States...>;

    struct Depth {
        int value = 0;
        Depth() = default;
        Depth(const Depth &) noexcept {}
        Depth &operator=(const Depth &) noexcept { return *this; }
    };

    struct VisitScope {
        const StateMachine &machine;
        explicit VisitScope(const StateMachine &owner) : machine(owner) { ++machine.visits_.value; }
        ~VisitScope() {
            if (--machine.visits_.value == 0 && !machine.entered_.empty())
                const_cast<StateMachine &>(machine).settle();
        }
        VisitScope(const VisitScope &) = delete;
        VisitScope &operator=(const VisitScope &) = delete;
    };

    struct ChangeScope {
        bool &changing;
        explicit ChangeScope(bool &flag) : changing(flag) { changing = true; }
        ~ChangeScope() { changing = false; }
        ChangeScope(const ChangeScope &) = delete;
        ChangeScope &operator=(const ChangeScope &) = delete;
    };

    Variant &active() { return entered_.empty() ? state_ : entered_.back(); }
    const Variant &active() const { return entered_.empty() ? state_ : entered_.back(); }

    template <class Next> Next &install(Next &&next) {
        static_assert(!std::is_reference_v<Next>);
        if (visits_.value > 0)
            return std::get<Next>(entered_.emplace_back(std::in_place_type<Next>, std::move(next)));
        entered_.clear();
        return state_.template emplace<Next>(std::move(next));
    }

    void settle() noexcept {
        state_ = std::move(entered_.back());
        entered_.clear();
    }

    template <class State> void keep_memory(State &state) {
        if constexpr (StateWithMemory<State>)
            std::get<index_of<State>>(memories_) = std::move(state.memory);
    }
    template <class State> void give_memory(State &state) {
        if constexpr (StateWithMemory<State>)
            state.memory = std::move(std::get<index_of<State>>(memories_));
    }

    template <class State, class Context> static void enter_hook(State &state, Context &context) {
        if constexpr (requires { state.on_enter(context); })
            state.on_enter(context);
        else if constexpr (requires { state.on_enter(); })
            state.on_enter();
        else
            static_assert(
                !requires { &State::on_enter; },
                "kinetra::StateMachine: on_enter must take the context passed to change(), or nothing");
    }
    template <class State, class Context> static void exit_hook(State &state, Context &context) {
        if constexpr (requires { state.on_exit(context); })
            state.on_exit(context);
        else if constexpr (requires { state.on_exit(); })
            state.on_exit();
        else
            static_assert(
                !requires { &State::on_exit; },
                "kinetra::StateMachine: on_exit must take the context passed to change(), or nothing");
    }

    Variant state_;
    std::list<Variant> entered_;
    std::tuple<memory_of<States>...> memories_;
    mutable Depth visits_;
    bool changing_ = false;
};

}
