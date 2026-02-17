/*
 * FolkloreScriptDeviceSettings.cpp
 *
 * Native C++ implementation of the Device Settings turbo-module.
 * Handles bridging between the JavaScript callbacks and the APMF
 * device settings interfaces, including type conversions and
 * transaction management for asynchronous request/response flows.
 */

#include "FolkloreScriptDeviceSettings.h"

#include <apmf/apmf_base.h>
#include <apmf/array.h>
#include <apmf/array_view.h>
#include <apmf/data_object.h>
#include <apmf/process.h>
#include <apmf/ptr.h>
#include <apmf/string.h>
#include <apmf/iface/com/amazon/folklore/device/settings/IDeviceSettingsHandlerAsync.h>
#include <apmf/iface/com/amazon/folklore/device/settings/SettingCategory.h>
#include <apmf/iface/com/amazon/folklore/device/settings/SettingValueType.h>
#include <apmf/iface/com/amazon/folklore/device/settings/UpdateResultStatus.h>
#include <apmf/iface/com/amazon/folklore/device/settings/ISettingQuery.h>
#include <apmf/iface/com/amazon/folklore/device/settings/ISettingMetadata.h>
#include <apmf/iface/com/amazon/folklore/device/settings/ISettingUpdateRequest.h>
#include <apmf/iface/com/amazon/folklore/device/settings/IUpdateOptions.h>
#include <apmf/iface/com/amazon/folklore/device/settings/ISettingFilter.h>
#include <apmf/iface/com/amazon/folklore/device/settings/ISettingResponseBuilder.h>
#include <apmf/iface/com/amazon/folklore/device/settings/IUpdateResultBuilder.h>

#include <apmf/iface/com/amazon/folklore/runtime/IComponentInstance.h>
#include <apmf/iface/com/amazon/folklore/pkg/Component.h>
#include <apmf/iface/com/amazon/folklore/pkg/ComponentId.h>
#include <apmf/iface/com/amazon/folklore/pkg/ComponentType.h>
#include <apmf/iface/com/amazon/folklore/pkg/PackageId.h>

#include <JsonContainer/JsonContainer.h>

#include <functional>
#include <sstream>

using apmf::ApmfBase;
using apmf::BuilderFor;
using apmf::MakeBuilderFor;
using apmf::Ptr;
using apmf::View;
template <typename T>
using ApmfArray = apmf::Array<T>;
template <typename T>
using ApmfArrayView = apmf::ArrayView<T>;
using namespace apmf::iface::com::amazon::folklore::device::settings;
using namespace apmf::iface::com::amazon::folklore::runtime;
using namespace apmf::iface::com::amazon::folklore::pkg;

using namespace std;

