#include "../IntegratedImpossibleList.hpp"
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <Geode/loader/Mod.hpp>

using namespace geode::prelude;

class $modify(ILLLevelCell, LevelCell) {
    void loadFromLevel(GJGameLevel* level) {
        LevelCell::loadFromLevel(level);

        if (!level || level->m_levelType == GJLevelType::Editor || !m_mainLayer) return;
        if (!Mod::get()->getSettingValue<bool>("enable-rank")) return;

        auto levelID = level->m_levelID.value();
        auto it = std::ranges::find(IntegratedImpossibleList::levels, levelID, &ILLLevel::id);
        if (it == IntegratedImpossibleList::levels.end()) return;
        if (m_mainLayer->getChildByID("ill-rank-label")) return;

        auto label = CCLabelBMFont::create(fmt::format("#{} ILL", it->position).c_str(), "chatFont.fnt");
        label->setPosition({ 8.0f, 1.0f });
        label->setAnchorPoint({ 0.0f, 0.0f });
        label->setScale(m_compactView ? 0.45f : 0.6f);
        if (Mod::get()->getSettingValue<bool>("white-rank")) {
            label->setColor({ 255, 255, 255 });
        } else {
            label->setColor({ 51, 51, 51 });
            label->setOpacity(200);
        }
        label->setID("ill-rank-label");
        m_mainLayer->addChild(label);
    }
};
