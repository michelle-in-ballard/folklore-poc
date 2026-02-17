# Interface: IUpdateOptions

Options that control how a setting update is applied.

## Methods

### getPersistAcrossReboot

```typescript
getPersistAcrossReboot(): boolean
```

Whether the change should persist across device reboots.

---

### getNotifyListeners

```typescript
getNotifyListeners(): boolean
```

Whether to notify other registered listeners of the change.

---

### getChangeReason

```typescript
getChangeReason(): string | null
```

An optional reason string describing why the change was made.
