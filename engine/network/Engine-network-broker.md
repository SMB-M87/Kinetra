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
| `max_backlog_bytes`, per client | 1 MiB | The sender waits while the receiver catches up |
| `reply_timeout` | 5 s | A client that sends no connect, or takes nothing in, is dropped |
| `catch_up_time` | 2.5 s | A receiver that did not catch up is [dropped](#when-a-receiver-cannot-keep-up) |
| `max_greeting` | 16 | More new connections wait their turn |
| `max_work_per_poll` | 1 MiB | The rest waits for the next `poll`, and another client goes first |

A client also names its own *keep-alive*: how often it promises to be heard. One that is silent for more than one and a half times that long is dropped. *Dropped* means that its connection closes and its last will goes out. The keep-alive does not run while the broker itself holds a client up, as the next section describes.

A retained message that is not kept also removes the older one on its topic. An old state that looks current is worse than none.

After a long standstill of the program every client looks late. So a client is dropped only when two polls in a row find it late, which gives it a turn first.

## When a receiver cannot keep up

Suppose one program sends a burst of large messages, faster than another reads them. What the receiver's connection does not take yet waits in the broker, in that receiver's *backlog*. When the next message no longer fits, the broker holds it back and reads nothing more from its sender until the receiver has caught up.

```mermaid
flowchart LR
    Sender -->|"waits while the backlog is full"| Broker["Broker:<br/>1 MiB of work per poll"]
    Broker --> Backlog["Backlog of<br/>one receiver"]
    Backlog -->|"dropped if it does not catch up in time"| Receiver
```

*Takeaway:* a sender goes at the pace of its slowest receiver, and a receiver that does not catch up in time is dropped.

**Caught up** means that the backlog is down to half. The receiver gets `catch_up_time` for that, counted from when it stopped taking anything in or when the first message had to wait for it. With the defaults, count on a receiver that reads at least 320 kB/s. One poll counts for at most a tenth of the time, so a long frame does not drop a good reader; a host that polls less often than that makes the wait longer.

**Too late** means dropped, and what was in the backlog is lost. Leaving out single messages without a word would be worse: the receiver would go on with a wrong picture. The receiver sees its connection close, and the hosting program sees it in `dropped()` and `problem()`. **The sender gets no sign of it**, also not with QoS 1.

What the wait costs:

- **Everything from that sender waits,** so the other receivers of its messages wait too. Other senders and their receivers go on.
- **A receiver that hangs** costs a sender at most `catch_up_time`. Several that hang together cost that time once; one after another, each costs its own. With few, small messages `reply_timeout` drops it before its backlog is full.
- **A receiver that is slow but keeps reading** costs time for as long as the sender is faster.
- **The sender's ping waits in the same line.** Our own `Client` gives up after 5 seconds without an answer and connects again. At 320 kB/s that takes about 1.6 MB in front of the ping.

`Client::publish` itself never waits. The messages stay in [the client's own backlog](Engine-network#when-there-is-too-much), and once that is full `publish` returns `false`.

If you would rather lose a slow receiver than wait for it, set `catch_up_time` lower; at 0 it is dropped at once. A last will has no sender left to slow down, so it never waits: a receiver without room for it is dropped.

## Taking over a name

A program that restarts comes back under the same name, perhaps before the broker noticed that the old one left. The newcomer then takes the place of the old connection. First the broker reads what the old one had still sent, a goodbye included, so its last messages count and its will does not go out by mistake. It waits for that at most half of `reply_timeout`, so that the newcomer hears its answer before it gives up.

The old connection may be [waiting for a slow receiver](#when-a-receiver-cannot-keep-up) at that moment. When the newcomer's time is over, the broker passes on what the old one had sent, up to 1 MiB, without waiting any longer; a receiver whose backlog is still full is dropped. Until then other new connections wait as well. On a broker that already has `max_clients`, a newcomer can wait equally long for its refusal.

## What to know before you use it

- **Destroying the broker sends no last wills.** Its clients see a lost connection.
- **Retained messages live in memory only.** Publish your state again when [`connections()`](Engine-network#when-the-connection-is-lost) goes up.
- **Many patterns against many topics cost time.** Sixty-four deep patterns against 1024 deep retained topics took roughly a quarter of a second in one `poll`.
- **`max_backlog_bytes` is at least twice** `max_packet_bytes` and twice `max_retained_bytes`; otherwise the constructor throws `std::invalid_argument`.
- **Mosquitto's tools work with it** as they come. Told to speak MQTT 5, `mosquitto_sub` does not understand the refusal and keeps trying without a message. `mosquitto_pub -q 2` keeps coming back too.

The code is in [mqtt_broker.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/network/mqtt_broker.h) and [mqtt_broker.cpp](https://github.com/SMB-M87/Kinetra/blob/main/src/network/mqtt_broker.cpp).
