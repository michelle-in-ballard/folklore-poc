/*
 * InternalTypes.ts
 *
 * Internal data transfer types used for communication between the
 * TypeScript layer and the native C++ turbo-module. These types
 * mirror the public API but use plain data properties instead of
 * getter methods, matching the JSON serialization format used by
 * the native bridge.
 */

import {SettingCategory, SettingValueType, UpdateResultStatus} from './DeviceSettings';

/** Internal representation of a setting query passed from native. */
export interface IInternalSettingQuery {
  key: string;
  category: SettingCategory;
  metadataTags: IInternalSettingMetadata[];
}

/** Internal representation of a metadata tag. */
export interface IInternalSettingMetadata {
  name: string;
  value: string;
}

/** Internal representation of a setting update request from native. */
export interface IInternalSettingUpdateRequest {
  key: string;
  newValue: string;
  category: SettingCategory;
  updateOptions: IInternalUpdateOptions | null;
}

/** Internal representation of update options. */
export interface IInternalUpdateOptions {
  persistAcrossReboot: boolean;
  notifyListeners: boolean;
  changeReason: string | null;
}

/** Internal representation of a setting filter from native. */
export interface IInternalSettingFilter {
  keyPrefix: string | null;
  valueTypes: SettingValueType[];
  includeReadOnly: boolean;
}

/** Internal representation of a setting response sent back to native. */
export interface IInternalSettingResponse {
  key: string;
  currentValue: string;
  valueType: SettingValueType;
  readOnly: boolean;
}

/** Internal representation of an update result sent back to native. */
export interface IInternalUpdateResult {
  status: UpdateResultStatus;
  message: string;
}

/** Internal representation of a setting entry for list operations. */
export interface IInternalSettingEntry {
  key: string;
  displayName: string;
  currentValue: string;
  defaultValue: string;
  valueType: SettingValueType;
  category: SettingCategory;
  readOnly: boolean;
  constraints: IInternalSettingConstraints | null;
}

/** Internal representation of setting constraints. */
export interface IInternalSettingConstraints {
  minValue: number | null;
  maxValue: number | null;
  stepValue: number | null;
  allowedValues: string[];
}

/**
 * Concrete class for serializing an update result back to native.
 */
export class InternalUpdateResultImpl implements IInternalUpdateResult {
  status: UpdateResultStatus;
  message: string;

  constructor(status: UpdateResultStatus, message: string) {
    this.status = status;
    this.message = message;
  }
}

/**
 * Concrete class for serializing a setting response back to native.
 */
export class InternalSettingResponseImpl implements IInternalSettingResponse {
  key: string;
  currentValue: string;
  valueType: SettingValueType;
  readOnly: boolean;

  constructor(
    key: string,
    currentValue: string,
    valueType: SettingValueType,
    readOnly: boolean,
  ) {
    this.key = key;
    this.currentValue = currentValue;
    this.valueType = valueType;
    this.readOnly = readOnly;
  }
}
