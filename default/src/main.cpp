#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>

using namespace geode::prelude;
static bool g_up = false;
static bool g_down = false;
static bool g_left = false;
static bool g_right = false;

class $modify(MyKeyboard, CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat) {
        if (key == enumKeyCodes::KEY_Up) g_up = down;
        else if (key == enumKeyCodes::KEY_Down) g_down = down;
        else if (key == enumKeyCodes::KEY_Left) g_left = down;
        else if (key == enumKeyCodes::KEY_Right) g_right = down;

        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, repeat);
    }
};
class $modify(MyPlayLayer, PlayLayer) {
    struct Fields {
        GameObject* m_block = nullptr;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        g_up = g_down = g_left = g_right = false;

        if (Mod::get()->getSettingValue<bool>("blockkick")) {
            m_fields->m_block = GameObject::createWithKey(1);
            if (m_fields->m_block && m_player1) {
                auto pos = m_player1->getPosition();
                m_fields->m_block->setPosition({pos.x, pos.y - 30.0f});
                this->addObject(m_fields->m_block);
            }
        }
        return true;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        auto block = m_fields->m_block;
        if (!block || !m_player1) return;

        float speed = 350.0f * dt;
        CCPoint pos = block->getPosition();

        if (g_up) pos.y += speed;
        if (g_down) pos.y -= speed;

        if (m_isPlatformer) {
            if (g_left) pos.x -= speed;
            if (g_right) pos.x += speed;
        } else {
            pos.x = m_player1->getPositionX();
        }

        block->setPosition(pos);
    }
};
