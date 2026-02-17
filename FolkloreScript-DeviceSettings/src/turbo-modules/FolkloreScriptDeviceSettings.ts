/*
 * FolkloreScriptDeviceSettings.ts
 *
 * TurboModule specification that defines the native interface between
 * the TypeScript layer and the C++ implementation. This module is
 * registered with the TurboModuleRegistry and provides the bridge
 * methods that the native side exposes.
 */

import type {FolkloreTurboModule} from '@amzn/folklorescript-turbomodule-api';
import {TurboModuleRegistry} from '@amzn/folklorescript-turbomodule-api';
import {IComponentInstance} from '@amzn/react-native-folklore';
import {
  IInternalSettingQuery,
  IInternalSettingUpdateRequest,
  IInternalSettingFilter,
  IInternalSettingResponse,
  IInternalUpdateResult,
  IInternalSettingEntry,
} from './InternalTypes';

/**
 * FolkloreScriptDeviceSettings defines the native turbo-module interface
 * for managing device-level settings on Folklore OS.
 */
export interface FolkloreScriptDeviceSettings extends FolkloreTurboModule {
  /**
   * Initializes the native DeviceSettingsServer component.
   *
   * @returns A promise resolving to an object with `isSuccess` and
   *          optional `errorCode`/`errorMessage` fields.
   */
  setupDeviceSettingsServer: () => Promise<Object>;

  /**
   * Registers a handler function to receive setting read requests.
   *
   * @param handler - Callback invoked with (transactionId, query).
   * @returns A promise resolving on successful registration.
   */
  setGetSettingHandler: (
    handler: (
      transactionId: number,
      query: IInternalSettingQuery,
    ) => void,
  ) => Promise<Object>;

  /**
   * Registers a handler function to receive setting update requests.
   *
   * @param handler - Callback invoked with (transactionId, request).
   * @returns A promise resolving on successful registration.
   */
  setUpdateSettingHandler: (
    handler: (
      transactionId: number,
      request: IInternalSettingUpdateRequest,
    ) => void,
  ) => Promise<Object>;

  /**
   * Registers a handler function to receive list-settings requests.
   *
   * @param handler - Callback invoked with (transactionId, category, filter).
   * @returns A promise resolving on successful registration.
   */
  setListSettingsHandler: (
    handler: (
      transactionId: number,
      category: number,
      filter: IInternalSettingFilter | null,
    ) => void,
  ) => Promise<Object>;

  /**
   * Registers handlers scoped to a specific component instance.
   */
  setHandlersForComponent: (
    getHandler: (
      transactionId: number,
      query: IInternalSettingQuery,
    ) => void,
    updateHandler: (
      transactionId: number,
      request: IInternalSettingUpdateRequest,
    ) => void,
    listHandler: (
      transactionId: number,
      category: number,
      filter: IInternalSettingFilter | null,
    ) => void,
    componentInstance: IComponentInstance,
  ) => Promise<Object>;

  handleGetSettingResponse(
    transactionId: number,
    response: IInternalSettingResponse,
  ): void;

  handleUpdateSettingResponse(
    transactionId: number,
    result: IInternalUpdateResult,
  ): void;

  handleListSettingsResponse(
    transactionId: number,
    entries: IInternalSettingEntry[],
  ): void;

  getMajorVersion: () => number;
  getMinorVersion: () => number;
  getPatchVersion: () => number;
}

export default TurboModuleRegistry.getEnforcing<FolkloreScriptDeviceSettings>(
  'FolkloreDeviceSettingsManager',
) as FolkloreScriptDeviceSettings;
