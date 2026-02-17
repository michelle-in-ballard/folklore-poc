# @amzn/folklore-device-settings-manager

A Folklore OS turbo-module that provides a TypeScript API for reading, writing,
and listing device-level settings. Applications implement the
`IDeviceSettingsHandler` interface to respond to setting queries and
update requests from the platform.

## Quick Start

```typescript
import {
  DeviceSettingsServerComponent,
  IDeviceSettingsHandler,
  ISettingQuery,
  ISettingResponse,
  ISettingUpdateRequest,
  IUpdateResult,
  ISettingEntry,
  SettingCategory,
  ISettingFilter,
} from '@amzn/folklore-device-settings-manager';

const component = new DeviceSettingsServerComponent();
const server = component.getOrMakeServer();

const handler: IDeviceSettingsHandler = {
  async handleGetSetting(query: ISettingQuery): Promise<ISettingResponse> {
    // Return the current value for the requested setting key
  },

  async handleUpdateSetting(request: ISettingUpdateRequest): Promise<IUpdateResult> {
    // Apply the setting change and return the result
    const builder = component.makeUpdateResultBuilder();
    return builder.updateStatus(UpdateResultStatus.SUCCESS).build();
  },

  async handleListSettings(
    category: SettingCategory,
    filter: ISettingFilter | null,
  ): Promise<ISettingEntry[]> {
    // Return all settings matching the category and filter
  },
};

server.setHandler(handler);
```

## Module Structure

| File | Description |
|------|-------------|
| `DeviceSettings.ts` | Public API types, interfaces, enums, and error classes |
| `DeviceSettingsServerComponent.ts` | Factory class and concrete implementations |
| `FolkloreScriptDeviceSettings.ts` | TurboModule native bridge specification |
| `InternalTypes.ts` | Internal wire types for native communication |

## API Reference

See the [modules documentation](./modules.md) for the full API reference.
