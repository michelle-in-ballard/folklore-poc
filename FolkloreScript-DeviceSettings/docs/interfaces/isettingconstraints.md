# Interface: ISettingConstraints

Describes constraints on a setting value, such as numeric ranges
or allowed enum values.

## Methods

### getMinValue

```typescript
getMinValue(): number | null
```

Minimum allowed value for numeric settings. Null if not applicable.

---

### getMaxValue

```typescript
getMaxValue(): number | null
```

Maximum allowed value for numeric settings. Null if not applicable.

---

### getStepValue

```typescript
getStepValue(): number | null
```

Step increment for range-type settings. Null if not applicable.

---

### getAllowedValues

```typescript
getAllowedValues(): string[]
```

List of allowed string values for enum-type settings. Empty if not applicable.