namespace com::amazon::folklore::turbomodule {

static const int INTERNAL_ERROR(1);
static const int VALIDATION_ERROR(2);

/******************************************************************************
 *                         Type Conversions                                   *
 *****************************************************************************/

UpdateResultStatus UpdateResultStatusFromJson(double statusJson) {
    switch (static_cast<int>(statusJson)) {
        case 0: return UpdateResultStatus::SUCCESS;
        case 1: return UpdateResultStatus::KEY_NOT_FOUND;
        case 2: return UpdateResultStatus::INVALID_VALUE;
        case 3: return UpdateResultStatus::PERMISSION_DENIED;
        case 4: return UpdateResultStatus::DEVICE_LOCKED;
        case 5: return UpdateResultStatus::INTERNAL_FAILURE;
        default:
            TMERROR("UpdateResultStatusFromJson: unknown status, defaulting to INTERNAL_FAILURE");
            return UpdateResultStatus::INTERNAL_FAILURE;
    }
}

SettingValueType SettingValueTypeFromJson(double typeJson) {
    switch (static_cast<int>(typeJson)) {
        case 0: return SettingValueType::STRING;
        case 1: return SettingValueType::INTEGER;
        case 2: return SettingValueType::FLOAT;
        case 3: return SettingValueType::BOOLEAN;
        case 4: return SettingValueType::ENUM;
        case 5: return SettingValueType::RANGE;
        default:
            TMERROR("SettingValueTypeFromJson: unknown type, defaulting to STRING");
            return SettingValueType::STRING;
    }
}

NativeJSObject SettingMetadataJsonFromApmf(Ptr<ISettingMetadata> metadata) {
    NativeJSObject metadataJson;
    metadataJson["name"] = metadata->getName();
    metadataJson["value"] = metadata->getValue();
    return metadataJson;
}

NativeJSObject SettingQueryJsonFromApmf(Ptr<ISettingQuery> query) {
    NativeJSObject queryJson;
    queryJson["key"] = query->getKey();
    queryJson["category"] = static_cast<uint8_t>(query->getCategory());

    NativeJSArray metadataList;
    for (auto tag : query->getMetadataTags()) {
        metadataList.push_back(SettingMetadataJsonFromApmf(tag));
    }
    queryJson["metadataTags"] = metadataList;
    return queryJson;
}

NativeJSObject UpdateOptionsJsonFromApmf(Ptr<IUpdateOptions> options) {
    NativeJSObject optionsJson;
    if (options != nullptr) {
        optionsJson["persistAcrossReboot"] = options->getPersistAcrossReboot();
        optionsJson["notifyListeners"] = options->getNotifyListeners();
        auto reason = options->getChangeReason();
        if (reason != nullptr) {
            optionsJson["changeReason"] = std::string(*reason);
        }
    }
    return optionsJson;
}

NativeJSObject UpdateRequestJsonFromApmf(Ptr<ISettingUpdateRequest> request) {
    NativeJSObject requestJson;
    requestJson["key"] = request->getKey();
    requestJson["newValue"] = request->getNewValue();
    requestJson["category"] = static_cast<uint8_t>(request->getCategory());

    auto options = request->getUpdateOptions();
    if (options != nullptr) {
        requestJson["updateOptions"] = UpdateOptionsJsonFromApmf(options);
    }
    return requestJson;
}

NativeJSObject FilterJsonFromApmf(Ptr<ISettingFilter> filter) {
    NativeJSObject filterJson;
    if (filter != nullptr) {
        auto prefix = filter->getKeyPrefix();
        if (prefix != nullptr) {
            filterJson["keyPrefix"] = std::string(*prefix);
        }
        NativeJSArray valueTypes;
        for (auto vt : filter->getValueTypes()) {
            valueTypes.push_back(static_cast<double>(vt));
        }
        filterJson["valueTypes"] = valueTypes;
        filterJson["includeReadOnly"] = filter->getIncludeReadOnly();
    }
    return filterJson;
}

Ptr<ISettingResponse> SettingResponseFromJson(NativeJSObject responseJson) {
    auto builder = apmf::GetProcessObject()
                       ->getComponent("/com.amazon.folklore.device.settings")
                       .QueryInterface<IDeviceSettingsServerComponentAsync>()
                       ->makeSettingResponseBuilder();

    auto keyNode = responseJson.find("key");
    if (keyNode != responseJson.end() &&
        std::holds_alternative<std::string>(keyNode->second)) {
        builder->key(apmf::String(std::get<std::string>(keyNode->second)));
    }

    auto valueNode = responseJson.find("currentValue");
    if (valueNode != responseJson.end() &&
        std::holds_alternative<std::string>(valueNode->second)) {
        builder->currentValue(
            apmf::String(std::get<std::string>(valueNode->second)));
    }

    auto typeNode = responseJson.find("valueType");
    if (typeNode != responseJson.end() &&
        std::holds_alternative<double>(typeNode->second)) {
        builder->valueType(
            SettingValueTypeFromJson(std::get<double>(typeNode->second)));
    }

    auto readOnlyNode = responseJson.find("readOnly");
    if (readOnlyNode != responseJson.end() &&
        std::holds_alternative<bool>(readOnlyNode->second)) {
        builder->readOnly(std::get<bool>(readOnlyNode->second));
    }

    return builder->build();
}

Ptr<IUpdateResult> UpdateResultFromJson(NativeJSObject resultJson) {
    auto builder = apmf::GetProcessObject()
                       ->getComponent("/com.amazon.folklore.device.settings")
                       .QueryInterface<IDeviceSettingsServerComponentAsync>()
                       ->makeUpdateResultBuilder();

    auto statusNode = resultJson.find("status");
    if (statusNode != resultJson.end() &&
        std::holds_alternative<double>(statusNode->second)) {
        builder->updateStatus(
            UpdateResultStatusFromJson(std::get<double>(statusNode->second)));
    }

    auto messageNode = resultJson.find("message");
    if (messageNode != resultJson.end() &&
        std::holds_alternative<std::string>(messageNode->second)) {
        builder->detailMessage(
            apmf::String(std::get<std::string>(messageNode->second)));
    }

    return builder->build();
}


/******************************************************************************
 *                    APMF Handler Implementations                            *
 *****************************************************************************/

/**
 * Bridges get-setting requests from the APMF layer to the JS callback.
 */
struct DeviceSettingsGetHandlerAsync
    : ApmfBase<DeviceSettingsGetHandlerAsync, IDeviceSettingsGetHandlerAsync> {

    DeviceSettingsGetHandlerAsync(
        Callback getHandler,
        FolkloreScriptDeviceSettings* parent)
        : m_getHandler(std::move(getHandler)), m_parent(parent) {}

    void handleGetSetting(
        View<ISettingQuery> query,
        View<ISettingResponseListener> responseListener) {
        TMINFO("DeviceSettingsGetHandlerAsync::handleGetSetting invoked.");

        uint32_t txnId = m_parent->registerSettingResponseListener(responseListener);
        m_getHandler.invoke(txnId, SettingQueryJsonFromApmf(query));
    }

private:
    Callback m_getHandler;
    FolkloreScriptDeviceSettings* m_parent;
};

/**
 * Bridges update-setting requests from the APMF layer to the JS callback.
 */
struct DeviceSettingsUpdateHandlerAsync
    : ApmfBase<DeviceSettingsUpdateHandlerAsync, IDeviceSettingsUpdateHandlerAsync> {

    DeviceSettingsUpdateHandlerAsync(
        Callback updateHandler,
        FolkloreScriptDeviceSettings* parent)
        : m_updateHandler(std::move(updateHandler)), m_parent(parent) {}

    void handleUpdateSetting(
        View<ISettingUpdateRequest> request,
        View<IUpdateResultListener> resultListener) {
        TMINFO("DeviceSettingsUpdateHandlerAsync::handleUpdateSetting invoked.");

        uint32_t txnId = m_parent->registerUpdateResultListener(resultListener);
        m_updateHandler.invoke(txnId, UpdateRequestJsonFromApmf(request));
    }

private:
    Callback m_updateHandler;
    FolkloreScriptDeviceSettings* m_parent;
};

/**
 * Bridges list-settings requests from the APMF layer to the JS callback.
 */
struct DeviceSettingsListHandlerAsync
    : ApmfBase<DeviceSettingsListHandlerAsync, IDeviceSettingsListHandlerAsync> {

    DeviceSettingsListHandlerAsync(
        Callback listHandler,
        FolkloreScriptDeviceSettings* parent)
        : m_listHandler(std::move(listHandler)), m_parent(parent) {}

    void handleListSettings(
        SettingCategory category,
        View<ISettingFilter> filter,
        View<IListSettingsResultListener> resultListener) {
        TMINFO("DeviceSettingsListHandlerAsync::handleListSettings invoked.");

        uint32_t txnId = m_parent->registerListSettingsResultListener(resultListener);

        NativeJSObject filterJson;
        if (filter) {
            filterJson = FilterJsonFromApmf(filter);
            m_listHandler.invoke(txnId, static_cast<double>(category), filterJson);
        } else {
            m_listHandler.invoke(txnId, static_cast<double>(category), nullptr);
        }
    }

private:
    Callback m_listHandler;
    FolkloreScriptDeviceSettings* m_parent;
};

/**
 * Wraps a JS component instance object into the APMF IComponentInstance.
 */
struct InternalComponentInstance
    : ApmfBase<InternalComponentInstance, IComponentInstance> {

    InternalComponentInstance(NativeJSObject componentObject) {
        ComponentId componentId;
        ComponentType componentType;

        auto nameNode = componentObject.find("name");
        auto typeNode = componentObject.find("type");

        if (nameNode == componentObject.end() ||
            typeNode == componentObject.end() ||
            !std::holds_alternative<std::string>(nameNode->second) ||
            !std::holds_alternative<double>(typeNode->second)) {
            throw runtime_error("Invalid component object");
        }

        componentId.id = apmf::String(std::get<std::string>(nameNode->second));
        auto typeValue = std::get<double>(typeNode->second);

        switch (static_cast<int>(typeValue)) {
            case 0: componentType = ComponentType::INTERACTIVE; break;
            case 1: componentType = ComponentType::SERVICE; break;
            case 2: componentType = ComponentType::TASK; break;
            default: throw runtime_error("Invalid component type");
        }

        m_component = MakeBuilderFor<Component>()
                          .QueryInterface<BuilderFor<Component>>()
                          ->componentId(componentId)
                          ->componentType(componentType)
                          ->build()
                          .QueryInterface<Component>();
    }

    Ptr<Component> getComponent() {
        return m_component;
    }

private:
    Ptr<Component> m_component;
};

/******************************************************************************
 *                    Promise Helpers                                          *
 *****************************************************************************/

void rejectPromise(shared_ptr<Promise> promise, int errorCode, const string& errorString) {
    auto result = utils::json::JsonContainer::createJsonObject();
    result.insert("isSuccess", false);
    result.insert("errorCode", errorCode);
    result.insert("errorMessage", errorString);
    promise->resolve(result);
}

void resolvePromise(shared_ptr<Promise> promise) {
    auto result = utils::json::JsonContainer::createJsonObject();
    result.insert("isSuccess", true);
    promise->resolve(result);
}

/******************************************************************************
 *                    Module Construction & Registration                      *
 *****************************************************************************/

FolkloreScriptDeviceSettings::FolkloreScriptDeviceSettings()
    : FolkloreTurboModule("FolkloreDeviceSettingsManager") {}

void FolkloreScriptDeviceSettings::aggregateMethods(
    MethodAggregator<FolkloreTurboModule>& methodAggregator) const noexcept {
    methodAggregator.addMethod("getMajorVersion", 0,
        &FolkloreScriptDeviceSettings::getMajorVersion);
    methodAggregator.addMethod("getMinorVersion", 0,
        &FolkloreScriptDeviceSettings::getMinorVersion);
    methodAggregator.addMethod("getPatchVersion", 0,
        &FolkloreScriptDeviceSettings::getPatchVersion);
    methodAggregator.addMethod("setupDeviceSettingsServer", 0,
        &FolkloreScriptDeviceSettings::setupDeviceSettingsServer);
    methodAggregator.addMethod("setGetSettingHandler", 1,
        &FolkloreScriptDeviceSettings::setGetSettingHandler);
    methodAggregator.addMethod("setUpdateSettingHandler", 1,
        &FolkloreScriptDeviceSettings::setUpdateSettingHandler);
    methodAggregator.addMethod("setListSettingsHandler", 1,
        &FolkloreScriptDeviceSettings::setListSettingsHandler);
    methodAggregator.addMethod("setHandlersForComponent", 4,
        &FolkloreScriptDeviceSettings::setHandlersForComponent);
    methodAggregator.addMethod("handleGetSettingResponse", 2,
        &FolkloreScriptDeviceSettings::handleGetSettingResponse);
    methodAggregator.addMethod("handleUpdateSettingResponse", 2,
        &FolkloreScriptDeviceSettings::handleUpdateSettingResponse);
    methodAggregator.addMethod("handleListSettingsResponse", 2,
        &FolkloreScriptDeviceSettings::handleListSettingsResponse);
}

/******************************************************************************
 *                    Server Setup                                            *
 *****************************************************************************/

Promise FolkloreScriptDeviceSettings::setupDeviceSettingsServer() {
    TMINFO("FolkloreScriptDeviceSettings::setupDeviceSettingsServer invoked.");
    return Promise([this](std::shared_ptr<Promise> promise) {
        if (!this->m_serverComponent) {
            auto const settingsComponent =
                apmf::GetProcessObject()->getComponent("/com.amazon.folklore.device.settings");
            if (!settingsComponent) {
                rejectPromise(promise, INTERNAL_ERROR,
                    "FolkloreScriptDeviceSettings::setupDeviceSettingsServer "
                    "failed to get the process object.");
                return;
            }
            auto component =
                settingsComponent.TryQueryInterface<IDeviceSettingsServerComponentAsync>();
            if (!component) {
                rejectPromise(promise, INTERNAL_ERROR,
                    "FolkloreScriptDeviceSettings::setupDeviceSettingsServer "
                    "failed to create Device Settings Server Component.");
                return;
            }
            m_serverComponent = component;
        }
        try {
            this->m_settingsServer =
                this->m_serverComponent->getOrMakeServer()
                    .QueryInterface<IDeviceSettingsServerAsync>();
        } catch (...) {
            rejectPromise(promise, INTERNAL_ERROR,
                "FolkloreScriptDeviceSettings::setupDeviceSettingsServer "
                "server creation failed");
            return;
        }
        resolvePromise(promise);
    });
}

/******************************************************************************
 *                    Handler Registration                                    *
 *****************************************************************************/

Promise FolkloreScriptDeviceSettings::setGetSettingHandler(Callback handler) {
    TMINFO("FolkloreScriptDeviceSettings::setGetSettingHandler invoked.");
    return Promise([this, handler](std::shared_ptr<Promise> promise) {
        try {
            auto apmfHandler =
                Ptr<DeviceSettingsGetHandlerAsync>::Make(handler, this);
            this->m_settingsServer->setGetSettingHandler(apmfHandler);
            resolvePromise(promise);
        } catch (...) {
            rejectPromise(promise, INTERNAL_ERROR,
                "FolkloreScriptDeviceSettings::setGetSettingHandler failed");
        }
    });
}

Promise FolkloreScriptDeviceSettings::setUpdateSettingHandler(Callback handler) {
    TMINFO("FolkloreScriptDeviceSettings::setUpdateSettingHandler invoked.");
    return Promise([this, handler](std::shared_ptr<Promise> promise) {
        try {
            auto apmfHandler =
                Ptr<DeviceSettingsUpdateHandlerAsync>::Make(handler, this);
            this->m_settingsServer->setUpdateSettingHandler(apmfHandler);
            resolvePromise(promise);
        } catch (...) {
            rejectPromise(promise, INTERNAL_ERROR,
                "FolkloreScriptDeviceSettings::setUpdateSettingHandler failed");
        }
    });
}

Promise FolkloreScriptDeviceSettings::setListSettingsHandler(Callback handler) {
    TMINFO("FolkloreScriptDeviceSettings::setListSettingsHandler invoked.");
    return Promise([this, handler](std::shared_ptr<Promise> promise) {
        try {
            auto apmfHandler =
                Ptr<DeviceSettingsListHandlerAsync>::Make(handler, this);
            this->m_settingsServer->setListSettingsHandler(apmfHandler);
            resolvePromise(promise);
        } catch (...) {
            rejectPromise(promise, INTERNAL_ERROR,
                "FolkloreScriptDeviceSettings::setListSettingsHandler failed");
        }
    });
}

Promise FolkloreScriptDeviceSettings::setHandlersForComponent(
    Callback getHandler,
    Callback updateHandler,
    Callback listHandler,
    NativeJSObject componentInstance) {
    TMINFO("FolkloreScriptDeviceSettings::setHandlersForComponent invoked.");
    return Promise([this, getHandler, updateHandler, listHandler,
                    componentInstance](std::shared_ptr<Promise> promise) {
        try {
            auto apmfGetHandler =
                Ptr<DeviceSettingsGetHandlerAsync>::Make(getHandler, this);
            auto apmfUpdateHandler =
                Ptr<DeviceSettingsUpdateHandlerAsync>::Make(updateHandler, this);
            auto apmfListHandler =
                Ptr<DeviceSettingsListHandlerAsync>::Make(listHandler, this);
            Ptr<IComponentInstance> internalInstance =
                Ptr<InternalComponentInstance>::Make(componentInstance);

            this->m_settingsServer->setHandlersForComponent(
                apmfGetHandler, apmfUpdateHandler, apmfListHandler,
                internalInstance);
            resolvePromise(promise);
        } catch (...) {
            rejectPromise(promise, INTERNAL_ERROR,
                "FolkloreScriptDeviceSettings::setHandlersForComponent failed");
        }
    });
}

/******************************************************************************
 *                    Response Handling                                        *
 *****************************************************************************/

Promise FolkloreScriptDeviceSettings::handleGetSettingResponse(
    uint32_t transactionId,
    NativeJSObject responseJson) {
    return Promise([this, transactionId, responseJson](std::shared_ptr<Promise> promise) {
        try {
            auto it = this->m_settingResponseListeners.find(transactionId);
            if (it == this->m_settingResponseListeners.end()) {
                rejectPromise(promise, INTERNAL_ERROR,
                    "handleGetSettingResponse: unknown transaction ID");
                return;
            }
            auto listener = it->second;
            this->m_settingResponseListeners.erase(transactionId);

            Ptr<ISettingResponse> response = SettingResponseFromJson(responseJson);
            if (!response) {
                rejectPromise(promise, INTERNAL_ERROR,
                    "handleGetSettingResponse: invalid response payload");
                return;
            }
            listener->onSettingResponse(response);
            resolvePromise(promise);
        } catch (...) {
            rejectPromise(promise, INTERNAL_ERROR,
                "handleGetSettingResponse failed");
        }
    });
}

Promise FolkloreScriptDeviceSettings::handleUpdateSettingResponse(
    uint32_t transactionId,
    NativeJSObject resultJson) {
    return Promise([this, transactionId, resultJson](std::shared_ptr<Promise> promise) {
        try {
            auto it = this->m_updateResultListeners.find(transactionId);
            if (it == this->m_updateResultListeners.end()) {
                rejectPromise(promise, INTERNAL_ERROR,
                    "handleUpdateSettingResponse: unknown transaction ID");
                return;
            }
            auto listener = it->second;
            this->m_updateResultListeners.erase(transactionId);

            Ptr<IUpdateResult> result = UpdateResultFromJson(resultJson);
            if (!result) {
                rejectPromise(promise, INTERNAL_ERROR,
                    "handleUpdateSettingResponse: invalid result payload");
                return;
            }
            listener->onUpdateResult(result);
            resolvePromise(promise);
        } catch (...) {
            rejectPromise(promise, INTERNAL_ERROR,
                "handleUpdateSettingResponse failed");
        }
    });
}

Promise FolkloreScriptDeviceSettings::handleListSettingsResponse(
    uint32_t transactionId,
    NativeJSArray entriesJson) {
    return Promise([this, transactionId, entriesJson](std::shared_ptr<Promise> promise) {
        try {
            auto it = this->m_listSettingsResultListeners.find(transactionId);
            if (it == this->m_listSettingsResultListeners.end()) {
                rejectPromise(promise, INTERNAL_ERROR,
                    "handleListSettingsResponse: unknown transaction ID");
                return;
            }
            auto listener = it->second;
            this->m_listSettingsResultListeners.erase(transactionId);

            ApmfArray<Ptr<ISettingEntry>> entries;
            for (const auto& entryVariant : entriesJson) {
                if (std::holds_alternative<NativeJSObject>(entryVariant)) {
                    auto entryJson = std::get<NativeJSObject>(entryVariant);
                    auto entry = SettingEntryFromJson(entryJson);
                    if (entry) {
                        entries.push_back(entry);
                    }
                }
            }
            listener->onListSettingsResult(entries);
            resolvePromise(promise);
        } catch (...) {
            rejectPromise(promise, INTERNAL_ERROR,
                "handleListSettingsResponse failed");
        }
    });
}

/******************************************************************************
 *                    Transaction Management                                  *
 *****************************************************************************/

uint32_t FolkloreScriptDeviceSettings::generateTransactionId() {
    return m_transactionId.fetch_add(1);
}

uint32_t FolkloreScriptDeviceSettings::registerSettingResponseListener(
    View<ISettingResponseListener> listener) {
    uint32_t txnId = generateTransactionId();
    m_settingResponseListeners[txnId] = listener;
    return txnId;
}

uint32_t FolkloreScriptDeviceSettings::registerUpdateResultListener(
    View<IUpdateResultListener> listener) {
    uint32_t txnId = generateTransactionId();
    m_updateResultListeners[txnId] = listener;
    return txnId;
}

uint32_t FolkloreScriptDeviceSettings::registerListSettingsResultListener(
    View<IListSettingsResultListener> listener) {
    uint32_t txnId = generateTransactionId();
    m_listSettingsResultListeners[txnId] = listener;
    return txnId;
}

/******************************************************************************
 *                    Version Info                                            *
 *****************************************************************************/

int32_t FolkloreScriptDeviceSettings::getMajorVersion() { return 1; }
int32_t FolkloreScriptDeviceSettings::getMinorVersion() { return 0; }
int32_t FolkloreScriptDeviceSettings::getPatchVersion() { return 0; }

}  // namespace com::amazon::folklore::turbomodule
