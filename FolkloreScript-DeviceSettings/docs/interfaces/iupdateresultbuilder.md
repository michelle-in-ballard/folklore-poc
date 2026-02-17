# Interface: IUpdateResultBuilder

Builder for constructing `IUpdateResult` instances.

## Methods

### updateStatus

```typescript
updateStatus(status: UpdateResultStatus): IUpdateResultBuilder
```

Sets the status on the builder.

| Parameter | Type | Description |
|-----------|------|-------------|
| `status` | `UpdateResultStatus` | The update result status. |

**Returns:** `IUpdateResultBuilder` — The builder for chaining.

---

### detailMessage

```typescript
detailMessage(message: string): IUpdateResultBuilder
```

Sets an optional detail message on the builder. Limited to 8192 characters.

| Parameter | Type | Description |
|-----------|------|-------------|
| `message` | `string` | A human-readable message. |

**Returns:** `IUpdateResultBuilder` — The builder for chaining.

---

### build

```typescript
build(): IUpdateResult
```

Builds the `IUpdateResult`.

**Throws:** `SettingsValidationError` if required fields are missing.

**Returns:** `IUpdateResult`
