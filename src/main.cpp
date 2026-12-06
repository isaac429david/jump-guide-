#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(PlayLayer) {
    bool init() {
        if (!PlayLayer::init())
            return false;

        // Texto simple para confirmar que el mod carga
        auto label = CCLabelBMFont::create("Jump Guide ON", "bigFont.fnt");
        label->setScale(0.45f);
        label->setPosition({160.f, 300.f});
        label->setOpacity(180);
        this->addChild(label, 999);

        return true;
    }
};
