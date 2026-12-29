
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class AutoBuffPopup : public geode::Popup<> {
protected:
    bool setup() override {
        this->setTitle("AutoBuffAI");

        auto size = m_mainLayer->getContentSize();

        auto info = CCLabelBMFont::create(
            "Level Improvement Assistant",
            "goldFont.fnt"
        );
        info->setScale(0.45f);
        info->setPosition({size.width / 2, size.height - 55});
        m_mainLayer->addChild(info);

        auto style = CCLabelBMFont::create(
            "Style: Preserve Original",
            "bigFont.fnt"
        );
        style->setScale(0.45f);
        style->setPosition({size.width / 2, size.height - 95});
        m_mainLayer->addChild(style);

        auto intensity = CCLabelBMFont::create(
            "Intensity: 1 / 5",
            "bigFont.fnt"
        );
        intensity->setScale(0.45f);
        intensity->setPosition({size.width / 2, size.height - 125});
        m_mainLayer->addChild(intensity);

        auto status = CCLabelBMFont::create(
            "Analyzer: Under Development",
            "bigFont.fnt"
        );
        status->setScale(0.38f);
        status->setPosition({size.width / 2, 35});
        m_mainLayer->addChild(status);

        return true;
    }

public:
    static AutoBuffPopup* create() {
        auto ret = new AutoBuffPopup();

        if (ret->initAnchored(300.f, 190.f)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};

class $modify(AutoBuffEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto menu = CCMenu::create();
        menu->setID("autobuffai-menu");

        auto buttonSprite = ButtonSprite::create(
            "AI",
            35,
            true,
            "goldFont.fnt",
            "GJ_button_04.png",
            30.f,
            0.7f
        );

        auto button = CCMenuItemSpriteExtra::create(
            buttonSprite,
            this,
            menu_selector(AutoBuffEditorUI::onAutoBuffAI)
        );

        button->setID("autobuffai-button");

        menu->addChild(button);

        // Temporary position: adjust after checking the editor screen.
        menu->setPosition({45.f, 45.f});

        this->addChild(menu, 100);

        log::info("AutoBuffAI editor button loaded");

        return true;
    }

    void onAutoBuffAI(CCObject*) {
        auto popup = AutoBuffPopup::create();

        if (popup)
            popup->show();
    }
};
