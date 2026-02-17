# Interface: ISettingUpdateRequest

Describes a request to update a device setting.

## Methods

### getKey

```typescript
getKey(): string
```

The unique key of the setting to update.

---

### getNewValue

```typescript
getNewValue(): string
```

The new value to apply, as a string representation.

---

### getCategory

```typescript
getCategory(): SettingCategory
```

The category the setting belongs to.

---

### getUpdateOptions

```typescript
getUpdateOptions(): IUpdateOptions | null
```

Optional update options such as persistence and notification preferences.
