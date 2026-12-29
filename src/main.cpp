
#include <Geode/Geode.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AutoBuffEditorUI, EditorUI) {

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto menu = CCMenu::create();
        if (!menu)
            return true;

        auto sprite = ButtonSprite::create("AI");
        if (!sprite)
            return true;

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(AutoBuffEditorUI::onAutoBuffAI)
        );

        if (!button)
            return true;

        button->setID("autobuffai-button");
        menu->addChild(button);

        menu->setPosition({45.f, 45.f});
        menu->setID("autobuffai-menu");

        this->addChild(menu, 1000);

        log::info("AutoBuffAI loaded!");

        return true;
    }

    void onAutoBuffAI(CCObject*) {
        FLAlertLayer::create(
            "AutoBuffAI",
            "AutoBuffAI is working!",
            "OK"
        )->show();
    }
};
