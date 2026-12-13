#include "IntegratedImpossibleList.hpp"
#include <Geode/Geode.hpp>
#include <jasmine/web.hpp>

using namespace geode::prelude;

std::vector<ILLLevel> IntegratedImpossibleList::levels;
bool IntegratedImpossibleList::loaded = false;

void IntegratedImpossibleList::loadILL(
    TaskHolder<web::WebResponse>& listener,
    Function<void()> success,
    CopyableFunction<void(int)> failure
) {
    listener.spawn(
        web::WebRequest().get("https://api.impossiblelevels.com/api/Levels"),
        [failure = std::move(failure), success = std::move(success)](web::WebResponse res) mutable {
            if (!res.ok()) return failure(res.code());

            auto json = res.json();
            if (!json.isOk()) return failure(res.code());

            auto array = json.unwrap().asArray();
            if (!array.isOk()) return failure(res.code());

            levels.clear();
            for (auto& item : array.unwrap()) {
                auto idString = item.get<std::string>("levelId");
                auto rank = item.get<int>("rank");
                auto visible = item.get<bool>("visible");
                auto name = item.get<std::string>("name");
                if (!idString.isOk() || !rank.isOk() || !visible.isOk() || !name.isOk()) continue;
                if (!visible.unwrap()) continue;

                auto id = utils::numFromString<int>(idString.unwrap());
                if (!id.isOk() || id.unwrap() <= 0 || rank.unwrap() <= 0) continue;

                levels.push_back({ id.unwrap(), rank.unwrap(), name.unwrap() });
            }

            std::ranges::sort(levels, {}, &ILLLevel::position);
            loaded = true;
            success();
        }
    );
}


static geode::async::TaskHolder<geode::utils::web::WebResponse> startupListener;

$execute {
    IntegratedImpossibleList::loadILL(startupListener, [] {}, [](int code) {
        geode::log::warn("ILL preload failed ({})", code);
    });
}
