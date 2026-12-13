#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/GJDifficultySprite.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class $modify(ILLLevelInfoLayer, LevelInfoLayer) {
    static void onModify(ModifyBase<ModifyDerive<ILLLevelInfoLayer, LevelInfoLayer>>& self) {
        (void)self.setHookPriority("LevelInfoLayer::init", Priority::Early);
    }

    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        if (level && level->m_levelID.value() == 12556 && m_difficultySprite) {
            m_difficultySprite->updateDifficultyFrame(7, GJDifficultyName::Long);
        }

        return true;
    }
};
