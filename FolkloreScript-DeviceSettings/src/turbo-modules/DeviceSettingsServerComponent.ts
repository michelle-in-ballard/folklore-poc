/*
 * DeviceSettingsServerComponent.ts
 *
 * Factory class and concrete implementations for the Device Settings
 * turbo-module. This file bridges the public API interfaces with the
 * native turbo-module by converting between internal wire types and
 * the public getter-based interfaces.
 */

import {
  ISettingQuery,
  ISettingMetadata,
  ISettingResponse,
  ISettingUpdateRequest,
  IUpdateOptions,
  IUpdateResult,
  IUpdateResultBuilder,
  IDeviceSettingsServer,
  IDeviceSettingsHandler,
  ISettingFilter,
  ISettingEntry,
  ISettingConstraints,
  SettingCategory,
  SettingValueType,
  UpdateResultStatus,
  SettingsValidationError,
  DeviceSettingsInternalError,
} from './DeviceSettings';
import {IComponentInstance} from '@amzn/react-native-folklore';
import FolkloreScriptDeviceSettings from './FolkloreScriptDeviceSettings';
import {
  IInternalSettingQuery,
  IInternalSettingMetadata,
  IInternalSettingUpdateRequest,
  IInternalUpdateOptions,
  IInternalSettingFilter,
  IInternalSettingEntry,
  IInternalSettingConstraints,
  InternalUpdateResultImpl,
  InternalSettingResponseImpl,
} from './InternalTypes';

// Error codes matching the native layer
const INTERNAL_ERROR: number = 1;

function throwErrorIfNecessary(obj: any, errorMessage: string) {
  if (obj.isSuccess) {
    return;
  }
  const message = errorMessage + ', error=' + obj.errorMessage;
  if (obj.errorCode === INTERNAL_ERROR) {
    throw new DeviceSettingsInternalError(message);
  } else {
    throw new DeviceSettingsInternalError(message);
  }
}

/******************************************************************************
 *                                                                            *
 *                    DeviceSettingsServerComponent                           *
 *                                                                            *
 *****************************************************************************/

/**
 * DeviceSettingsServerComponent is the main entry point for the Device
 * Settings module. It provides factory methods for obtaining the server
 * singleton and building response objects.
 */
export class DeviceSettingsServerComponent {
  private static server: DeviceSettingsServer;

  /**
   * Returns the singleton {@link IDeviceSettingsServer} instance,
   * creating it and initializing the native layer if necessary.
   */
  getOrMakeServer(): IDeviceSettingsServer {
    if (!DeviceSettingsServerComponent.server) {
      DeviceSettingsServerComponent.server = new DeviceSettingsServer();
      FolkloreScriptDeviceSettings.setupDeviceSettingsServer().then(obj => {
        throwErrorIfNecessary(
          obj,
          'DeviceSettingsServerComponent::getOrMakeServer failed to setup native device settings server',
        );
      });
    }
    return DeviceSettingsServerComponent.server;
  }

  /**
   * Creates a new builder for constructing {@link IUpdateResult} instances.
   */
  makeUpdateResultBuilder(): IUpdateResultBuilder {
    return new UpdateResultBuilder();
  }

  /** Returns the major version of this component. */
  static getMajorVersion(): number {
    return 1;
  }

  /** Returns the minor version of this component. */
  static getMinorVersion(): number {
    return 0;
  }

  /** Returns the patch version of this component. */
  static getPatchVersion(): number {
    return 0;
  }
}

export default DeviceSettingsServerComponent;

/******************************************************************************
 *                                                                            *
 *                       DeviceSettingsServer                                 *
 *                                                                            *
 *****************************************************************************/

/**
 * Concrete implementation of {@link IDeviceSettingsServer} that delegates
 * to the native turbo-module and converts between internal and public types.
 */
class DeviceSettingsServer implements IDeviceSettingsServer {
  handler?: IDeviceSettingsHandler;

  constructor() {}

