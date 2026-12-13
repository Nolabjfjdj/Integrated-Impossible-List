#include <Geode/utils/web.hpp>

struct ILLLevel {
    int id = 0;
    int position = 0;
    std::string name;
};

namespace IntegratedImpossibleList {
    extern std::vector<ILLLevel> levels;
    extern bool loaded;

    void loadILL(
        geode::async::TaskHolder<geode::utils::web::WebResponse>&,
        geode::Function<void()>,
        geode::CopyableFunction<void(int)>
    );
}
