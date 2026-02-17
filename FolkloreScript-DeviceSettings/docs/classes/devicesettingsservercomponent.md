# Class: DeviceSettingsServerComponent

Main entry point for the Device Settings module. Provides factory methods
for obtaining the server singleton and building response objects.

## Methods

### getOrMakeServer

```typescript
getOrMakeServer(): IDeviceSettingsServer
```

Returns the singleton `IDeviceSettingsServer` instance, creating it and
initializing the native layer if necessary.

**Returns:** `IDeviceSettingsServer`

---

### makeUpdateResultBuilder

```typescript
makeUpdateResultBuilder(): IUpdateResultBuilder
```

Creates a new builder for constructing `IUpdateResult` instances.

**Returns:** `IUpdateResultBuilder`

---

### getMajorVersion (static)

```typescript
static getMajorVersion(): number
```

Returns the major version of this component.

---

### getMinorVersion (static)

```typescript
static getMinorVersion(): number
```

Returns the minor version of this component.

---

### getPatchVersion (static)

```typescript
static getPatchVersion(): number
```

Returns the patch version of this component.
