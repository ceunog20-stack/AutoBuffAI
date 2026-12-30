
#include "Analyzer.hpp"

namespace AutoBuffAnalyzer {

    AnalysisResult analyze(cocos2d::CCArray* objects) {
        AnalysisResult result;

        if (!objects) {
            result.summary = "Editor data unavailable.";
            return result;
        }

        result.objectCount = objects->count();

        if (result.objectCount == 0) {
            result.summary = "No objects found.";
        }
        else if (result.objectCount < 500) {
            result.summary = "Small layout detected.";
        }
        else if (result.objectCount < 2500) {
            result.summary = "Medium layout detected.";
        }
        else {
            result.summary = "Large layout detected.";
        }

        return result;
    }

}
