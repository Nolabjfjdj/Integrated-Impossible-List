#include <Geode/Geode.hpp>
#include <Geode/utils/web.hpp>

struct ILLLevel {
    int id = 0;
    int position = 0;
    std::string name;
};

namespace IntegratedImpossibleList {
    using namespace geode::prelude;

    extern std::vector<ILLLevel> levels;
    extern bool loaded;

    inline const char* getCustomRateSpriteName(int levelID) {
        switch (levelID) {
            case 10314379:
            case 100856004:
                return "Supreme_Demon.png";

            case 151825257:
                return "Ultimate_Demon.png";

            case 95122145:
                return "Infinite_Demon.png";

            case 125173505:
            case 146615106:
                return "Grandpa_Demon.png";

            default:
                return nullptr;
        }
    }

    inline const char* getCustomRateName(int levelID) {
        switch (levelID) {
            case 10314379:
            case 100856004:
                return "Supreme Demon";

            case 151825257:
                return "Ultimate Demon";

            case 95122145:
                return "Infinite Demon";

            case 125173505:
            case 146615106:
                return "Grandpa Demon";

            default:
                return nullptr;
        }
    }

    inline cocos2d::CCSprite* createCustomRateSprite(int levelID) {
        switch (levelID) {
            case 10314379:
            case 100856004:
                return cocos2d::CCSprite::create("Supreme_Demon.png"_spr);

            case 151825257:
                return cocos2d::CCSprite::create("Ultimate_Demon.png"_spr);

            case 95122145:
                return cocos2d::CCSprite::create("Infinite_Demon.png"_spr);

            case 125173505:
            case 146615106:
                return cocos2d::CCSprite::create("Grandpa_Demon.png"_spr);

            default:
                return nullptr;
        }
    }

    inline int getCustomDifficulty(int levelID) {
        switch (levelID) {
            case 12556:
            case 35809:
            case 3543219:
                return 8;
            case 2346:
            case 2172:
            case 115640:
            case 334:
            case 103412:
                return 7;
            case 91181952:
            case 83583279:
                return 3;
            case 174:
            case 169:
            case 308:
            case 299:
            case 7867:
            case 828:
            case 83284:
                return 5;
            default:
                return -1;
        }
    }

    void loadILL(
        geode::async::TaskHolder<geode::utils::web::WebResponse>&,
        geode::Function<void()>,
        geode::CopyableFunction<void(int)>
    );
}
