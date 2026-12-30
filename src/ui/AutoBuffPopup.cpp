#include "AutoBuffPopup.hpp"
#include "../analysis/Analyzer.hpp"
#include "../editor/EditorModifier.hpp"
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
            for (auto const& suggestion : result.suggestions)
                report += "\n- " + suggestion;
        }

        report += "\n\nGenerated spikes can be removed with Restore while this editor remains open.";
        return report;
    }

    void showEditorError(const char* message) {
        FLAlertLayer::create("AutoBuffAI", message, "OK")->show();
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
    if (!Popup::init(400.f, 300.f))
        return false;

    m_editor = editor;
    this->setTitle("AutoBuffAI");

    auto size = m_mainLayer->getContentSize();

    auto heading = CCLabelBMFont::create("LEVEL IMPROVEMENT SYSTEM", "goldFont.fnt");
    heading->setScale(0.42f);
    heading->setPosition({size.width / 2.f, size.height - 38.f});
    m_mainLayer->addChild(heading);

    m_styleLabel = CCLabelBMFont::create("", "bigFont.fnt");
    m_styleLabel->setScale(0.46f);
    m_styleLabel->setPosition({size.width / 2.f, size.height - 72.f});
    m_mainLayer->addChild(m_styleLabel);

    m_intensityLabel = CCLabelBMFont::create("", "bigFont.fnt");
    m_intensityLabel->setScale(0.46f);
    m_intensityLabel->setPosition({size.width / 2.f, size.height - 96.f});
    m_mainLayer->addChild(m_intensityLabel);

    auto settingsMenu = CCMenu::create();
    auto styleButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Change Style"), this,
        menu_selector(AutoBuffPopup::onStyle)
    );
    auto intensityButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Intensity"), this,
        menu_selector(AutoBuffPopup::onIntensity)
    );
    styleButton->setPosition({-82.f, 0.f});
    intensityButton->setPosition({82.f, 0.f});
    settingsMenu->addChild(styleButton);
    settingsMenu->addChild(intensityButton);
    settingsMenu->setPosition({size.width / 2.f, size.height - 130.f});
    m_mainLayer->addChild(settingsMenu);

    auto analysisMenu = CCMenu::create();
    auto analyzeButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Analyze"), this,
        menu_selector(AutoBuffPopup::onAnalyze)
    );
    auto generateButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Suggestions"), this,
        menu_selector(AutoBuffPopup::onGenerate)
    );
    analyzeButton->setPosition({-76.f, 0.f});
    generateButton->setPosition({76.f, 0.f});
    analysisMenu->addChild(analyzeButton);
    analysisMenu->addChild(generateButton);
    analysisMenu->setPosition({size.width / 2.f, size.height - 176.f});
    m_mainLayer->addChild(analysisMenu);

    m_spacingLabel = CCLabelBMFont::create("", "bigFont.fnt");
    m_spacingLabel->setScale(0.44f);
    m_spacingLabel->setPosition({size.width / 2.f, 92.f});
    m_mainLayer->addChild(m_spacingLabel);

    auto spacingMenu = CCMenu::create();
    auto toggleButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Toggle Add Spikes"), this,
        menu_selector(AutoBuffPopup::onToggleSpacing)
    );
    spacingMenu->addChild(toggleButton);
    spacingMenu->setPosition({size.width / 2.f, 68.f});
    m_mainLayer->addChild(spacingMenu);

    auto editMenu = CCMenu::create();
    auto previewButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Preview"), this,
        menu_selector(AutoBuffPopup::onPreview)
    );
    auto applyButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Apply"), this,
        menu_selector(AutoBuffPopup::onApply)
    );
    auto restoreButton = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Restore"), this,
        menu_selector(AutoBuffPopup::onRestore)
    );
    previewButton->setPosition({-112.f, 0.f});
    applyButton->setPosition({0.f, 0.f});
    restoreButton->setPosition({112.f, 0.f});
    editMenu->addChild(previewButton);
    editMenu->addChild(applyButton);
    editMenu->addChild(restoreButton);
    editMenu->setPosition({size.width / 2.f, 30.f});
    m_mainLayer->addChild(editMenu);

    auto note = CCLabelBMFont::create(
        "Preview adds new spikes between existing spike gaps. Restore removes generated spikes.",
        "chatFont.fnt"
    );
    note->setScale(0.31f);
    note->setPosition({size.width / 2.f, 9.f});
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
        (std::string("Intensity: ") + std::to_string(intensity) + " / 5").c_str()
    );
    m_spacingLabel->setString(
        m_spacingEnabled ? "Selected modification: Add Spikes [ON]"
                         : "Selected modification: Add Spikes [OFF]"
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
        showEditorError("Editor data unavailable.");
        return;
    }

    auto result = AutoBuffAnalyzer::analyze(
        m_editor->m_objects, AutoBuffSettings::getIntensity()
    );
    FLAlertLayer::create(
        "AutoBuffAI Analysis", makeAnalysisReport(result, false), "OK"
    )->show();
}

void AutoBuffPopup::onGenerate(CCObject*) {
    if (!m_editor || !m_editor->m_objects) {
        showEditorError("Editor data unavailable.");
        return;
    }

    auto result = AutoBuffAnalyzer::analyze(
        m_editor->m_objects, AutoBuffSettings::getIntensity()
    );
    FLAlertLayer::create(
        "AutoBuffAI Suggestions", makeAnalysisReport(result, true), "OK"
    )->show();
}

void AutoBuffPopup::onToggleSpacing(CCObject*) {
    m_spacingEnabled = !m_spacingEnabled;
    this->updateLabels();
}

void AutoBuffPopup::onPreview(CCObject*) {
    if (!m_spacingEnabled) {
        showEditorError("Enable Obstacle Buff first.");
        return;
    }

    if (!AutoBuffEditor::previewObstacleBuff(m_editor, AutoBuffSettings::getIntensity())) {
        showEditorError("No suitable gaps found. This version adds upright spikes only between separated upright spikes.");
        return;
    }

    showEditorError("Obstacle preview generated. Use Apply to keep it, or Restore to remove the generated spikes.");
}

void AutoBuffPopup::onApply(CCObject*) {
    if (!AutoBuffEditor::applyPreview(m_editor)) {
        showEditorError("There is no active preview to apply.");
        return;
    }

    showEditorError("Buff applied. Restore removes the generated spikes.");
}

void AutoBuffPopup::onRestore(CCObject*) {
    if (!AutoBuffEditor::restoreBackup(m_editor)) {
        showEditorError("No backup is available for this editor.");
        return;
    }

    showEditorError("Generated spikes have been removed.");
}
