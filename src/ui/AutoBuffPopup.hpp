#pragma once

#include <Geode/Geode.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>

class AutoBuffPopup : public geode::Popup<> {
protected:
    void updateLabels();
    LevelEditorLayer* m_editor = nullptr;
    cocos2d::CCLabelBMFont* m_styleLabel = nullptr;
    cocos2d::CCLabelBMFont* m_intensityLabel = nullptr;
    cocos2d::CCLabelBMFont* m_spacingLabel = nullptr;
    bool m_spacingEnabled = true;

    bool init(LevelEditorLayer* editor);

    void onStyle(cocos2d::CCObject*);
    void onIntensity(cocos2d::CCObject*);
    void onAnalyze(cocos2d::CCObject*);
    void onGenerate(cocos2d::CCObject*);
    void onToggleSpacing(cocos2d::CCObject*);
    void onPreview(cocos2d::CCObject*);
    void onApply(cocos2d::CCObject*);
    void onRestore(cocos2d::CCObject*);

public:
    static AutoBuffPopup* create(LevelEditorLayer* editor);
};
