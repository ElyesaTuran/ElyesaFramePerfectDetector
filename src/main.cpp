#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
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

        if (auto rightMenu = this->getChildByID("right-button-menu")) {
            rightMenu->addChild(button);
            rightMenu->updateLayout();
        } else {
            auto fallbackMenu = CCMenu::create();
            fallbackMenu->addChild(button);
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            fallbackMenu->setPosition({winSize.width - 36.f, winSize.height - 36.f});
            this->addChild(fallbackMenu, 10);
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
