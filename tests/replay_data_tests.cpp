#include "../src/ReplayData.hpp"
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    using namespace fpd;

    ReplayDocument replay;
    replay.metadata.sourceTool = "fixture";
    replay.metadata.sourceFormat = "canonical-test";
    replay.metadata.recordedTPS = 240.0;
    replay.events.push_back({0, 0, 1, InputKind::Button, 1, 1.0, true});
    replay.events.push_back({1, 4167, 1, InputKind::Button, 1, 0.0, false});
    assert(validateReplay(replay).status == ReplayValidationStatus::Valid);

    auto empty = ReplayDocument{};
    assert(validateReplay(empty).status == ReplayValidationStatus::Empty);

    replay.metadata.recordedFPS = 0.0;
    assert(validateReplay(replay).status == ReplayValidationStatus::InvalidRate);
    replay.metadata.recordedFPS.reset();

    replay.events[1].frame = -1;
    assert(validateReplay(replay).status == ReplayValidationStatus::InvalidEvent);
    replay.events[1].frame = 0;

    replay.events[1].frame = 2;
    replay.events[0].frame = 3;
    assert(validateReplay(replay).status == ReplayValidationStatus::UnorderedEvents);

    std::cout << "All replay data tests passed.\n";
}
