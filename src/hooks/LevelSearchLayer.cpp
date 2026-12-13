#include "../classes/IDListLayer.hpp"
#include <Geode/cocos/layers_scenes_transitions_nodes/CCTransition.h>
#include <Geode/modify/LevelSearchLayer.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>

using namespace geode::prelude;

class $modify(IDImpossibleListSearchLayer, LevelSearchLayer) {
    bool init(int searchType) {
        if (!LevelSearchLayer::init(searchType)) return false;

        auto impossibleListButtonSprite = CircleButtonSprite::createWithSprite("ID_demonBtn_001.png"_spr);
        impossibleListButtonSprite->getTopNode()->setScale(0.05f);
        impossibleListButtonSprite->setScale(0.8f);

        auto impossibleListButton = CCMenuItemSpriteExtra::create(
            impossibleListButtonSprite,
            this,
            menu_selector(IDImpossibleListSearchLayer::onImpossibleListLevels)
        );
        impossibleListButton->setID("impossible-list-button"_spr);

        if (auto menu = getChildByID("other-filter-menu")) {
            menu->addChild(impossibleListButton);
            menu->updateLayout();
        }

        return true;
    }

    void onImpossibleListLevels(CCObject*) {
        CCDirector::get()->pushScene(
            CCTransitionFade::create(0.5f, IDListLayer::scene())
        );
    }
};
