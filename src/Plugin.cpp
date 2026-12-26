#include "Plugin.h"
#include "LogSetup.h"

#include "GameEventHandler.h"
#include "Util.h"

extern "C" DLLEXPORT bool SKSEPlugin_Load(const SKSE::LoadInterface *skse)
{
    LogSetup::initializeLogging();

    // Configure the plugin information in CMakeLists.txt
    INFO("'{} {}' by {} / Skyrim '{}'", Plugin::Name, Plugin::VersionString, Plugin::Author, REL::Module::get().version().string());
    // Logging is set up by LogSetup above (.log = false).
    // Trampoline: with .trampoline = true, trampolineSize bytes are reserved here, at Init,
    // from SKSE's shared branch pool even if no hook uses them. Size it to the hooks you
    // install (~14 bytes per 5-byte write_call/write_branch).
    // With .trampoline = false nothing is reserved, and write_call/write_branch fail
    // (report_and_fail) unless you call SKSE::GetTrampoline().create(size) first.
    // Use that for optional hooks, so you only reserve memory for hooks that are enabled.
    SKSE::Init(skse, {.log = false, .trampoline = false, .trampolineSize = 64});

    this_plugin::GameEventHandler::getInstance().onLoad(Plugin::Name);
    INFO("{} loaded.", Plugin::Name);
    return true;
}