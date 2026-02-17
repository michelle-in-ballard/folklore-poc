# Device Settings TypeScript Guide

## Overview

The `@amzn/folklore-device-settings-manager` package provides a TypeScript API
for Folklore OS applications to interact with device-level settings. It follows
the Folklore turbo-module pattern with a server/handler architecture where the
platform sends requests and the application responds asynchronously.

## Architecture

```
┌─────────────────────┐     ┌──────────────────────────┐     ┌─────────────────┐
│  Folklore Platform   │────▶│  Native C++ TurboModule   │────▶│  TypeScript API  │
│  (Setting Requests) │     │  (FolkloreScriptDevice    │     │  (Your Handler)  │
│                     │◀────│   Settings)               │◀────│                  │
└─────────────────────┘     └──────────────────────────┘     └─────────────────┘
```

The flow works as follows:

1. The platform issues a setting request (get, update, or list).
2. The native C++ turbo-module receives the request and converts it to JSON.
3. The TypeScript bridge layer wraps the JSON into typed interface objects.
4. Your handler implementation processes the request and returns a response.
5. The response flows back through the bridge to the native layer.

## Setting Up the Server

```typescript
import {
  DeviceSettingsServerComponent,
} from '@amzn/folklore-device-settings-manager';

const component = new DeviceSettingsServerComponent();
const server = component.getOrMakeServer();
```

The `getOrMakeServer()` call is idempotent — it creates the native server
on the first call and returns the same instance on subsequent calls.

## Implementing the Handler

Your application must implement `IDeviceSettingsHandler` with three methods:

### handleGetSetting

Called when the platform requests the current value of a specific setting.

```typescript
async handleGetSetting(query: ISettingQuery): Promise<ISettingResponse> {
  const key = query.getKey();
  const category = query.getCategory();

  // Look up the setting in your application's data store
  const value = mySettingsStore.get(key);

  // Return a response object (you'll typically build this from your data)
  return myResponseFactory.create(key, value, SettingValueType.STRING, false);
}
```

### handleUpdateSetting

Called when the platform requests a change to a setting value.

```typescript
async handleUpdateSetting(request: ISettingUpdateRequest): Promise<IUpdateResult> {
  const key = request.getKey();
  const newValue = request.getNewValue();
  const options = request.getUpdateOptions();

  // Validate and apply the change
  const success = mySettingsStore.update(key, newValue);

  // Build and return the result
  const builder = component.makeUpdateResultBuilder();
  if (success) {
    return builder.updateStatus(UpdateResultStatus.SUCCESS).build();
  } else {
    return builder
      .updateStatus(UpdateResultStatus.INVALID_VALUE)
      .detailMessage('Value out of range for setting: ' + key)
      .build();
  }
}
```

### handleListSettings

Called when the platform requests all settings in a given category.

```typescript
async handleListSettings(
  category: SettingCategory,
  filter: ISettingFilter | null,
): Promise<ISettingEntry[]> {
  let settings = mySettingsStore.getByCategory(category);

  if (filter) {
    const prefix = filter.getKeyPrefix();
    if (prefix) {
      settings = settings.filter(s => s.key.startsWith(prefix));
    }
    if (!filter.getIncludeReadOnly()) {
      settings = settings.filter(s => !s.readOnly);
    }
  }

  return settings.map(s => myEntryFactory.create(s));
}
```

## Component-Scoped Handlers

If your application has multiple components that each manage their own
settings, you can register handlers per component:

```typescript
import { IComponentInstance } from '@amzn/react-native-folklore';

const myComponentInstance: IComponentInstance = /* ... */;
server.setHandlerForComponent(handler, myComponentInstance);
```

## Error Handling

The module defines three error types:

- `SettingsValidationError` — Thrown when building a response with invalid
  or missing fields (e.g. calling `build()` without setting a status).
- `SettingNotFoundError` — Available for your handler to throw when a
  requested setting key doesn't exist.
- `DeviceSettingsInternalError` — Thrown when the native layer fails to
  initialize or communicate.

## Setting Categories

Settings are organized into categories via the `SettingCategory` enum:

| Category | Use Case |
|----------|----------|
| `DISPLAY` | Brightness, resolution, HDR, color temperature |
| `AUDIO` | Volume, output mode, equalizer, surround sound |
| `NETWORK` | Wi-Fi, Ethernet, proxy, DNS |
| `ACCESSIBILITY` | Screen reader, magnification, closed captions |
| `POWER` | Sleep timer, standby mode, wake-on-LAN |
| `SYSTEM` | Language, timezone, software update preferences |
| `INPUT` | Remote mapping, CEC control, Bluetooth pairing |
| `PRIVACY` | Parental controls, data sharing, usage analytics |

## Update Options

When the platform sends an update request, it may include `IUpdateOptions`:

- `getPersistAcrossReboot()` — Whether the change survives a device restart.
- `getNotifyListeners()` — Whether other components should be notified.
- `getChangeReason()` — A human-readable reason for the change (e.g. "user request").

## Constraints

Settings returned from `handleListSettings` can include `ISettingConstraints`
to describe valid value ranges:

- For `RANGE` type: `getMinValue()`, `getMaxValue()`, `getStepValue()`
- For `ENUM` type: `getAllowedValues()`
