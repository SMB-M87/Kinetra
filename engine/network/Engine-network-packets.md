# Reading and writing MQTT packets and topics

Bytes from a network do not arrive in neat messages: half of one may come now and the rest a frame later, and anyone can send nonsense. This page shows how to turn such a stream into MQTT packets safely, and how to tell whether a topic fits a pattern. You need it when you write a client or a broker of your own; the [ready-made client](Engine-network) already does all this.

## Table of contents

- [Reading a stream](#reading-a-stream)
- [What to do with each answer](#what-to-do-with-each-answer)
- [Writing a packet](#writing-a-packet)
- [Topics and patterns](#topics-and-patterns)
- [What is left out](#what-is-left-out)

[Network](Engine-network) · [Documentation index](Home)

## Reading a stream

Collect what arrives in a buffer and offer the whole buffer to `decode`. It looks at the front and says what is there:

```cpp
auto result = kinetra::mqtt::decode(buffer, 64 * 1024);
while (result.status == DecodeStatus::complete) {
    handle(*result.packet);
    buffer.erase(buffer.begin(), buffer.begin() + result.bytes);
    result = kinetra::mqtt::decode(buffer, 64 * 1024);
}
if (result.status != DecodeStatus::incomplete)
    close_connection(result.reason);
```

The packet is a copy, so the buffer can be cut at once. When a packet is `incomplete`, `bytes` is the size the buffer must reach before another call can say more. Once the header is there, that is the size of the whole packet.

The second argument is the largest packet you accept, header included. It has no default, so nobody forgets to choose. A packet that is larger is refused as soon as its header is there, before you have stored its body.

`decode` never throws on what it reads, and never reads outside the bytes you gave it.

## What to do with each answer

| Status | What it means | What you do |
| --- | --- | --- |
| `complete` | A packet, and its size in `bytes` | Handle it, drop those bytes, call again |
| `incomplete` | The rest has not arrived | Read on |
| `malformed` | The bytes break the protocol | Close the connection |
| `unsupported` | Correct MQTT that this library cannot do: QoS 2 | Close the connection |
| `unsupported_version` | A client that speaks MQTT 3.1 or 5 | A broker answers with return code 1, then closes |
| `too_large` | Above your limit | Close the connection |

After every status but the first two, `reason` says in words what was wrong. There is no safe way to read on, because you no longer know where the next packet starts.

An answer comes as early as the bytes prove it. A wrong first byte is refused at once, without waiting for the body.

## Writing a packet

`encode` turns a packet into bytes. Each kind is a plain struct, such as `Publish` or `Subscribe`, and `Packet` can hold any of the eleven:

```cpp
const auto bytes = kinetra::mqtt::encode(Publish{.topic = "floor/robot/7", .payload = "driving"});
```

A packet that would break the protocol, for example a message whose topic holds a `+`, throws `std::invalid_argument`. That is a mistake in the program, not something the network did. A payload may hold any bytes.

## Topics and patterns

A topic is a name with levels, split by `/`. A subscription is a pattern, called a *filter*, with two wildcards:

- `+` stands for exactly one level: `floor/+/state` fits `floor/7/state`, not `floor/7/arm/state`.
- `#` stands for all the levels that follow, and can only be the last: `floor/#` fits both, and `floor` itself.

`topic_matches(filter, name)` answers whether they fit. Three rules surprise people:

- A wildcard is a whole level. `floor/robot+` is not a valid filter.
- A filter that starts with a wildcard does not fit a name that starts with `$`. Brokers use such names for messages about themselves.
- An invalid filter or name fits nothing. Ask `topic_filter_valid` and `topic_name_valid` when you want to know.

Text is UTF-8 of at most 65,535 bytes. Wrongly built characters and the zero character are refused, as MQTT demands. Control characters are only advised against, so they are accepted: refusing them would cut off a client that keeps to the rules.

## What is left out

- **QoS 2**, delivery exactly once. A subscription that asks for it is read as asking for QoS 1, because a broker may grant less than was asked.
- **Other versions** than 3.1.1.
- **Sockets, and sending again.** This part only knows bytes, so it also runs in a browser.

The code is in [mqtt_packet.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/network/mqtt_packet.h) and [mqtt_topic.h](https://github.com/SMB-M87/Kinetra/blob/main/include/kinetra/network/mqtt_topic.h).
