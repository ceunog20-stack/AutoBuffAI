#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <vector>

namespace AutoBuffAnalyzer {

    struct AnalysisResult {
        unsigned int objectCount = 0;
        float horizontalSpan = 0.f;
        float verticalSpan = 0.f;
        float averageHorizontalGap = 0.f;
        std::string summary;
        std::vector<std::string> suggestions;
    };

    AnalysisResult analyze(cocos2d::CCArray* objects, int intensity);

}
