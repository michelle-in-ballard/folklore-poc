# Interface: ISettingEntry

Represents a single setting entry returned from a list operation.

## Methods

### getKey

```typescript
getKey(): string
```

The unique key of the setting.

---

### getDisplayName

```typescript
getDisplayName(): string
```

The display-friendly label for the setting.

---

### getCurrentValue

```typescript
getCurrentValue(): string
```

The current value as a string.

---

### getDefaultValue

```typescript
getDefaultValue(): string
```

The default value as a string.

---

### getValueType

```typescript
getValueType(): SettingValueType
```

The data type of the value.

---

### getCategory

```typescript
getCategory(): SettingCategory
```

The category this setting belongs to.

---

### isReadOnly

```typescript
isReadOnly(): boolean
```

Whether the setting is read-only.

---

### getConstraints

```typescript
getConstraints(): ISettingConstraints | null
```

Optional constraint information (e.g. min/max for range types).
