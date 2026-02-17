/*
 * AutoLinkInit.cpp
 *
 * Registers the FolkloreScriptDeviceSettings turbo-module with the
 * Folklore runtime so it can be discovered and loaded by the JS layer.
 */
#include <Folklore/turbomodule/FolkloreTurboModuleRegistration.h>

#include "turbo-modules/FolkloreScriptDeviceSettings.h"

extern "C" {
__attribute__((visibility("default"))) void autoLinkFolkloreTurboModulesV1() noexcept {
    using namespace com::amazon::folklore::turbomodule;
    FOLKLORE_REGISTER_TURBO_MODULE_WITH_NAME(
        "FolkloreDeviceSettingsManager", FolkloreScriptDeviceSettings);
}
}
