# Interface: IDeviceSettingsHandler

Handler interface that applications implement to respond to device
settings queries and update requests.

## Methods

### handleGetSetting

```typescript
handleGetSetting(query: ISettingQuery): Promise<ISettingResponse>
```

Called when a setting value is requested.

| Parameter | Type | Description |
|-----------|------|-------------|
| `query` | `ISettingQuery` | The query describing which setting to read. |

**Returns:** `Promise<ISettingResponse>`

---

### handleUpdateSetting

```typescript
handleUpdateSetting(request: ISettingUpdateRequest): Promise<IUpdateResult>
```

Called when a setting value update is requested.

| Parameter | Type | Description |
|-----------|------|-------------|
| `request` | `ISettingUpdateRequest` | The update request containing the key, value, and options. |

**Returns:** `Promise<IUpdateResult>`

---

### handleListSettings

```typescript
handleListSettings(category: SettingCategory, filter: ISettingFilter | null): Promise<ISettingEntry[]>
```

Called when a batch of settings is requested for a given category.

| Parameter | Type | Description |
|-----------|------|-------------|
| `category` | `SettingCategory` | The category to retrieve settings for. |
| `filter` | `ISettingFilter \| null` | Optional filter criteria to narrow results. |

**Returns:** `Promise<ISettingEntry[]>`
