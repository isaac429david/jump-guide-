#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

static std::vector<CCDrawNode*> g_markers;

class $modify(PlayLayer) {
    void update(float dt) {
        PlayLayer::update(dt);

        for (auto mark : g_markers) {
            if (mark) mark->removeFromParent();
        }
        g_markers.clear();

        auto player = m_player1;
        if (!player) return;

        auto objects = m_objects;
        if (!objects) return;

        float playerX = player->getPositionX();

        for (auto obj : CCArrayExt<GameObject*>(objects)) {
            if (!obj) continue;

            auto type = obj->m_objectType;
            if (type != GameObjectType::Hazard && 
                type != GameObjectType::Solid &&
                type != GameObjectType::AnimatedHazard) continue;

            float objX = obj->getPositionX();
            float dist = objX - playerX;

            if (dist < 40.f || dist > 280.f) continue;

            auto mark = CCDrawNode::create();
            mark->drawSegment(
                {objX - 35.f, obj->getPositionY() - 45.f},
                {objX - 35.f, obj->getPositionY() + 45.f},
                3.f,
                {0.2f, 0.95f, 1.f, 0.7f}
            );

            mark->setZOrder(50);
            m_objectLayer->addChild(mark);
            g_markers.push_back(mark);
        }
    }

    void onQuit() {
        for (auto mark : g_markers) {
            if (mark) mark->removeFromParent();
        }
        g_markers.clear();
        PlayLayer::onQuit();
    }
};
