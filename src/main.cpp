#include <Geode/Geode.hpp>
#include "FrameWindowMath.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    // No gameplay hooks or in-game measurement UI are connected yet.
    log::info("Elyesa Frame Perfect Detector core loaded.");
    log::info("Waiting for a controlled frame-window measurement workflow.");
}
