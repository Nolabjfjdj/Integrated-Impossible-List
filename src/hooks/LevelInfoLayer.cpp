#include "../IntegratedImpossibleList.hpp"
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/GJDifficultySprite.hpp>
#include <Geode/loader/Mod.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

class $modify(ILLLevelInfoLayer, LevelInfoLayer) {
    struct Fields {
        int customDifficulty = -1;
        int levelID = 0;
    };

    static void onModify(ModifyBase<ModifyDerive<ILLLevelInfoLayer, LevelInfoLayer>>& self) {
        (void)self.setHookPriority("LevelInfoLayer::init", Priority::Early);
    }

    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        if (m_starsIcon) m_starsIcon->setPositionY(m_starsIcon->getPositionY() - 3.0f);
        if (m_starsLabel) m_starsLabel->setPositionY(m_starsLabel->getPositionY() - 3.0f);

        if (level && Mod::get()->getSettingValue<bool>("show-custom-rates")) {
            m_fields->levelID = level->m_levelID.value();
            m_fields->customDifficulty = IntegratedImpossibleList::getCustomDifficulty(m_fields->levelID);
            if (IntegratedImpossibleList::getCustomRateSpriteName(m_fields->levelID) || m_fields->customDifficulty != -1) {
                scheduleOnce(schedule_selector(ILLLevelInfoLayer::applyCustomDifficulty), 0.0f);
            }
        }
        return true;
    }

    void applyCustomDifficulty(float) {
        if (auto customSprite = IntegratedImpossibleList::createCustomRateSprite(m_fields->levelID)) {
            if (!m_difficultySprite) {
                customSprite->removeFromParentAndCleanup(true);
                return;
            }

            auto parent = m_difficultySprite->getParent();
            if (!parent) {
                customSprite->removeFromParentAndCleanup(true);
                return;
            }

            if (auto oldSprite = parent->getChildByID("ill-custom-rate-icon")) {
                oldSprite->removeFromParentAndCleanup(true);
            }

            customSprite->setPosition(m_difficultySprite->getPosition());
            customSprite->setAnchorPoint(m_difficultySprite->getAnchorPoint());
            customSprite->setScale(m_difficultySprite->getScale());
            customSprite->setRotation(m_difficultySprite->getRotation());
            customSprite->setID("ill-custom-rate-icon");
            customSprite->setZOrder(m_difficultySprite->getZOrder() + 1);
            parent->addChild(customSprite);
            m_difficultySprite->setVisible(false);
            return;
        }

        if (m_fields->customDifficulty == -1 || !m_difficultySprite) return;
        m_difficultySprite->updateDifficultyFrame(m_fields->customDifficulty, GJDifficultyName::Long);
    }
};
