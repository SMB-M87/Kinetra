# Hosting a message broker inside a program

Programs that exchange messages need a broker in the middle, and normally somebody has to install one. A game that only wants to show its state to a dashboard on the same computer can host a small one itself. This page shows how to do that, which limits keep it from holding up a frame, and when a message can get lost.

## Table of contents

- [Starting one](#starting-one)
- [What it tells you](#what-it-tells-you)
- [What it passes on](#what-it-passes-on)
- [Its limits](#its-limits)
- [When a receiver cannot keep up](#when-a-receiver-cannot-keep-up)
- [Taking over a name](#taking-over-a-name)
- [What to know before you use it](#what-to-know-before-you-use-it)

[Network](Engine-network) · [Documentation index](Home)

## Starting one

```cpp
using namespace kinetra::mqtt;

Broker broker{BrokerOptions{.port = 1883}};
Client client{ClientOptions{.port = broker.port()}};

// once per frame
broker.poll(now);
for (const Message &message : client.poll(now))
    handle(message);
```

Like [the client](Engine-network#one-frame-with-a-client), the broker has no thread: `poll(now)` does what is possible and never waits. A program that hosts it and also wants to talk uses an ordinary `Client` to its own computer, and polls both.

It listens on 127.0.0.1 only, so no other computer can reach it. Port 0 picks a free port, and `port()` tells which. If the port is taken the constructor throws `std::runtime_error` with a text you can show: "The MQTT broker cannot listen on port 1883: the port is in use or not allowed".

## What it tells you

- `connected()` and `identifiers()` give the clients in the order they came. The program's own client is among them, so leave it out of a list of listeners.
- `problem()` is the last thing that went wrong, with the name of the client.
- `dropped()` counts the clients that the broker refused or dropped. One that broke off by itself is not among them.
- `retained()` is the number of messages it keeps.

A name comes from outside. It may be long or hold odd characters, so shorten and clean it before you draw it. A client that gives no name gets one, such as `client-1`. That name changes when another client asks for it.

## What it passes on

Every message is delivered at most once, without a confirmation from the receiver (*QoS 0*). A client that asks for more when it subscribes is told that it gets 0. A message sent with QoS 1 is confirmed to its sender and passed on with 0. That confirmation says that the broker has the message, not that anyone received it. A message with QoS 2 closes the connection.

The broker keeps no session for a client that comes back, and tells it so. A user name and password are accepted and ignored.

## Its limits

A broker takes in whatever others send, so without limits one client could fill the memory or hold a frame. All but the last two rows are fields of `BrokerOptions`.

| Limit | Default | At the limit |
| --- | --- | --- |
| `max_clients` | 64 | A new client is refused as "server unavailable" |
| `max_packet_bytes` | 64 KiB | The sender is dropped |
| `max_subscriptions`, per client | 64 | That subscription is refused; the others stand |
| `max_retained`, `max_retained_bytes` | 1024, 512 KiB | The message is passed on but not kept |
| `max_backlog_bytes`, per client | 1 MiB | The receiver is dropped |
| `reply_timeout` | 5 s | A client that sends no connect, or takes nothing in, is dropped |
| `max_greeting` | 16 | More new connections wait their turn |
| `max_work_per_poll` | 1 MiB | The rest waits for the next `poll`, and another client goes first |

A client also names its own *keep-alive*: how often it promises to be heard. One that is silent for more than one and a half times that long is dropped. *Dropped* means that its connection closes and its last will goes out.

A retained message that is not kept also removes the older one on its topic. An old state that looks current is worse than none.

After a long standstill of the program every client looks late. So a client is dropped only when two polls in a row find it late, which gives it a turn first.

## When a receiver cannot keep up

Suppose one program sends faster than another reads. The two ends are treated differently.

```mermaid
flowchart LR
    Sender -->|"slowed down"| Broker["Broker:<br/>1 MiB of work per poll"]
    Broker --> Backlog["Backlog of<br/>one receiver"]
    Backlog -->|"dropped when full"| Receiver
```

*Takeaway:* a fast sender is slowed down, a slow receiver is dropped, and the other receivers get everything.

The broker takes in a limited amount per `poll` and leaves the rest waiting in the connection, so the sender simply gets on more slowly. A receiver whose backlog is full is dropped, and what was in the backlog is lost. Leaving out single messages without a word would be worse: the receiver would go on with a wrong picture.

The receiver sees its connection close, and the hosting program sees it in `dropped()` and `problem()`. **The sender gets no sign of it**, also not with QoS 1.

**On Windows this can hit a receiver that does read on every poll.** In a burst of large messages one `poll` can take in more than Windows moves to the receiver before the next, and the backlog fills. It was seen with messages of 400 kB sent in a tight loop and a backlog of 2 MiB: the receiver was dropped after 12 of 40. How large a burst is safe is not measured. Small messages a few times per second are far away from it. If you send megabytes within a few frames, spread them out or raise `max_backlog_bytes`.

## Taking over a name

A program that restarts comes back under the same name, perhaps before the broker noticed that the old one left. The newcomer then takes the place of the old connection. First the broker reads what the old one had still sent, a goodbye included, so its last messages count and its will does not go out by mistake. It waits for that at most half of `reply_timeout`, so that the newcomer hears its answer before it gives up.

## What to know before you use it

- **Destroying the broker sends no last wills.** Its clients see a lost connection.
- **Retained messages live in memory only.** Publish your state again when [`connections()`](Engine-network#when-the-connection-is-lost) goes up.
- **Many patterns against many topics cost time.** Sixty-four deep patterns against 1024 deep retained topics took roughly a quarter of a second in one `poll`.
- **`max_backlog_bytes` is at least twice** `max_packet_bytes` and twice `max_retained_bytes`; otherwise the constructor throws `std::invalid_argument`.
- **Mosquitto's tools work with it** as they come. Told to speak MQTT 5, `mosquitto_sub` does not understand the refusal and keeps trying without a message. `mosquitto_pub -q 2` keeps coming back too.

The code is in [mqtt_broker.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/network/mqtt_broker.h) and [mqtt_broker.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/network/mqtt_broker.cpp).
