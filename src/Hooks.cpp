#include "Hooks.h"

namespace this_plugin
{
    namespace
    {
        // Above the Mist Menu. The Loading Menu, also at this depth, is not open during the fade.
        constexpr auto RaisedFaderDepth = RE::UI_DEPTH_PRIORITY::kLoadingMenu;

        struct RaisedFader {
                RE::FaderMenu *menu = nullptr;
                RE::UI_DEPTH_PRIORITY depth = RE::UI_DEPTH_PRIORITY::kStandard;
        };
        RaisedFader raised;

        bool isAutoDoorFadeCallback(void *a_callback)
        {
            static REL::Relocation<std::uintptr_t> vtbl{RE::VTABLE___AutoDoorFadeCallback[0]};
            return a_callback && *static_cast<std::uintptr_t *>(a_callback) == vtbl.address();
        }

        void restoreFaderDepth()
        {
            if (raised.menu)
            {
                raised.menu->depthPriority = raised.depth;
                raised.menu = nullptr;
            }
        }

        struct FaderMenuProcessMessage {
                static RE::UI_MESSAGE_RESULTS thunk(RE::FaderMenu *a_menu, RE::UIMessage &a_message)
                {
                    const auto result = func(a_menu, a_message);
                    if (isAutoDoorFadeCallback(a_menu->GetRuntimeData().unk30))  // Fade done callback unk30
                    {
                        if (a_menu->depthPriority.get() != RaisedFaderDepth)
                        {
                            raised = {a_menu, a_menu->depthPriority.get()};
                            a_menu->depthPriority = RaisedFaderDepth;
                        }
                    }
                    else
                    {
                        raised.menu = nullptr;
                    }
                    return result;
                }
                static inline REL::Relocation<decltype(thunk)> func;
        };

        class LoadingMenuWatcher : public RE::BSTEventSink<RE::MenuOpenCloseEvent> {
            public:
                RE::BSEventNotifyControl ProcessEvent(const RE::MenuOpenCloseEvent *a_event,
                                                      RE::BSTEventSource<RE::MenuOpenCloseEvent> *) override
                {
                    if (a_event && a_event->opening && a_event->menuName == RE::LoadingMenu::MENU_NAME)
                    {
                        restoreFaderDepth();
                    }
                    return RE::BSEventNotifyControl::kContinue;
                }
        };
        LoadingMenuWatcher loadingMenuWatcher;
    }

    void Hooks::install()
    {
        REL::Relocation<std::uintptr_t> faderVtbl{RE::VTABLE_FaderMenu[0]};
        FaderMenuProcessMessage::func = faderVtbl.write_vfunc(4, FaderMenuProcessMessage::thunk);
        INFO("Automatic-door fade drawn above the Mist Menu");
    }

    void Hooks::registerEvents() { RE::UI::GetSingleton()->AddEventSink<RE::MenuOpenCloseEvent>(&loadingMenuWatcher); }
}