  setHandler(handler: IDeviceSettingsHandler): void {
    // Register get-setting handler
    const internalGetHandler = (
      transactionId: number,
      internalQuery: IInternalSettingQuery,
    ) => {
      const query = new SettingQuery(
        internalQuery.key,
        internalQuery.category,
        internalQuery.metadataTags,
      );
      handler.handleGetSetting(query).then(response => {
        const internalResponse = new InternalSettingResponseImpl(
          response.getKey(),
          response.getCurrentValue(),
          response.getValueType(),
          response.isReadOnly(),
        );
        FolkloreScriptDeviceSettings.handleGetSettingResponse(
          transactionId,
          internalResponse,
        );
      });
    };

    // Register update-setting handler
    const internalUpdateHandler = (
      transactionId: number,
      internalRequest: IInternalSettingUpdateRequest,
    ) => {
      const request = new SettingUpdateRequest(
        internalRequest.key,
        internalRequest.newValue,
        internalRequest.category,
        internalRequest.updateOptions,
      );
      handler.handleUpdateSetting(request).then(result => {
        const internalResult = new InternalUpdateResultImpl(
          result.getStatus(),
          result.getMessage(),
        );
        FolkloreScriptDeviceSettings.handleUpdateSettingResponse(
          transactionId,
          internalResult,
        );
      });
    };

    // Register list-settings handler
    const internalListHandler = (
      transactionId: number,
      category: number,
      internalFilter: IInternalSettingFilter | null,
    ) => {
      const filter = internalFilter
        ? new SettingFilter(
            internalFilter.keyPrefix,
            internalFilter.valueTypes,
            internalFilter.includeReadOnly,
          )
        : null;
      handler
        .handleListSettings(category as SettingCategory, filter)
        .then(entries => {
          const internalEntries: IInternalSettingEntry[] = entries.map(
            entry => ({
              key: entry.getKey(),
              displayName: entry.getDisplayName(),
              currentValue: entry.getCurrentValue(),
              defaultValue: entry.getDefaultValue(),
              valueType: entry.getValueType(),
              category: entry.getCategory(),
              readOnly: entry.isReadOnly(),
              constraints: serializeConstraints(entry.getConstraints()),
            }),
          );
          FolkloreScriptDeviceSettings.handleListSettingsResponse(
            transactionId,
            internalEntries,
          );
        });
    };

    FolkloreScriptDeviceSettings.setGetSettingHandler(internalGetHandler);
    FolkloreScriptDeviceSettings.setUpdateSettingHandler(internalUpdateHandler);
    FolkloreScriptDeviceSettings.setListSettingsHandler(internalListHandler);
  }

  setHandlerForComponent(
    handler: IDeviceSettingsHandler,
    instance: IComponentInstance,
  ): void {
    if (instance === undefined || instance === null) {
      throw new SettingsValidationError('Component instance is not set');
    }

    const internalGetHandler = (
      transactionId: number,
      internalQuery: IInternalSettingQuery,
    ) => {
      const query = new SettingQuery(
        internalQuery.key,
        internalQuery.category,
        internalQuery.metadataTags,
      );
      handler.handleGetSetting(query).then(response => {
        const internalResponse = new InternalSettingResponseImpl(
          response.getKey(),
          response.getCurrentValue(),
          response.getValueType(),
          response.isReadOnly(),
        );
        FolkloreScriptDeviceSettings.handleGetSettingResponse(
          transactionId,
          internalResponse,
        );
      });
    };

    const internalUpdateHandler = (
      transactionId: number,
      internalRequest: IInternalSettingUpdateRequest,
    ) => {
      const request = new SettingUpdateRequest(
        internalRequest.key,
        internalRequest.newValue,
        internalRequest.category,
        internalRequest.updateOptions,
      );
      handler.handleUpdateSetting(request).then(result => {
        const internalResult = new InternalUpdateResultImpl(
          result.getStatus(),
          result.getMessage(),
        );
        FolkloreScriptDeviceSettings.handleUpdateSettingResponse(
          transactionId,
          internalResult,
        );
      });
    };

    const internalListHandler = (
      transactionId: number,
      category: number,
      internalFilter: IInternalSettingFilter | null,
    ) => {
      const filter = internalFilter
        ? new SettingFilter(
            internalFilter.keyPrefix,
            internalFilter.valueTypes,
            internalFilter.includeReadOnly,
          )
        : null;
      handler
        .handleListSettings(category as SettingCategory, filter)
        .then(entries => {
          const internalEntries: IInternalSettingEntry[] = entries.map(
            entry => ({
              key: entry.getKey(),
              displayName: entry.getDisplayName(),
              currentValue: entry.getCurrentValue(),
              defaultValue: entry.getDefaultValue(),
              valueType: entry.getValueType(),
              category: entry.getCategory(),
              readOnly: entry.isReadOnly(),
              constraints: serializeConstraints(entry.getConstraints()),
            }),
          );
          FolkloreScriptDeviceSettings.handleListSettingsResponse(
            transactionId,
            internalEntries,
          );
        });
    };

    FolkloreScriptDeviceSettings.setHandlersForComponent(
      internalGetHandler,
      internalUpdateHandler,
      internalListHandler,
      instance,
    );
  }
}

/******************************************************************************
 *                                                                            *
 *                         Helper: serializeConstraints                       *
 *                                                                            *
 *****************************************************************************/

function serializeConstraints(
  constraints: ISettingConstraints | null,
): IInternalSettingConstraints | null {
  if (!constraints) {
    return null;
  }
  return {
    minValue: constraints.getMinValue(),
    maxValue: constraints.getMaxValue(),
    stepValue: constraints.getStepValue(),
    allowedValues: constraints.getAllowedValues(),
  };
}


/******************************************************************************
 *                                                                            *
 *                    Concrete wrapper classes                                *
 *                                                                            *
 *****************************************************************************/

class SettingQuery implements ISettingQuery {
  private _key: string;
  private _category: SettingCategory;
  private _metadataTags: ISettingMetadata[];

