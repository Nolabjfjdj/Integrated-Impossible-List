#include "../IntegratedImpossibleList.hpp"
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/GJDifficultySprite.hpp>
#include <Geode/modify/LevelCell.hpp>
#include <Geode/loader/Mod.hpp>

using namespace geode::prelude;

class $modify(ILLLevelCell, LevelCell) {
    static void onModify(ModifyBase<ModifyDerive<ILLLevelCell, LevelCell>>& self) {
        (void)self.setHookPriority("LevelCell::loadFromLevel", Priority::Early);
    }

    void loadFromLevel(GJGameLevel* level) {
        LevelCell::loadFromLevel(level);

        if (!level || level->m_levelType == GJLevelType::Editor || !m_mainLayer) return;

        int customDifficulty = -1;
        switch (level->m_levelID.value()) {
            case 12556:
            case 35809:
            case 3543219:
                customDifficulty = 8;
                break;
            case 2346:
            case 2172:
            case 115640:
            case 334:
            case 103412:
                customDifficulty = 7;
                break;
            case 91181952:
            case 83583279:
                customDifficulty = 3;
                break;
            case 174:
            case 169:
            case 308:
            case 299:
            case 7867:
            case 828:
            case 83284:
                customDifficulty = 9;
                break;
        }

        if (customDifficulty != -1) {
            auto difficultyContainer = m_mainLayer->getChildByID("difficulty-container");
            if (!difficultyContainer) difficultyContainer = m_mainLayer->getChildByID("grd-demon-icon-layer");
            if (difficultyContainer) {
                if (auto difficultySprite = static_cast<GJDifficultySprite*>(difficultyContainer->getChildByID("difficulty-sprite"))) {
                    difficultySprite->updateDifficultyFrame(customDifficulty, GJDifficultyName::Short);
                }
            }
        }

        if (!Mod::get()->getSettingValue<bool>("enable-rank")) return;

        auto levelID = level->m_levelID.value();
        auto it = std::ranges::find(IntegratedImpossibleList::levels, levelID, &ILLLevel::id);
        if (it == IntegratedImpossibleList::levels.end()) return;
        if (m_mainLayer->getChildByID("ill-rank-label")) return;

        auto label = CCLabelBMFont::create(fmt::format("#{} ILL", it->position).c_str(), "chatFont.fnt");
        label->setPosition({ 8.0f, 3.5f });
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
