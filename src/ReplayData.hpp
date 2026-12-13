#pragma once

#include <cmath>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace fpd {

// Canonical representation shared by every replay/macro adapter.
// Frame numbers are zero-based relative to the recording's start.
enum class InputKind {
    Button,
    Analog,
    Unknown
};

struct ReplayEvent {
    std::int64_t frame = 0;
    std::optional<std::int64_t> timestampMicros;
    std::uint32_t player = 1;
    InputKind kind = InputKind::Button;
    std::int32_t control = 0;
    double value = 1.0;
    bool pressed = true;
};

struct ReplayMetadata {
    std::string sourceTool;
    std::string sourceFormat;
    std::optional<double> recordedTPS;
    std::optional<double> recordedFPS;
};

struct ReplayDocument {
    ReplayMetadata metadata;
    std::vector<ReplayEvent> events;
};

enum class ReplayValidationStatus {
    Valid,
    Empty,
    InvalidRate,
    InvalidEvent,
    UnorderedEvents
};

struct ReplayValidation {
    ReplayValidationStatus status;
    std::string message;
};

inline ReplayValidation validateReplay(const ReplayDocument& replay) {
    if (replay.events.empty())
        return {ReplayValidationStatus::Empty, "Replay contains no input events."};

    const auto validRate = [](const std::optional<double>& rate) {
        return !rate || (std::isfinite(*rate) && *rate > 0.0);
    };
    if (!validRate(replay.metadata.recordedTPS) ||
        !validRate(replay.metadata.recordedFPS)) {
        return {ReplayValidationStatus::InvalidRate,
                "Recorded TPS/FPS must be positive and finite when present."};
    }

    std::int64_t previousFrame = -1;
    for (const auto& event : replay.events) {
        if (event.frame < 0 || event.player == 0 ||
            !std::isfinite(event.value) ||
            (event.timestampMicros && *event.timestampMicros < 0)) {
            return {ReplayValidationStatus::InvalidEvent,
                    "An event contains an invalid frame, player, value, or timestamp."};
        }
        if (event.frame < previousFrame) {
            return {ReplayValidationStatus::UnorderedEvents,
                    "Events must be ordered by nondecreasing frame number."};
        }
        previousFrame = event.frame;
    }

    return {ReplayValidationStatus::Valid, "Replay data is valid."};
}

// Adapters translate one external format into ReplayDocument.
// A format is not considered supported until its adapter parses real fixtures.
class ReplayAdapter {
public:
    virtual ~ReplayAdapter() = default;
    virtual std::string_view id() const = 0;
    virtual bool canRead(std::string_view filename,
                         std::string_view data) const = 0;
    virtual std::optional<ReplayDocument> decode(
        std::string_view filename, std::string_view data,
        std::string& error) const = 0;
};

class ReplayAdapterRegistry {
public:
    void add(std::shared_ptr<const ReplayAdapter> adapter) {
        if (adapter) m_adapters.push_back(std::move(adapter));
    }

    const ReplayAdapter* find(std::string_view filename,
                              std::string_view data) const {
        for (const auto& adapter : m_adapters) {
            if (adapter->canRead(filename, data))
                return adapter.get();
        }
        return nullptr;
    }

    std::size_t size() const { return m_adapters.size(); }

private:
    std::vector<std::shared_ptr<const ReplayAdapter>> m_adapters;
};

} // namespace fpd
