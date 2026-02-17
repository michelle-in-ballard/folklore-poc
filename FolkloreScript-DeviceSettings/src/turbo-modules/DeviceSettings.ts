/*
 * DeviceSettings.ts
 *
 * Public API types, interfaces, enums, and error classes for the
 * Device Settings turbo-module. This module allows Folklore OS applications
 * to read and write device-level settings such as display brightness,
 * audio output mode, network configuration, and accessibility preferences.
 */

import {IComponentInstance} from '@amzn/react-native-folklore';

/******************************************************************************
 *                                                                            *
 *                                Exceptions                                  *
 *                                                                            *
 *****************************************************************************/

/**
 * Error thrown when a setting key or value fails validation.
 */
export class SettingsValidationError extends Error {
  constructor(msg: string) {
    super(msg);
    Object.setPrototypeOf(this, SettingsValidationError.prototype);
  }
}

/**
 * Error thrown when a requested setting is not found on the device.
 */
export class SettingNotFoundError extends Error {
  constructor(msg: string) {
    super(msg);
    Object.setPrototypeOf(this, SettingNotFoundError.prototype);
  }
}

/**
 * Error thrown when an internal setup or communication failure occurs.
 */
export class DeviceSettingsInternalError extends Error {
  constructor(msg: string) {
    super(msg);
    Object.setPrototypeOf(this, DeviceSettingsInternalError.prototype);
  }
}

/******************************************************************************
 *                                                                            *
 *                            SettingCategory                                 *
 *                                                                            *
 *****************************************************************************/

/**
 * Enum representing the category a device setting belongs to.
 */
export enum SettingCategory {
  /** Display-related settings such as brightness, resolution, HDR mode. */
  DISPLAY = 0,
  /** Audio-related settings such as volume, output mode, equalizer. */
  AUDIO = 1,
  /** Network-related settings such as Wi-Fi, Ethernet, proxy. */
  NETWORK = 2,
  /** Accessibility settings such as screen reader, magnification, captions. */
  ACCESSIBILITY = 3,
  /** Power management settings such as sleep timer, standby mode. */
  POWER = 4,
  /** System-level settings such as language, timezone, software update. */
  SYSTEM = 5,
  /** Input-related settings such as remote control mapping, CEC control. */
  INPUT = 6,
  /** Privacy and security settings such as parental controls, data sharing. */
  PRIVACY = 7,
}

/**
 * Enum describing the data type of a setting value.
 */
export enum SettingValueType {
  STRING = 0,
  INTEGER = 1,
  FLOAT = 2,
  BOOLEAN = 3,
  ENUM = 4,
  RANGE = 5,
}

/**
 * Status codes returned after attempting to update a device setting.
 */
export enum UpdateResultStatus {
  SUCCESS = 0,
  KEY_NOT_FOUND = 1,
  INVALID_VALUE = 2,
  PERMISSION_DENIED = 3,
  DEVICE_LOCKED = 4,
  INTERNAL_FAILURE = 5,
}

/**
 * Server interface that provides the ability to register handlers for
 * device settings read and write operations.
 */
export interface IDeviceSettingsServer {
  setHandler(handler: IDeviceSettingsHandler): void;
  setHandlerForComponent(handler: IDeviceSettingsHandler, instance: IComponentInstance): void;
}

/**
 * Handler interface that applications implement to respond to device
 * settings queries and update requests.
 */
export interface IDeviceSettingsHandler {
  handleGetSetting(query: ISettingQuery): Promise<ISettingResponse>;
  handleUpdateSetting(request: ISettingUpdateRequest): Promise<IUpdateResult>;
  handleListSettings(
    category: SettingCategory,
    filter: ISettingFilter | null,
  ): Promise<ISettingEntry[]>;
}

export interface ISettingQuery {
  getKey(): string;
  getCategory(): SettingCategory;
  getMetadataTags(): ISettingMetadata[];
}

export interface ISettingMetadata {
  getName(): string;
  getValue(): string;
}

export interface ISettingResponse {
  getKey(): string;
  getCurrentValue(): string;
  getValueType(): SettingValueType;
  isReadOnly(): boolean;
}

export interface ISettingUpdateRequest {
  getKey(): string;
  getNewValue(): string;
  getCategory(): SettingCategory;
  getUpdateOptions(): IUpdateOptions | null;
}

export interface IUpdateOptions {
  getPersistAcrossReboot(): boolean;
  getNotifyListeners(): boolean;
  getChangeReason(): string | null;
}

export interface IUpdateResult {
  getStatus(): UpdateResultStatus;
  getMessage(): string;
}

export interface IUpdateResultBuilder {
  updateStatus(status: UpdateResultStatus): IUpdateResultBuilder;
  detailMessage(message: string): IUpdateResultBuilder;
  build(): IUpdateResult;
}

export interface ISettingFilter {
  getKeyPrefix(): string | null;
  getValueTypes(): SettingValueType[];
  getIncludeReadOnly(): boolean;
}

export interface ISettingEntry {
  getKey(): string;
  getDisplayName(): string;
  getCurrentValue(): string;
  getDefaultValue(): string;
  getValueType(): SettingValueType;
  getCategory(): SettingCategory;
  isReadOnly(): boolean;
  getConstraints(): ISettingConstraints | null;
}

export interface ISettingConstraints {
  getMinValue(): number | null;
  getMaxValue(): number | null;
  getStepValue(): number | null;
  getAllowedValues(): string[];
}
