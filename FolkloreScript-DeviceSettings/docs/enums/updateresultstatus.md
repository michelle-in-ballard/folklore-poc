# Enum: UpdateResultStatus

Status codes returned after attempting to update a device setting.

| Member | Value | Description |
|--------|-------|-------------|
| `SUCCESS` | `0` | The setting was updated successfully. |
| `KEY_NOT_FOUND` | `1` | The setting key was not recognized by the device. |
| `INVALID_VALUE` | `2` | The provided value was outside the allowed range or type. |
| `PERMISSION_DENIED` | `3` | The caller does not have permission to modify this setting. |
| `DEVICE_LOCKED` | `4` | The device is in a state that prevents modification. |
| `INTERNAL_FAILURE` | `5` | An unexpected internal error occurred. |
