/*
 * FolkloreScriptDeviceSettings.h
 *
 * Native C++ header for the Device Settings turbo-module. Declares the
 * FolkloreScriptDeviceSettings class which bridges the JavaScript layer
 * with the APMF device settings interfaces.
 */

#ifndef FOLKLORE_SCRIPT_DEVICE_SETTINGS_H
#define FOLKLORE_SCRIPT_DEVICE_SETTINGS_H

#include <Folklore/turbomodule/FolkloreTurboModule.h>
#include <Folklore/turbomodule/Promise.h>

#include <apmf/ptr.h>
#include <apmf/iface/com/amazon/folklore/device/settings/IDeviceSettingsServerComponentAsync.h>
#include <apmf/iface/com/amazon/folklore/device/settings/IDeviceSettingsServerAsync.h>
#include <apmf/iface/com/amazon/folklore/device/settings/ISettingResponseListener.h>
#include <apmf/iface/com/amazon/folklore/device/settings/IUpdateResultListener.h>
#include <apmf/iface/com/amazon/folklore/device/settings/IListSettingsResultListener.h>

#include <atomic>
#include <unordered_map>

namespace com::amazon::folklore::turbomodule {

/**
 * Native turbo-module that exposes device settings read/write/list
 * operations to the JavaScript layer via the Folklore bridge.
 */
class FolkloreScriptDeviceSettings
    : public com::amazon::folklore::turbomodule::FolkloreTurboModule {
public:
    FolkloreScriptDeviceSettings();

    void aggregateMethods(
        MethodAggregator<com::amazon::folklore::turbomodule::FolkloreTurboModule>&
            methodAggregator) const noexcept;

    int32_t getMajorVersion();
    int32_t getMinorVersion();
    int32_t getPatchVersion();

    /**
     * Initializes the native device settings server component.
     *
     * @return Promise that resolves with success/failure status.
     */
    Promise setupDeviceSettingsServer();

    /**
     * Registers a JS callback to handle get-setting requests.
     *
     * @param handler The callback to invoke on get-setting requests.
     * @return Promise resolving on successful registration.
     */
    Promise setGetSettingHandler(
        com::amazon::folklore::turbomodule::Callback handler);

    /**
     * Registers a JS callback to handle update-setting requests.
     *
     * @param handler The callback to invoke on update requests.
     * @return Promise resolving on successful registration.
     */
    Promise setUpdateSettingHandler(
        com::amazon::folklore::turbomodule::Callback handler);

    /**
     * Registers a JS callback to handle list-settings requests.
     *
     * @param handler The callback to invoke on list requests.
     * @return Promise resolving on successful registration.
     */
    Promise setListSettingsHandler(
        com::amazon::folklore::turbomodule::Callback handler);

    /**
     * Registers all three handlers scoped to a specific component.
     *
     * @param getHandler Callback for get-setting requests.
     * @param updateHandler Callback for update-setting requests.
     * @param listHandler Callback for list-settings requests.
     * @param componentInstance The target component.
     * @return Promise resolving on successful registration.
     */
    Promise setHandlersForComponent(
        com::amazon::folklore::turbomodule::Callback getHandler,
        com::amazon::folklore::turbomodule::Callback updateHandler,
        com::amazon::folklore::turbomodule::Callback listHandler,
        com::amazon::folklore::turbomodule::NativeJSObject componentInstance);

    /**
     * Sends a get-setting response back to the native listener.
     *
     * @param transactionId The originating transaction identifier.
     * @param responseJson The serialized setting response.
     * @return Promise resolving on success.
     */
    Promise handleGetSettingResponse(
        uint32_t transactionId,
        com::amazon::folklore::turbomodule::NativeJSObject responseJson);

    /**
     * Sends an update-setting result back to the native listener.
     *
     * @param transactionId The originating transaction identifier.
     * @param resultJson The serialized update result.
     * @return Promise resolving on success.
     */
    Promise handleUpdateSettingResponse(
        uint32_t transactionId,
        com::amazon::folklore::turbomodule::NativeJSObject resultJson);

    /**
     * Sends a list-settings result back to the native listener.
     *
     * @param transactionId The originating transaction identifier.
     * @param entriesJson The serialized array of setting entries.
     * @return Promise resolving on success.
     */
    Promise handleListSettingsResponse(
        uint32_t transactionId,
        com::amazon::folklore::turbomodule::NativeJSArray entriesJson);

    /**
     * Registers a response listener for a get-setting transaction.
     *
     * @param listener The listener to register.
     * @return The generated transaction ID.
     */
    uint32_t registerSettingResponseListener(
        apmf::View<apmf::iface::com::amazon::folklore::device::settings::
                        ISettingResponseListener> listener);

    /**
     * Registers a result listener for an update-setting transaction.
     *
     * @param listener The listener to register.
     * @return The generated transaction ID.
     */
    uint32_t registerUpdateResultListener(
        apmf::View<apmf::iface::com::amazon::folklore::device::settings::
                        IUpdateResultListener> listener);

    /**
     * Registers a result listener for a list-settings transaction.
     *
     * @param listener The listener to register.
     * @return The generated transaction ID.
     */
    uint32_t registerListSettingsResultListener(
        apmf::View<apmf::iface::com::amazon::folklore::device::settings::
                        IListSettingsResultListener> listener);

private:
    apmf::Ptr<apmf::iface::com::amazon::folklore::device::settings::
                  IDeviceSettingsServerAsync>
        m_settingsServer;
    apmf::Ptr<apmf::iface::com::amazon::folklore::device::settings::
                  IDeviceSettingsServerComponentAsync>
        m_serverComponent;

    std::atomic<uint32_t> m_transactionId{0};

    std::unordered_map<
        uint32_t,
        apmf::Ptr<apmf::iface::com::amazon::folklore::device::settings::
                      ISettingResponseListener>>
        m_settingResponseListeners;

    std::unordered_map<
        uint32_t,
        apmf::Ptr<apmf::iface::com::amazon::folklore::device::settings::
                      IUpdateResultListener>>
        m_updateResultListeners;

    std::unordered_map<
        uint32_t,
        apmf::Ptr<apmf::iface::com::amazon::folklore::device::settings::
                      IListSettingsResultListener>>
        m_listSettingsResultListeners;

    uint32_t generateTransactionId();
};

}  // namespace com::amazon::folklore::turbomodule

#endif  // FOLKLORE_SCRIPT_DEVICE_SETTINGS_H
