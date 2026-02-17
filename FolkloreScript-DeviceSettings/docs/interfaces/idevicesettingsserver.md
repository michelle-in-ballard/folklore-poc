# Interface: IDeviceSettingsServer

Server interface that provides the ability to register handlers for
device settings read and write operations.

## Methods

### setHandler

```typescript
setHandler(handler: IDeviceSettingsHandler): void
```

Registers a handler to receive callbacks for device settings operations.

| Parameter | Type | Description |
|-----------|------|-------------|
| `handler` | `IDeviceSettingsHandler` | The handler implementation to register. |

---

### setHandlerForComponent

```typescript
setHandlerForComponent(handler: IDeviceSettingsHandler, instance: IComponentInstance): void
```

Registers a handler scoped to a specific component instance.

| Parameter | Type | Description |
|-----------|------|-------------|
| `handler` | `IDeviceSettingsHandler` | The handler implementation to register. |
| `instance` | `IComponentInstance` | The component instance to scope the handler to. |
