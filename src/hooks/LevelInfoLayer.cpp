#include "../IntegratedImpossibleList.hpp"
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/GJDifficultySprite.hpp>
#include <Geode/loader/Mod.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class $modify(ILLLevelInfoLayer, LevelInfoLayer) {
    struct Fields {
        int customDifficulty = -1;
    };

    static void onModify(ModifyBase<ModifyDerive<ILLLevelInfoLayer, LevelInfoLayer>>& self) {
        (void)self.setHookPriority("LevelInfoLayer::init", Priority::Early);
    }

    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        if (m_starsIcon) m_starsIcon->setPositionY(m_starsIcon->getPositionY() - 3.0f);
        if (m_starsLabel) m_starsLabel->setPositionY(m_starsLabel->getPositionY() - 3.0f);

        if (level && Mod::get()->getSettingValue<bool>("show-custom-rates")) {
            m_fields->customDifficulty = IntegratedImpossibleList::getCustomDifficulty(level->m_levelID.value());
            if (m_fields->customDifficulty != -1) {
                scheduleOnce(schedule_selector(ILLLevelInfoLayer::applyCustomDifficulty), 0.0f);
            }
        }
        return true;
    }

    void applyCustomDifficulty(float) {
        if (m_fields->customDifficulty == -1 || !m_difficultySprite) return;
        m_difficultySprite->updateDifficultyFrame(m_fields->customDifficulty, GJDifficultyName::Long);
    }
};
