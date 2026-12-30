#include "AutoBuffPopup.hpp"
#include "../analysis/Analyzer.hpp"
#include "../settings/Settings.hpp"

using namespace geode::prelude;

namespace {
    constexpr const char* STYLES[] = {
        "Preserve Original",
        "Add New Patterns",
        "Reimagine"
    };

    std::string makeAnalysisReport(
        const AutoBuffAnalyzer::AnalysisResult& result,
        bool includeSuggestions
    ) {
        std::string report =
            "Objects: " + std::to_string(result.objectCount) +
            "\nHorizontal span: " + std::to_string(
                static_cast<int>(result.horizontalSpan)
            ) +
            "\nVertical span: " + std::to_string(
                static_cast<int>(result.verticalSpan)
            ) +
            "\nAverage X gap: " + std::to_string(
                static_cast<int>(result.averageHorizontalGap)
            ) +
            "\n\n" + result.summary;

        if (includeSuggestions) {
            report += "\n\nSuggestions:";
            for (auto const& suggestion : result.suggestions) {
                report += "\n- " + suggestion;
            }
        }

        report += "\n\nNo level objects were changed.";
        return report;
    }
}

AutoBuffPopup* AutoBuffPopup::create(LevelEditorLayer* editor) {
    auto ret = new AutoBuffPopup();

    if (ret->init(editor)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool AutoBuffPopup::init(LevelEditorLayer* editor) {
    if (!Popup<>::init(360.f, 240.f))
        return false;

    m_editor = editor;
    this->setTitle("AutoBuffAI");

    auto size = m_mainLayer->getContentSize();

    auto heading = CCLabelBMFont::create(
        "LEVEL IMPROVEMENT SYSTEM",
        "goldFont.fnt"
    );
    heading->setScale(0.42f);
    heading->setPosition({
        size.width / 2.f,
        size.height - 42.f
    });
    m_mainLayer->addChild(heading);

    m_styleLabel = CCLabelBMFont::create("", "bigFont.fnt");
    m_styleLabel->setScale(0.48f);
    m_styleLabel->setPosition({
        size.width / 2.f,
        size.height - 83.f
    });
    m_mainLayer->addChild(m_styleLabel);

    m_intensityLabel = CCLabelBMFont::create("", "bigFont.fnt");
    m_intensityLabel->setScale(0.48f);
    m_intensityLabel->setPosition({
        size.width / 2.f,
        size.height - 108.f
    });
    m_mainLayer->addChild(m_intensityLabel);

    auto menu = CCMenu::create();

    auto styleButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Change Style"),
        this,
        menu_selector(AutoBuffPopup::onStyle)
    );

    auto intensityButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Intensity"),
        this,
        menu_selector(AutoBuffPopup::onIntensity)
    );

    styleButton->setPosition({-82.f, 0.f});
    intensityButton->setPosition({82.f, 0.f});

    menu->addChild(styleButton);
    menu->addChild(intensityButton);
    menu->setPosition({
        size.width / 2.f,
        size.height - 150.f
    });
    m_mainLayer->addChild(menu);

    auto actionMenu = CCMenu::create();

    auto analyzeButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Analyze"),
        this,
        menu_selector(AutoBuffPopup::onAnalyze)
    );

    auto generateButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Suggestions"),
        this,
        menu_selector(AutoBuffPopup::onGenerate)
    );

    analyzeButton->setPosition({-76.f, 0.f});
    generateButton->setPosition({76.f, 0.f});
    actionMenu->addChild(analyzeButton);
    actionMenu->addChild(generateButton);
    actionMenu->setPosition({
        size.width / 2.f,
        45.f
    });
    m_mainLayer->addChild(actionMenu);

    auto note = CCLabelBMFont::create(
        "Suggestions are estimates; nothing is changed yet.",
        "chatFont.fnt"
    );
    note->setScale(0.34f);
    note->setPosition({
        size.width / 2.f,
        17.f
    });
    m_mainLayer->addChild(note);

    this->updateLabels();
    return true;
}

void AutoBuffPopup::updateLabels() {
    int style = AutoBuffSettings::getStyle();
    int intensity = AutoBuffSettings::getIntensity();

    if (style < 0 || style > 2) style = 0;
    if (intensity < 1 || intensity > 5) intensity = 1;

    m_styleLabel->setString(
        (std::string("Style: ") + STYLES[style]).c_str()
    );

    m_intensityLabel->setString(
        (std::string("Intensity: ") +
        std::to_string(intensity) + " / 5").c_str()
    );
}

void AutoBuffPopup::onStyle(CCObject*) {
    int next = (AutoBuffSettings::getStyle() + 1) % 3;
    AutoBuffSettings::setStyle(next);
    this->updateLabels();
}

void AutoBuffPopup::onIntensity(CCObject*) {
    int next = (AutoBuffSettings::getIntensity() % 5) + 1;
    AutoBuffSettings::setIntensity(next);
    this->updateLabels();
}

void AutoBuffPopup::onAnalyze(CCObject*) {
    if (!m_editor || !m_editor->m_objects) {
        FLAlertLayer::create(
            "AutoBuffAI",
            "Editor data unavailable.",
            "OK"
        )->show();
        return;
    }

    auto result = AutoBuffAnalyzer::analyze(
        m_editor->m_objects,
        AutoBuffSettings::getIntensity()
    );

    FLAlertLayer::create(
        "AutoBuffAI Analysis",
        makeAnalysisReport(result, false),
        "OK"
    )->show();
}

void AutoBuffPopup::onGenerate(CCObject*) {
    if (!m_editor || !m_editor->m_objects) {
        FLAlertLayer::create(
            "AutoBuffAI",
            "Editor data unavailable.",
            "OK"
        )->show();
        return;
    }

    auto result = AutoBuffAnalyzer::analyze(
        m_editor->m_objects,
        AutoBuffSettings::getIntensity()
    );

    FLAlertLayer::create(
        "AutoBuffAI Suggestions",
        makeAnalysisReport(result, true),
        "OK"
    )->show();
}
