#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include "FrameWindowMath.hpp"

using namespace geode::prelude;

class $modify(EFPDPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto label = CCLabelBMFont::create("EFPD", "goldFont.fnt");
        auto circle = CircleButtonSprite::create(
            label, CircleBaseColor::Blue, CircleBaseSize::Small
        );
        auto button = CCMenuItemSpriteExtra::create(
            circle, this, menu_selector(EFPDPauseLayer::onEFPDButton)
        );
        button->setID("efpd-pause-button"_spr);
        button->setScale(0.75f);

        auto menu = CCMenu::create();
        menu->setID("efpd-pause-menu"_spr);
        menu->addChild(button);

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({winSize.width - 26.f, winSize.height - 126.f});
        this->addChild(menu, 10);
    }

    void onEFPDButton(CCObject*) {
        FLAlertLayer::create(
            "EFPD | Frame Perfect Detector",
            "FRAME WINDOW COUNTER\n"
            "Analysis core: READY\n"
            "Input sampling: NOT CONNECTED YET\n\n"
            "A confirmed window needs tested offsets across the full range, "
            "plus a failed offset immediately before and after it.\n\n"
            "EXAMPLE @ 240 HZ\n"
            "1 frame = 240 FPS\n"
            "2 frames = 120 FPS\n"
            "3 frames = 80 FPS\n"
            "4 frames = 60 FPS\n\n"
            "REPLAY IMPORT\n"
            "Common replay model: READY\n"
            "External format readers: NOT ADDED YET\n\n"
            "This panel is the first UI milestone. Live input capture and "
            "replay-file import are still in development.",
            "CLOSE"
        )->show();
    }
};

$on_mod(Loaded) {
    log::info("Elyesa Frame Perfect Detector loaded.");
}
