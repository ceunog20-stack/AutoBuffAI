
#include <Geode/Geode.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>

#include "ui/AutoBuffPopup.hpp"

using namespace geode::prelude;

class $modify(AutoBuffEditorUI, EditorUI) {

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto menu = CCMenu::create();
        if (!menu)
            return true;

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("AutoBuffAI"),
            this,
            menu_selector(AutoBuffEditorUI::onOpenAutoBuffAI)
        );

        if (!button)
            return true;

        menu->addChild(button);
        menu->setPosition({62.f, 45.f});
        menu->setID("autobuffai-menu");

        this->addChild(menu, 1000);

        return true;
    }

    void onOpenAutoBuffAI(CCObject*) {
        AutoBuffPopup::create(
            static_cast<LevelEditorLayer*>(m_editorLayer)
        )->show();
    }
};
