#include "../src/FrameWindowMath.hpp"
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    using namespace fpd;
    assert(std::abs(*equivalentFPS(240.0, 1.0) - 240.0) < 0.001);
    assert(std::abs(*equivalentFPS(240.0, 2.0) - 120.0) < 0.001);
    assert(std::abs(*equivalentFPS(240.0, 3.0) - 80.0) < 0.001);
    assert(std::abs(*equivalentFPS(240.0, 4.0) - 60.0) < 0.001);
    assert(!equivalentFPS(0.0, 2.0));

    WindowEstimator e;
    e.addSample(-1, false);
    e.addSample(0, true);
    e.addSample(1, true);
    e.addSample(2, false);
    auto result = e.analyze(240.0);
    assert(result.status == AnalysisStatus::Complete);
    assert(result.window && result.window->widthFrames == 2);
    assert(std::abs(result.window->equivalentFPS - 120.0) < 0.001);

    WindowEstimator incomplete;
    incomplete.addSample(0, true);
    incomplete.addSample(1, true);
    assert(incomplete.analyze(240.0).status == AnalysisStatus::NeedMoreSamples);

    WindowEstimator conflict;
    conflict.addSample(0, true);
    conflict.addSample(0, false);
    assert(conflict.analyze(240.0).status == AnalysisStatus::ConflictingSamples);

    std::cout << "All Frame Perfect Detector core tests passed.\n";
}
