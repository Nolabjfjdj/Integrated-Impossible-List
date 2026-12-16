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
        if (!m_difficultySprite) return;

        if (auto customSprite = IntegratedImpossibleList::createCustomRateSprite(m_fields->levelID)) {
            auto parent = m_difficultySprite->getParent();
            if (!parent) return;

            if (auto oldSprite = parent->getChildByID("ill-custom-rate-icon")) {
                oldSprite->removeFromParentAndCleanup(true);
            }
            if (auto oldLabel = parent->getChildByID("ill-custom-rate-name")) {
                oldLabel->removeFromParentAndCleanup(true);
            }

            auto originalSize = m_difficultySprite->getContentSize();
            auto customSize = customSprite->getContentSize();
            customSprite->setPosition(m_difficultySprite->getPosition());
            customSprite->setAnchorPoint(m_difficultySprite->getAnchorPoint());
            customSprite->setRotation(m_difficultySprite->getRotation());
            if (originalSize.width > 0 && customSize.width > 0) {
                customSprite->setScaleX(m_difficultySprite->getScaleX() * originalSize.width / customSize.width * 1.5f);
            }
            if (originalSize.height > 0 && customSize.height > 0) {
                customSprite->setScaleY(m_difficultySprite->getScaleY() * originalSize.height / customSize.height * 1.5f);
            }
            customSprite->setID("ill-custom-rate-icon");
            customSprite->setZOrder(m_difficultySprite->getZOrder() + 1);
            parent->addChild(customSprite);
            m_difficultySprite->setVisible(false);

            if (auto rateName = IntegratedImpossibleList::getCustomRateName(m_fields->levelID)) {
                std::string twoLineName = rateName;
                auto split = twoLineName.find(' ');
                if (split != std::string::npos) {
                    twoLineName.replace(split, 1, "\n");
                }
                auto label = CCLabelBMFont::create(twoLineName.c_str(), "bigFont.fnt");
                if (label) {
                    label->setScale(0.35f);
                    label->setAnchorPoint({ 0.5f, 1.0f });
                    auto anchor = customSprite->getAnchorPoint();
                    auto scaledHeight = customSize.height * customSprite->getScaleY();
                    label->setPosition({
                        customSprite->getPositionX(),
                        customSprite->getPositionY() - scaledHeight * (1.0f - anchor.y) - 4.0f
                    });
                    label->setID("ill-custom-rate-name");
                    label->setZOrder(customSprite->getZOrder());
                    parent->addChild(label);
                }
            }
            return;
        }

        if (m_fields->customDifficulty == -1) return;
        m_difficultySprite->setVisible(true);
        m_difficultySprite->updateDifficultyFrame(m_fields->customDifficulty, GJDifficultyName::Long);
    }
};
