#include "EditorModifier.hpp"

#include <Geode/binding/GameObject.hpp>
#include <algorithm>
#include <cmath>
#include <vector>

namespace {
    constexpr int SPIKE_OBJECT_ID = 8;

    struct EditorBackup {
        LevelEditorLayer* editor = nullptr;
        std::vector<GameObject*> generatedObjects;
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

    void removeGenerated(LevelEditorLayer* editor) {
        if (!editor || g_backup.editor != editor)
            return;

        // removeObject updates the editor's object bookkeeping as well as
        // removing the sprite from the editor scene.
        for (auto object : g_backup.generatedObjects) {
            if (isStillInEditor(editor, object))
                editor->removeObject(object, true);
        }

        g_backup.generatedObjects.clear();
        g_backup.previewActive = false;
    }

    bool isPositionOccupied(
        LevelEditorLayer* editor,
        cocos2d::CCPoint candidate
    ) {
        for (unsigned int i = 0; i < editor->m_objects->count(); ++i) {
            auto object = static_cast<GameObject*>(editor->m_objects->objectAtIndex(i));
            if (!object)
                continue;

            auto position = object->getPosition();
            if (std::abs(position.x - candidate.x) < 27.f &&
                std::abs(position.y - candidate.y) < 27.f) {
                return true;
            }
        }
        return false;
    }
}

namespace AutoBuffEditor {
    bool previewObstacleBuff(LevelEditorLayer* editor, int intensity) {
        if (!editor || !editor->m_objects || editor->m_objects->count() == 0)
            return false;

        if (g_backup.editor && g_backup.editor != editor) {
            g_backup.generatedObjects.clear();
            g_backup.editor = nullptr;
            g_backup.previewActive = false;
        }

        if (g_backup.editor == editor)
            removeGenerated(editor);
        else
            g_backup.editor = editor;

        intensity = std::clamp(intensity, 1, 5);

        struct SpikePoint {
            float x;
            float y;
        };

        std::vector<SpikePoint> spikes;
        spikes.reserve(editor->m_objects->count());

        for (unsigned int i = 0; i < editor->m_objects->count(); ++i) {
            auto object = static_cast<GameObject*>(editor->m_objects->objectAtIndex(i));
            if (!object || object->m_objectID != SPIKE_OBJECT_ID)
                continue;

            // Only extend ordinary, upright spike runs. Rotated spikes and
            // other obstacle types are deliberately left untouched.
            if (std::abs(object->getRotation()) > 0.1f)
                continue;

            auto position = object->getPosition();
            spikes.push_back({position.x, position.y});
        }

        if (spikes.size() < 2)
            return false;

        std::sort(spikes.begin(), spikes.end(), [](auto const& a, auto const& b) {
            return a.x < b.x;
        });

        const float minimumGap = 180.f - (intensity * 18.f);
        std::vector<cocos2d::CCPoint> candidates;

        for (size_t i = 1; i < spikes.size(); ++i) {
            auto const& left = spikes[i - 1];
            auto const& right = spikes[i];

            if (std::abs(left.y - right.y) > 15.f)
                continue;

            const float gap = right.x - left.x;
            if (gap < minimumGap)
                continue;

            int additions = 1;
            if (intensity >= 3 && gap >= 270.f)
                additions = 2;
            if (intensity >= 4 && gap >= 390.f)
                additions = 3;

            for (int n = 1; n <= additions; ++n) {
                const float fraction =
                    static_cast<float>(n) / static_cast<float>(additions + 1);
                const float rawX = left.x + gap * fraction;
                const float snappedX = std::round(rawX / 30.f) * 30.f;
                cocos2d::CCPoint candidate(snappedX, left.y);

                if (!isPositionOccupied(editor, candidate))
                    candidates.push_back(candidate);
            }
        }

        if (candidates.empty())
            return false;

        for (auto const& position : candidates) {
            // Object ID 8 is the standard upright spike. The editor's own
            // creation routine registers it in the level and its object list.
            auto spike = editor->createObject(SPIKE_OBJECT_ID, position, false);
            if (spike)
                g_backup.generatedObjects.push_back(spike);
        }

        if (g_backup.generatedObjects.empty())
            return false;

        g_backup.previewActive = true;
        return true;
    }

    bool applyPreview(LevelEditorLayer* editor) {
        if (!editor || g_backup.editor != editor ||
            !g_backup.previewActive || g_backup.generatedObjects.empty()) {
            return false;
        }

        // Keep the generated-object list so Restore can remove this buff later.
        g_backup.previewActive = false;
        return true;
    }

    bool restoreBackup(LevelEditorLayer* editor) {
        if (!editor || g_backup.editor != editor ||
            g_backup.generatedObjects.empty()) {
            return false;
        }

        removeGenerated(editor);
        g_backup.editor = nullptr;
        return true;
    }

    bool hasBackup(LevelEditorLayer* editor) {
        return editor && g_backup.editor == editor &&
            !g_backup.generatedObjects.empty();
    }

    bool hasPreview(LevelEditorLayer* editor) {
        return editor && g_backup.editor == editor &&
            g_backup.previewActive;
    }
}
