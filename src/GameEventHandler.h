#pragma once
#include "SkseMessagingListener.h"

namespace this_plugin {
    class GameEventHandler : public SkseMessagingListener<GameEventHandler> {
        private:
            GameEventHandler() {
                registerListener();
            };
            GameEventHandler(GameEventHandler &) = delete;
            GameEventHandler &operator=(GameEventHandler &&) = delete;
            void operator=(GameEventHandler &) = delete;

        public:
            [[nodiscard]] static GameEventHandler &getInstance() {
                static GameEventHandler instance;
                return instance;
            }

            void onLoad(std::string_view pluginName) override;
            void onDataLoaded() override;
    };
}
