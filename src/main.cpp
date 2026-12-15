#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include "FrameWindowMath.hpp"

using namespace geode::prelude;

class EFPDPanel : public CCLayer {
public:
    static EFPDPanel* create() {
        auto ret = new EFPDPanel();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init() {
        if (!CCLayer::init()) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto dim = CCLayerColor::create(ccc4(0, 0, 0, 135));
        if (dim) {
            dim->setContentSize(winSize);
            dim->setPosition({0.f, 0.f});
            this->addChild(dim, 0);
        }

        constexpr float panelWidth = 330.f;
        constexpr float panelHeight = 270.f;
        auto panel = CCLayerColor::create(ccc4(8, 31, 58, 245));
        panel->setContentSize({panelWidth, panelHeight});
        panel->ignoreAnchorPointForPosition(false);
        panel->setAnchorPoint({0.5f, 0.5f});
        panel->setPosition({winSize.width / 2.f, winSize.height / 2.f});
        this->addChild(panel, 1);

        auto addText = [panel](const char* text, float y, float scale,
                               ccColor3B color = ccc3(235, 243, 255)) {
            auto label = CCLabelBMFont::create(text, "bigFont.fnt");
            if (!label) return;
            label->setScale(scale);
            label->setColor(color);
            label->setAnchorPoint({0.5f, 0.5f});
            label->setPosition({165.f, y});
            panel->addChild(label);
        };

        addText("EFPD  |  FRAME WINDOW", 238.f, 0.48f, ccc3(95, 220, 255));
        addText("ANALYSIS CORE: READY", 205.f, 0.36f);
        addText("LIVE INPUT: NOT CONNECTED", 181.f, 0.32f, ccc3(255, 205, 110));
        addText("CONFIRMED WINDOW RULE", 145.f, 0.34f, ccc3(95, 220, 255));
        addText("Test every offset in the range.", 121.f, 0.30f);
        addText("A failed offset must border each side.", 101.f, 0.27f);
        addText("240 HZ EXAMPLES", 69.f, 0.34f, ccc3(95, 220, 255));
        addText("1f = 240 FPS   2f = 120 FPS", 46.f, 0.29f);
        addText("3f = 80 FPS     4f = 60 FPS", 25.f, 0.29f);
        addText("CSV IMPORT READY  |  OTHER READERS: PENDING", 7.f, 0.23f,
                ccc3(180, 200, 220));

        auto closeLabel = CCLabelBMFont::create("X", "goldFont.fnt");
        auto closeSprite = CircleButtonSprite::create(
            closeLabel, CircleBaseColor::Gray, CircleBaseSize::Tiny
        );
        auto closeButton = CCMenuItemSpriteExtra::create(
            closeSprite, this, menu_selector(EFPDPanel::onClose)
        );
        auto closeMenu = CCMenu::create();
        closeMenu->addChild(closeButton);
        closeMenu->setPosition({panelWidth - 18.f, panelHeight - 18.f});
        panel->addChild(closeMenu, 5);
        return true;
    }

    void onClose(CCObject*) {
        this->removeFromParentAndCleanup(true);
    }
};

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
        button->setScale(0.62f);

        // Reuse the shared right-side pause menu used by other mods.
        // Its layout automatically moves EFPD down as buttons are added.
        if (auto rightMenu = this->getChildByID("right-button-menu")) {
            rightMenu->addChild(button);
            rightMenu->updateLayout();
        } else {
            // Fallback for setups without the shared menu.
            auto menu = CCMenu::create();
            menu->setID("efpd-pause-menu"_spr);
            menu->addChild(button);
            auto winSize = CCDirector::sharedDirector()->getWinSize();
            menu->setPosition({winSize.width - 25.f, winSize.height * 0.36f});
            this->addChild(menu, 0);
        }
    }

    void onEFPDButton(CCObject*) {
        if (this->getChildByType<EFPDPanel>(0)) return;
        this->addChild(EFPDPanel::create(), 100);
    }
};

$on_mod(Loaded) {
    log::info("Elyesa Frame Perfect Detector loaded.");
}
