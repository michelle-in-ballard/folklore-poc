# Interface: ISettingFilter

Filter criteria for narrowing a list-settings query.

## Methods

### getKeyPrefix

```typescript
getKeyPrefix(): string | null
```

Returns a key prefix to match against. Null means no prefix filter.

---

### getValueTypes

```typescript
getValueTypes(): SettingValueType[]
```

Returns the value types to include. Empty array means all types.

---

### getIncludeReadOnly

```typescript
getIncludeReadOnly(): boolean
```

Whether to include read-only settings in the results.
