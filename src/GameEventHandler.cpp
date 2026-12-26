#include "GameEventHandler.h"
#include "Hooks.h"

namespace this_plugin {
    void GameEventHandler::onLoad(std::string_view) {
        Hooks::install();
    }

    void GameEventHandler::onDataLoaded() {
        Hooks::registerEvents();
    }
}
