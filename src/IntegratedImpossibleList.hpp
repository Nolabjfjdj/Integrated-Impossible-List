#include <Geode/utils/web.hpp>

struct ILLLevel {
    int id = 0;
    int position = 0;
    std::string name;
};

namespace IntegratedImpossibleList {
    extern std::vector<ILLLevel> levels;
    extern bool loaded;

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
