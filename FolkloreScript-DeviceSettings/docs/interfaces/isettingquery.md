# Interface: ISettingQuery

Describes a query for a single device setting.

## Methods

### getKey

```typescript
getKey(): string
```

Returns the unique key identifying the setting.

---

### getCategory

```typescript
getCategory(): SettingCategory
```

Returns the category the setting belongs to.

---

### getMetadataTags

```typescript
getMetadataTags(): ISettingMetadata[]
```

Returns optional metadata tags associated with the query.
