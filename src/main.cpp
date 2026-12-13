#include <Geode/Geode.hpp>
#include "FrameWindowMath.hpp"

using namespace geode::prelude;

class $modify(EFPDPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto label = CCLabelBMFont::create("EFPD", "goldFont.fnt");
        auto circle = CircleButtonSprite::create(
            label,
            CircleBaseColor::Blue,
            CircleBaseSize::Small
        );

        auto button = CCMenuItemSpriteExtra::create(
            circle,
            this,
            menu_selector(EFPDPauseLayer::onEFPDButton)
        );
        button->setID("efpd-pause-button"_spr);

        if (auto menu = this->getChildByID("right-button-menu")) {
            menu->addChild(button);
            menu->updateLayout();
        } else {
            auto menu = CCMenu::create();
            menu->addChild(button);
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            menu->setPosition({winSize.width - 36.f, winSize.height - 36.f});
            this->addChild(menu, 10);
        }
    }

    void onEFPDButton(CCObject*) {
        FLAlertLayer::create(
            "EFPD",
            "Under development!",
            "OK"
        )->show();
    }
};

$on_mod(Loaded) {
    log::info("Elyesa Frame Perfect Detector loaded.");
}
