
#pragma once

#include <Geode/Geode.hpp>
#include <string>

namespace AutoBuffAnalyzer {

    struct AnalysisResult {
        unsigned int objectCount = 0;
        std::string summary;
    };

    AnalysisResult analyze(cocos2d::CCArray* objects);

}
