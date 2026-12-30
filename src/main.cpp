#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(MyInputsPlayLayer, PlayLayer) {
    struct Fields {
        CCNode* m_p1Container = nullptr;
        CCScale9Sprite* m_p1Box = nullptr;
        CCLabelBMFont* m_p1Label = nullptr;
        CCLabelBMFont* m_clicksLabel = nullptr;
        int m_clicks = 0;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects))
            return false;

        auto fields = m_fields.self();

        fields->m_p1Container = CCNode::create();
        fields->m_p1Container->setPosition({ 45.f, 65.f });
        this->addChild(fields->m_p1Container, 100);

        fields->m_p1Box = CCScale9Sprite::create("GJ_square01.png");
        fields->m_p1Box->setContentSize({ 36.f, 36.f });
        fields->m_p1Box->setColor({ 40, 40, 40 });
        fields->m_p1Box->setOpacity(180);
        fields->m_p1Container->addChild(fields->m_p1Box);

        fields->m_p1Label = CCLabelBMFont::create("P1", "bigFont.fnt");
        fields->m_p1Label->setScale(0.35f);
        fields->m_p1Label->setPosition({ 0.f, 6.f });
        fields->m_p1Container->addChild(fields->m_p1Label);

        fields->m_clicksLabel = CCLabelBMFont::create("0", "bigFont.fnt");
        fields->m_clicksLabel->setScale(0.28f);
        fields->m_clicksLabel->setPosition({ 0.f, -8.f });
        fields->m_p1Container->addChild(fields->m_clicksLabel);

        return true;
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        auto fields = m_fields.self();
        fields->m_clicks = 0;
        if (fields->m_clicksLabel) {
            fields->m_clicksLabel->setString("0");
        }
    }

    void handleButton(bool down, int button, bool isPlayer1) {
        PlayLayer::handleButton(down, button, isPlayer1);

        if (!isPlayer1) return;

        auto fields = m_fields.self();
        if (!fields->m_p1Box) return;

        if (down) {
            fields->m_clicks++;
            fields->m_p1Box->setColor({ 255, 255, 255 });
            fields->m_clicksLabel->setString(std::to_string(fields->m_clicks).c_str());
        } else {
            fields->m_p1Box->setColor({ 40, 40, 40 });
        }
    }
};
