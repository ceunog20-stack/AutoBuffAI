#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(AutoBuffMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        log::info("AutoBuffAI loaded");
        return true;
    }
};
