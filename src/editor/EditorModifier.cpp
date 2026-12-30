#include "EditorModifier.hpp"

#include <Geode/binding/GameObject.hpp>
#include <algorithm>
#include <vector>

namespace {
    struct SavedPosition {
        GameObject* object = nullptr;
        cocos2d::CCPoint position = {};
    };

    struct EditorBackup {
        LevelEditorLayer* editor = nullptr;
        std::vector<SavedPosition> positions;
        bool previewActive = false;
    };

    EditorBackup g_backup;

    bool isStillInEditor(LevelEditorLayer* editor, GameObject* target) {
        if (!editor || !editor->m_objects || !target)
            return false;

        for (unsigned int i = 0; i < editor->m_objects->count(); ++i) {
            if (editor->m_objects->objectAtIndex(i) == target)
                return true;
        }
        return false;
    }

    bool captureOriginal(LevelEditorLayer* editor) {
        if (!editor || !editor->m_objects)
            return false;

        g_backup.positions.clear();
        g_backup.editor = editor;
        g_backup.previewActive = false;

        auto objects = editor->m_objects;
        g_backup.positions.reserve(objects->count());

        for (unsigned int i = 0; i < objects->count(); ++i) {
            auto object = static_cast<GameObject*>(objects->objectAtIndex(i));
            if (!object)
                continue;

            g_backup.positions.push_back({object, object->getPosition()});
        }

        return !g_backup.positions.empty();
    }

    bool restoreOriginalPositions(LevelEditorLayer* editor) {
        if (!editor || g_backup.editor != editor || g_backup.positions.empty())
            return false;

        // Check membership before dereferencing saved pointers: the user may
        // have deleted objects after making the backup.
        for (auto const& saved : g_backup.positions) {
            if (isStillInEditor(editor, saved.object))
                saved.object->setPosition(saved.position);
        }

        g_backup.previewActive = false;
        return true;
    }
}

namespace AutoBuffEditor {
    bool previewSpacingBuff(LevelEditorLayer* editor, int intensity) {
        if (!editor || !editor->m_objects || editor->m_objects->count() == 0)
            return false;

        if (g_backup.editor != editor || g_backup.positions.empty()) {
            if (!captureOriginal(editor))
                return false;
        }
        else if (!restoreOriginalPositions(editor)) {
            return false;
        }

        intensity = std::clamp(intensity, 1, 5);

        struct OrderedObject {
            GameObject* object;
            float originalX;
            float originalY;
        };

        std::vector<OrderedObject> ordered;
        ordered.reserve(g_backup.positions.size());

        for (auto const& saved : g_backup.positions) {
            if (!isStillInEditor(editor, saved.object))
                continue;

            ordered.push_back({
                saved.object,
                saved.position.x,
                saved.position.y
            });
        }

        std::sort(
            ordered.begin(),
            ordered.end(),
            [](auto const& a, auto const& b) {
                return a.originalX < b.originalX;
            }
        );

        if (ordered.size() < 2)
            return false;

        const float targetGap = 100.f - (intensity * 8.f);
        const float maxShiftPerGap = 4.f + (intensity * 3.f);
        float accumulatedShift = 0.f;

        for (size_t i = 1; i < ordered.size(); ++i) {
            const float gap = ordered[i].originalX - ordered[i - 1].originalX;

            if (gap > targetGap) {
                const float excess = gap - targetGap;
                accumulatedShift += std::min(excess * 0.12f, maxShiftPerGap);
            }

            ordered[i].object->setPosition({
                ordered[i].originalX - accumulatedShift,
                ordered[i].originalY
            });
        }

        g_backup.previewActive = true;
        return true;
    }

    bool applyPreview(LevelEditorLayer* editor) {
        if (!editor || g_backup.editor != editor || !g_backup.previewActive)
            return false;

        // Keep the original backup so Restore remains available.
        g_backup.previewActive = false;
        return true;
    }

    bool restoreBackup(LevelEditorLayer* editor) {
        if (!restoreOriginalPositions(editor))
            return false;

        g_backup.positions.clear();
        g_backup.editor = nullptr;
        return true;
    }

    bool hasBackup(LevelEditorLayer* editor) {
        return editor && g_backup.editor == editor && !g_backup.positions.empty();
    }

    bool hasPreview(LevelEditorLayer* editor) {
        return editor && g_backup.editor == editor && g_backup.previewActive;
    }
}
