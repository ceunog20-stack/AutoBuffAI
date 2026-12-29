
#include <Geode/Geode.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

namespace {
    LevelEditorLayer* g_editorLayer = nullptr;

    int g_style = 0;
    int g_intensity = 1;

    constexpr const char* kStyles[] = {
        "Preserve Original",
        "Add New Patterns",
        "Reimagine"
    };
}

class $modify(AutoBuffEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        g_editorLayer = editorLayer;

        auto menu = CCMenu::create();
        if (!menu) return true;

        auto styleSprite = ButtonSprite::create("S");
        auto intensitySprite = ButtonSprite::create("I");
        auto analyzeSprite = ButtonSprite::create("AI");

        if (!styleSprite || !intensitySprite || !analyzeSprite)
            return true;

        auto styleButton = CCMenuItemSpriteExtra::create(
            styleSprite, this,
            menu_selector(AutoBuffEditorUI::onCycleStyle)
        );

        auto intensityButton = CCMenuItemSpriteExtra::create(
            intensitySprite, this,
            menu_selector(AutoBuffEditorUI::onCycleIntensity)
        );

        auto analyzeButton = CCMenuItemSpriteExtra::create(
            analyzeSprite, this,
            menu_selector(AutoBuffEditorUI::onAnalyze)
        );

        styleButton->setPosition({-42.f, 0.f});
        intensityButton->setPosition({0.f, 0.f});
        analyzeButton->setPosition({42.f, 0.f});

        menu->addChild(styleButton);
        menu->addChild(intensityButton);
        menu->addChild(analyzeButton);

        menu->setID("autobuffai-menu");
        menu->setPosition({45.f, 45.f});

        this->addChild(menu, 1000);

        log::info("AutoBuffAI loaded");
        return true;
    }

    void onCycleStyle(CCObject*) {
        g_style = (g_style + 1) % 3;

        FLAlertLayer::create(
            "AutoBuffAI",
            std::string("Style: ") + kStyles[g_style],
            "OK"
        )->show();
    }

    void onCycleIntensity(CCObject*) {
        g_intensity++;
        if (g_intensity > 5)
            g_intensity = 1;

        FLAlertLayer::create(
            "AutoBuffAI",
            "Intensity: " +
                std::to_string(g_intensity) + " / 5",
            "OK"
        )->show();
    }

    void onAnalyze(CCObject*) {
        if (!g_editorLayer || !g_editorLayer->m_objects) {
            FLAlertLayer::create(
                "AutoBuffAI",
                "Editor data unavailable.",
                "OK"
            )->show();
            return;
        }

        auto count = g_editorLayer->m_objects->count();

        std::string report =
            "Basic level scan complete.\n\n"
            "Objects: " + std::to_string(count) +
            "\nStyle: " + kStyles[g_style] +
            "\nIntensity: " + std::to_string(g_intensity) +
            " / 5\n\n"
            "No objects were changed.";

        FLAlertLayer::create(
            "AutoBuffAI Analysis",
            report,
            "OK"
        )->show();
    }
};
