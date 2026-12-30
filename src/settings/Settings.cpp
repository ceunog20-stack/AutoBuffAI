
#include <Geode/Geode.hpp>
#include "Settings.hpp"

using namespace geode::prelude;

namespace AutoBuffSettings {

    int getStyle() {
        return Mod::get()->getSavedValue<int>("style", 0);
    }

    void setStyle(int value) {
        Mod::get()->setSavedValue<int>("style", value);
    }

    int getIntensity() {
        return Mod::get()->getSavedValue<int>("intensity", 1);
    }

    void setIntensity(int value) {
        Mod::get()->setSavedValue<int>("intensity", value);
    }

}
 
