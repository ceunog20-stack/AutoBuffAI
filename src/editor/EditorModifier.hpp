#pragma once

#include <Geode/Geode.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>

namespace AutoBuffEditor {
    bool previewObstacleBuff(LevelEditorLayer* editor, int intensity);
    bool applyPreview(LevelEditorLayer* editor);
    bool restoreBackup(LevelEditorLayer* editor);
    bool hasBackup(LevelEditorLayer* editor);
    bool hasPreview(LevelEditorLayer* editor);
}
