#include "Analyzer.hpp"

#include <Geode/binding/GameObject.hpp>
#include <algorithm>
#include <cmath>
#include <vector>

namespace AutoBuffAnalyzer {

    AnalysisResult analyze(cocos2d::CCArray* objects, int intensity) {
        AnalysisResult result;

        if (!objects) {
            result.summary = "Editor data unavailable.";
            return result;
        }

        intensity = std::clamp(intensity, 1, 5);
        result.objectCount = static_cast<unsigned int>(objects->count());

        if (result.objectCount == 0) {
            result.summary = "No objects found.";
            result.suggestions.emplace_back(
                "Add gameplay objects before generating buff suggestions."
            );
            return result;
        }

        std::vector<float> xPositions;
        xPositions.reserve(result.objectCount);

        float minX = 0.f;
        float maxX = 0.f;
        float minY = 0.f;
        float maxY = 0.f;

        for (unsigned int i = 0; i < result.objectCount; ++i) {
            auto object = static_cast<GameObject*>(objects->objectAtIndex(i));
            if (!object) continue;

            auto position = object->getPosition();
            if (xPositions.empty()) {
                minX = maxX = position.x;
                minY = maxY = position.y;
            }
            else {
                minX = std::min(minX, position.x);
                maxX = std::max(maxX, position.x);
                minY = std::min(minY, position.y);
                maxY = std::max(maxY, position.y);
            }

            xPositions.push_back(position.x);
        }

        if (xPositions.empty()) {
            result.summary = "No readable objects found.";
            return result;
        }

        result.horizontalSpan = maxX - minX;
        result.verticalSpan = maxY - minY;

        std::sort(xPositions.begin(), xPositions.end());

        float totalGap = 0.f;
        unsigned int gapCount = 0;
        for (size_t i = 1; i < xPositions.size(); ++i) {
            const float gap = xPositions[i] - xPositions[i - 1];
            if (gap > 0.01f) {
                totalGap += gap;
                ++gapCount;
            }
        }

        if (gapCount > 0) {
            result.averageHorizontalGap = totalGap / gapCount;
        }

        result.summary =
            "Position scan complete. This is a geometric overview, "
            "not a playtest-based difficulty rating.";

        if (result.horizontalSpan < 1.f) {
            result.suggestions.emplace_back(
                "The objects occupy almost no horizontal space; check whether the layout is complete."
            );
        }
        else if (result.averageHorizontalGap > 0.f) {
            const float targetGap = 90.f - (intensity - 1) * 10.f;
            if (result.averageHorizontalGap > targetGap) {
                result.suggestions.emplace_back(
                    "Large horizontal gaps were detected. Consider adding or rearranging gameplay patterns in those sections."
                );
            }
            else {
                result.suggestions.emplace_back(
                    "Horizontal object spacing is relatively compact. Review dense sections for readable transitions."
                );
            }
        }

        if (result.verticalSpan > 600.f) {
            result.suggestions.emplace_back(
                "The layout uses a wide vertical range. Check transitions between height changes."
            );
        }

        result.suggestions.emplace_back(
            "Recommendations are heuristic only. Preview and test every change before keeping it."
        );

        return result;
    }

}
