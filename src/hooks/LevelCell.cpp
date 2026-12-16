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

        if (Mod::get()->getSettingValue<bool>("show-custom-rates")) {
            auto levelID = level->m_levelID.value();
            auto difficultyContainer = m_mainLayer->getChildByID("difficulty-container");
            if (!difficultyContainer) difficultyContainer = m_mainLayer->getChildByID("grd-demon-icon-layer");

            if (difficultyContainer) {
                if (auto oldCustomSprite = difficultyContainer->getChildByID("ill-custom-rate-icon")) {
                    oldCustomSprite->removeFromParentAndCleanup(true);
                }
                if (auto oldDemonLabel = difficultyContainer->getChildByID("ill-custom-rate-demon-label")) {
                    oldDemonLabel->removeFromParentAndCleanup(true);
                }

                auto originalSprite = difficultyContainer->getChildByID("difficulty-sprite");
                if (!originalSprite) originalSprite = difficultyContainer->getChildByID("difficulty-face");

                if (originalSprite) {
                    originalSprite->setVisible(true);
                    if (auto customSprite = IntegratedImpossibleList::createCustomRateSprite(levelID)) {
                        auto originalSize = originalSprite->getContentSize();
                        auto customSize = customSprite->getContentSize();
                        customSprite->setPosition(originalSprite->getPosition());
                        customSprite->setAnchorPoint(originalSprite->getAnchorPoint());
                        customSprite->setRotation(originalSprite->getRotation());
                        if (originalSize.width > 0 && customSize.width > 0) {
                            customSprite->setScaleX(originalSprite->getScaleX() * originalSize.width / customSize.width * 1.5f);
                        }
                        if (originalSize.height > 0 && customSize.height > 0) {
                            customSprite->setScaleY(originalSprite->getScaleY() * originalSize.height / customSize.height * 1.5f);
                        }
                        customSprite->setID("ill-custom-rate-icon");
                        customSprite->setZOrder(originalSprite->getZOrder() + 1);
                        difficultyContainer->addChild(customSprite);
                        originalSprite->setVisible(false);

                        auto demonLabel = CCLabelBMFont::create("Demon", "bigFont.fnt");
                        if (demonLabel) {
                            demonLabel->setScale(0.35f);
                            demonLabel->setAnchorPoint({ 0.5f, 1.0f });
                            auto anchor = customSprite->getAnchorPoint();
                            auto scaledHeight = customSize.height * customSprite->getScaleY();
                            demonLabel->setPosition({
                                customSprite->getPositionX(),
                                customSprite->getPositionY() - scaledHeight * (1.0f - anchor.y) + 12.0f
                            });
                            demonLabel->setID("ill-custom-rate-demon-label");
                            demonLabel->setZOrder(customSprite->getZOrder());
                            difficultyContainer->addChild(demonLabel);
                        }
                    } else if (auto difficultySprite = typeinfo_cast<GJDifficultySprite*>(originalSprite)) {
                        auto customDifficulty = IntegratedImpossibleList::getCustomDifficulty(levelID);
                        if (customDifficulty != -1) {
                            difficultySprite->updateDifficultyFrame(customDifficulty, GJDifficultyName::Short);
                        }
                    }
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
