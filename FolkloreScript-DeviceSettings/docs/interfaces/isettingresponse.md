# Interface: ISettingResponse

Response returned when a setting value is read from the device.

## Methods

### getKey

```typescript
getKey(): string
```

The setting key that was queried.

---

### getCurrentValue

```typescript
getCurrentValue(): string
```

The current value of the setting as a string representation.

---

### getValueType

```typescript
getValueType(): SettingValueType
```

The data type of the setting value.

---

### isReadOnly

```typescript
isReadOnly(): boolean
```

Whether the setting is currently modifiable.
