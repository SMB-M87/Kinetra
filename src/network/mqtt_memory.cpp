#include "kinetra/network/mqtt_memory.h"

#include "kinetra/network/mqtt_topic.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace kinetra::mqtt {
namespace {

void require_topic(std::string_view topic) {
    if (!topic_name_valid(topic))
        throw std::invalid_argument("A message needs a topic name that MQTT allows, without + or #");
}

}

std::optional<std::string> MemoryBus::retained(std::string_view topic) const {
    const auto found = retained_.find(topic);
    return found == retained_.end() ? std::nullopt : std::optional(found->second);
}

void MemoryBus::deliver(const Message &message) {
    if (message.retain && message.payload.empty())
        retained_.erase(message.topic);
    else if (message.retain)
        retained_.insert_or_assign(message.topic, message.payload);
    for (auto *member : members_)
        if (member->connected_ && std::ranges::any_of(member->filters_, [&](const std::string &filter) {
                return topic_matches(filter, message.topic);
            }))
            member->inbox_.push_back({message.topic, message.payload, false});
}

MemoryMessenger::MemoryMessenger(MemoryBus &bus, std::optional<Message> will)
    : bus_(bus), will_(std::move(will)) {
    if (will_)
        require_topic(will_->topic);
    bus_.members_.push_back(this);
    restore();
}

MemoryMessenger::~MemoryMessenger() {
    drop();
    std::erase(bus_.members_, this);
}

std::vector<Message> MemoryMessenger::poll(Time) {
    return std::exchange(inbox_, {});
}

bool MemoryMessenger::publish(const Message &message) {
    require_topic(message.topic);
    if (connected_)
        bus_.deliver(message);
    return connected_;
}

void MemoryMessenger::subscribe(std::string_view filter) {
    if (!topic_filter_valid(filter))
        throw std::invalid_argument("A subscription needs a topic filter that MQTT allows");
    if (std::ranges::find(filters_, filter) != filters_.end())
        return;
    filters_.emplace_back(filter);
    if (connected_)
        take_retained(filters_.back());
}

void MemoryMessenger::unsubscribe(std::string_view filter) {
    std::erase(filters_, filter);
}

void MemoryMessenger::drop() {
    if (!connected_)
        return;
    connected_ = false;
    inbox_.clear();
    if (will_)
        bus_.deliver(*will_);
}

void MemoryMessenger::restore() {
    if (connected_)
        return;
    connected_ = true;
    ++connections_;
    for (const auto &filter : filters_)
        take_retained(filter);
}

void MemoryMessenger::take_retained(std::string_view filter) {
    for (const auto &[topic, payload] : bus_.retained_)
        if (topic_matches(filter, topic))
            inbox_.push_back({topic, payload, true});
}

}