  constructor(
    key: string,
    category: SettingCategory,
    internalTags: IInternalSettingMetadata[],
  ) {
    this._key = key;
    this._category = category;
    this._metadataTags = [];
    if (internalTags) {
      internalTags.forEach((tag: IInternalSettingMetadata) => {
        this._metadataTags.push(new SettingMetadata(tag.name, tag.value));
      });
    }
  }

  getKey(): string {
    return this._key;
  }

  getCategory(): SettingCategory {
    return this._category;
  }

  getMetadataTags(): ISettingMetadata[] {
    return this._metadataTags;
  }
}

class SettingMetadata implements ISettingMetadata {
  private _name: string;
  private _value: string;

  constructor(name: string, value: string) {
    this._name = name;
    this._value = value;
  }

  getName(): string {
    return this._name;
  }

  getValue(): string {
    return this._value;
  }
}

class SettingUpdateRequest implements ISettingUpdateRequest {
  private _key: string;
  private _newValue: string;
  private _category: SettingCategory;
  private _updateOptions: IUpdateOptions | null;

  constructor(
    key: string,
    newValue: string,
    category: SettingCategory,
    internalOptions: IInternalUpdateOptions | null,
  ) {
    this._key = key;
    this._newValue = newValue;
    this._category = category;
    if (internalOptions) {
      this._updateOptions = new UpdateOptions(
        internalOptions.persistAcrossReboot,
        internalOptions.notifyListeners,
        internalOptions.changeReason,
      );
    } else {
      this._updateOptions = null;
    }
  }

  getKey(): string {
    return this._key;
  }

  getNewValue(): string {
    return this._newValue;
  }

  getCategory(): SettingCategory {
    return this._category;
  }

  getUpdateOptions(): IUpdateOptions | null {
    return this._updateOptions;
  }
}

class UpdateOptions implements IUpdateOptions {
  private _persistAcrossReboot: boolean;
  private _notifyListeners: boolean;
  private _changeReason: string | null;

  constructor(
    persistAcrossReboot: boolean,
    notifyListeners: boolean,
    changeReason: string | null,
  ) {
    this._persistAcrossReboot = persistAcrossReboot;
    this._notifyListeners = notifyListeners;
    this._changeReason = changeReason;
  }

  getPersistAcrossReboot(): boolean {
    return this._persistAcrossReboot;
  }

  getNotifyListeners(): boolean {
    return this._notifyListeners;
  }

  getChangeReason(): string | null {
    return this._changeReason;
  }
}

class SettingFilter implements ISettingFilter {
  private _keyPrefix: string | null;
  private _valueTypes: SettingValueType[];
  private _includeReadOnly: boolean;

  constructor(
    keyPrefix: string | null,
    valueTypes: SettingValueType[],
    includeReadOnly: boolean,
  ) {
    this._keyPrefix = keyPrefix;
    this._valueTypes = valueTypes;
    this._includeReadOnly = includeReadOnly;
  }

  getKeyPrefix(): string | null {
    return this._keyPrefix;
  }

  getValueTypes(): SettingValueType[] {
    return this._valueTypes;
  }

  getIncludeReadOnly(): boolean {
    return this._includeReadOnly;
  }
}

/******************************************************************************
 *                                                                            *
 *                    Response / Result classes                               *
 *                                                                            *
 *****************************************************************************/

class SettingResponse implements ISettingResponse {
  private _key: string;
  private _currentValue: string;
  private _valueType: SettingValueType;
  private _readOnly: boolean;

  constructor(
    key: string,
    currentValue: string,
    valueType: SettingValueType,
    readOnly: boolean,
  ) {
    this._key = key;
    this._currentValue = currentValue;
    this._valueType = valueType;
    this._readOnly = readOnly;
  }

  getKey(): string {
    return this._key;
  }

  getCurrentValue(): string {
    return this._currentValue;
  }

  getValueType(): SettingValueType {
    return this._valueType;
  }

  isReadOnly(): boolean {
    return this._readOnly;
  }
}

class UpdateResult implements IUpdateResult {
  private _status: UpdateResultStatus;
  private _message: string;

  constructor(status: UpdateResultStatus, message: string | null) {
    this._status = status;
    this._message = message ? message : '';
  }

  getStatus(): UpdateResultStatus {
    return this._status;
  }

  getMessage(): string {
    return this._message;
  }
}

const RESULT_MESSAGE_LIMIT: number = 8192;

class UpdateResultBuilder implements IUpdateResultBuilder {
  private status: UpdateResultStatus | null = null;
  private message: string | null = null;

  updateStatus(status: UpdateResultStatus): IUpdateResultBuilder {
    this.status = status;
    return this;
  }

  detailMessage(message: string): IUpdateResultBuilder {
    this.message = message;
    return this;
  }

  build(): IUpdateResult {
    if (this.status == null) {
      throw new SettingsValidationError('Status is required');
    }

    if (this.message != null && this.message.length > RESULT_MESSAGE_LIMIT) {
      throw new SettingsValidationError(
        'Detail message exceeds maximum length of ' + RESULT_MESSAGE_LIMIT,
      );
    }

    return new UpdateResult(this.status, this.message);
  }
}
