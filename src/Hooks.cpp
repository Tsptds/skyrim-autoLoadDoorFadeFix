#include "Hooks.h"
namespace this_plugin {
    void Hooks::install() {
        // Install hooks here. Trampoline hooks (Hooking::writeCall) need trampoline memory:
        // see the note on SKSE::Init in Plugin.cpp.
    }

    void Hooks::quitGame() {
        INFO("Game quitting");
    }
}
