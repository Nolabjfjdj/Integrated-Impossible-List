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

        if (level && m_difficultySprite) {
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
                    customDifficulty = 5;
                    break;
            }

            if (customDifficulty != -1) {
                m_difficultySprite->updateDifficultyFrame(customDifficulty, GJDifficultyName::Long);
            }
        }

        return true;
    }
};
