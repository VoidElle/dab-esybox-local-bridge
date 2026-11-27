# Parameter reference

Every parameter of an Esybox with LV firmware `4.7.20.0:2`, from the pump's own definition document (`paramsDefinitionCompressed`, configuration `Esybox_V2_V1.0.0`, version 35) and a live `getparams` read. Other models or firmware may differ.

- **Scale:** multiply the raw value by it. For example `VP_PressureBar` = `30` with scale 0.1 is 3.0 bar. Writes use raw values too.
- **Writable by:** the lowest role the definition allows to change it. The local BLE session was able to write `user` and `installer` parameters (setpoint tested); `R&D / local installer` ones are untested.
- **`h`** in a read means hidden (not used in the current configuration), **`d`** disabled. Parameters that only read `h` on the tested pump are marked *(h)*.
- **Entity:** the Home Assistant entity this project creates for it, if any.

## Status

| Parameter | Type | Unit | Scale | Range | Writable by | Values | Entity |
|---|---|---|---|---|---|---|---|
| `PumpStatus` | enum |  |  |  | read-only | 12 codes, see `common/dab_esybox.h` | Pump Status |
| `SystemStatus` | enum |  |  |  | read-only | 84 codes, see `common/dab_esybox.h` | System Status |
| `PumpDisable` | enum |  |  |  | user | 0 --, 1 Enable, 2 Disable | Pump Enable |
| `ResetActualFault` | enum |  |  |  | installer | 1 Reset Actual Fault | Reset Current Fault |

## Data

| Parameter | Type | Unit | Scale | Range | Writable by | Values | Entity |
|---|---|---|---|---|---|---|---|
| `PO_OutputPower` | measure | kW | 0.001 |  | read-only |  | Power |
| `VF_FlowGall` *(h)* | measure | gall/min | 0.1 |  | read-only |  |  |
| `VF_FlowLiter` | measure | l/min | 0.1 |  | read-only |  | Flow |
| `VP_PressureBar` | measure | bar | 0.1 |  | read-only |  | Pressure |
| `VP_PressurePsi` *(h)* | measure | psi | 0.1 |  | read-only |  |  |

## Setpoint

| Parameter | Type | Unit | Scale | Range | Writable by | Values | Entity |
|---|---|---|---|---|---|---|---|
| `RP_PressureFallToRestartBar` | measure | bar | 0.1 | 0.1–1 | installer |  | Restart Pressure Drop (RP) |
| `RP_PressureFallToRestartPsi` *(h)* | measure | psi | 0.1 | 1.5–14.5 | installer |  |  |
| `SP_SetpointPressureBar` | measure | bar | 0.1 | 1–6 | installer |  | Setpoint Pressure |
| `SP_SetpointPressurePsi` *(h)* | measure | psi | 0.1 | 14.5–87 | installer |  |  |

## Consumption

| Parameter | Type | Unit | Scale | Range | Writable by | Values | Entity |
|---|---|---|---|---|---|---|---|
| `Actual_Period_Energy_Counter` | measure | kWh | 0.1 |  | read-only |  | Energy This Month |
| `Actual_Period_Flow_Counter` | measure | mc | 0.001 |  | read-only |  | Water This Month |
| `Actual_Period_Flow_Counter_Gall` *(h)* | measure | gall |  |  | read-only |  |  |
| `FCp_Partial_Delivered_Flow_Gall` *(h)* | measure | gall |  |  | read-only |  |  |
| `FCp_Partial_Delivered_Flow_mc` | measure | mc | 0.001 |  | read-only |  | Partial Flow |
| `FCt_Total_Delivered_Flow_Gall` *(h)* | measure | gall |  |  | read-only |  |  |
| `FCt_Total_Delivered_Flow_mc` | measure | mc | 0.001 |  | read-only |  | Total Flow |
| `Last_Period_Energy_Counter` | measure | kWh | 0.1 |  | read-only |  | Energy Last Month |
| `Last_Period_Flow_Counter` | measure | mc | 0.001 |  | read-only |  | Water Last Month |
| `Last_Period_Flow_Counter_Gall` *(h)* | measure | gall |  |  | read-only |  |  |
| `ErasePartialEnergyCounter` | enum |  |  |  | user | 1 Reset partial energy counter | Reset Partial Energy |
| `ErasePartialFlowCounter` | enum |  |  |  | user | 1 Reset partial flow counter | Reset Partial Flow |

## Comfort

| Parameter | Type | Unit | Scale | Range | Writable by | Values | Entity |
|---|---|---|---|---|---|---|---|
| `PowerShowerBoost` | enum | % |  |  | user | 20 + 20, 30 + 30, 40 + 40 | Power Shower Boost |
| `PowerShowerCommand` | enum |  |  |  | user | 0 --, 1 Start, 2 Stop | Power Shower |
| `PowerShowerCountdown` *(h)* | measure | s |  |  | read-only |  | Power Shower Remaining |
| `PowerShowerDuration` | measure | s |  | 300–1800 | user |  | Power Shower Duration |
| `PowerShowerPressureBar` | measure | bar | 0.1 |  | read-only |  | Power Shower Pressure |
| `PowerShowerPressurePsi` *(h)* | measure | psi | 0.1 |  | read-only |  |  |
| `SleepModeCountdown` *(h)* | measure | s |  |  | read-only |  | Sleep Mode Remaining |
| `SleepModeDuration` | measure | s |  | 300–86400 | user |  | Sleep Mode Duration |
| `SleepModeEnable` | enum |  |  |  | user | 0 Disable, 1 Enable | Sleep Mode |
| `SleepModePressureBar` | measure | bar | 0.1 |  | read-only |  | Sleep Mode Pressure |
| `SleepModePressurePsi` *(h)* | measure | psi | 0.1 |  | read-only |  |  |
| `SleepModeReduction` | enum | % |  |  | user | 20 - 20, 30 - 30, 40 - 40 | Sleep Mode Reduction |
| `SleepModeStartTime` | measure | s |  | 0–86340 | user |  | Sleep Mode Start Time |

## Savings

| Parameter | Type | Unit | Scale | Range | Writable by | Values | Entity |
|---|---|---|---|---|---|---|---|
| `Saving` | measure | % |  |  | read-only |  | Saving |

## Advanced

| Parameter | Type | Unit | Scale | Range | Writable by | Values | Entity |
|---|---|---|---|---|---|---|---|
| `BootTime` | measure | s |  |  | read-only |  |  |
| `ESSID` | label |  |  |  | read-only |  | Wi-Fi ESSID |
| `MemFree` | measure | B |  |  | read-only |  | Free Memory |
| `SampleRate` | enum | s |  |  | installer | 5 5, 20 20 | Data Sample Rate |
| `EK_LowPressEnable` *(h)* | enum |  |  |  | installer | 0 Disabled, 1 Automatic, 2 Manual |  |
| `LA_Language` | enum |  |  |  | installer | 17 codes, see `common/dab_esybox.h` | Language (LA) |
| `MS_MeasureSystem` | enum |  |  |  | installer | 0 International, 1 Anglo-American | Measure System (MS) |
| `OD_PlantType` | enum |  |  |  | installer | 1 Rigid, 2 Elastic | Plant Type (OD) |
| `PK_LowPressureThresholdBar` *(h)* | measure | bar | 0.1 | 0.5–4 | installer |  |  |
| `PK_LowPressureThresholdPsi` *(h)* | measure | psi | 0.1 | 7.3–58 | installer |  |  |
| `C1_PumpPhaseCurrent` | measure | A | 0.1 |  | read-only |  | Current |
| `PKm_SuctionPressureBar` *(h)* | measure | bar | 0.1 |  | read-only |  |  |
| `PKm_SuctionPressurePsi` *(h)* | measure | psi | 0.1 |  | read-only |  |  |
| `RS_RotatingSpeed` | measure | rpm |  |  | read-only |  | Speed |
| `SO_PowerOnSeconds` | measure | s |  |  | read-only |  | Power On Time |
| `SO_PumpRunSeconds` | measure | s |  |  | read-only |  | Run Time |
| `StartNumber` | measure |  |  |  | read-only |  | Starts |
| `TE_HeatsinkTemperatureC` | measure | °C | 0.1 |  | read-only |  | Heatsink Temperature |
| `TE_HeatsinkTemperatureF` *(h)* | measure | °F | 0.1 |  | read-only |  |  |
| `IdentifyDevice` | enum |  |  |  | user | 1 Identify | Identify |
| `AE_AntiLock` | enum |  |  |  | user | 0 Disabled, 1 Enabled | Anti Lock (AE) |
| `AF_AntiFreeze` | enum |  |  |  | user | 0 Disabled, 1 Enabled | Anti Freeze (AF) |
| `AY_AntiCycling` | enum |  |  |  | user | 0 Disabled, 1 Enabled, 2 Smart | Anti Cycling (AY) |
| `I1_Input1Function` | enum |  |  |  | R&D / local installer | 14 codes, see `common/dab_esybox.h` | Input 1 Function (I1) |
| `I2_Input2Function` | enum |  |  |  | R&D / local installer | 14 codes, see `common/dab_esybox.h` | Input 2 Function (I2) |
| `I3_Input3Function` | enum |  |  |  | R&D / local installer | 14 codes, see `common/dab_esybox.h` | Input 3 Function (I3) |
| `I4_Input4Function` | enum |  |  |  | R&D / local installer | 14 codes, see `common/dab_esybox.h` | Input 4 Function (I4) |
| `O1_Output1Function` | enum |  |  |  | R&D / local installer | 0 Disabled NO, 1 Disabled NC, 2 Fault NO, 3 Fault NC | Output 1 Function (O1) |
| `O2_Output2Function` | enum |  |  |  | R&D / local installer | 0 Disabled NO, 1 Disabled NC, 2 Run NO, 3 Run NC | Output 2 Function (O2) |
| `ET_ExchangeTime` | measure | s |  | 0–32400 | installer |  | Exchange Time (ET) |
| `GI_IntegralGainElasticPlant` *(h)* | enum |  |  |  | installer | 27 codes |  |
| `GI_IntegralGainRigidPlant` | enum |  |  |  | installer | 27 codes, see `common/dab_esybox.h` | Integral Gain Rigid Plant (GI) |
| `GP_ProportionalGainElasticPlant` *(h)* | enum |  |  |  | installer | 27 codes |  |
| `GP_ProportionalGainRigidPlant` | enum |  |  |  | installer | 27 codes, see `common/dab_esybox.h` | Proportional Gain Rigid Plant (GP) |
| `IC_InverterConfig` | enum |  |  |  | installer | 1 Auto, 2 Reserve (pref.) | Inverter Config (IC) |
| `NC_ActiveContemporaryInverters` | enum |  |  |  | installer | 0 Auto, 1 1, 2 2, 3 3, 4 4 | Active Inverters (NC) |
| `RM_MaximumSpeed` | measure | rpm |  | 2400–3050 | installer |  | Maximum Speed (RM) |
| `T1_LowPressureDelay` *(h)* | measure | s |  | 0–12 | installer |  |  |
| `T2_SwitchOffDelay` | measure | s |  | 2–120 | installer |  | Switch Off Delay (T2) |
| `TB_DryRunDetectTime` | measure | s |  | 15–50 | installer |  | Dry Run Detect Time (TB) |
| `DPlusVersion` | label |  |  |  | read-only |  | D+ Version |
| `LvVersion` | label |  |  |  | read-only |  | LV Version |
| `ProductType` | enum |  |  |  | read-only | 12 codes, see `common/dab_esybox.h` | Product Type |

## Errors

| Parameter | Type | Unit | Scale | Range | Writable by | Values | Entity |
|---|---|---|---|---|---|---|---|
| `Error1` | enum |  |  |  | read-only | 84 codes |  |
| `Error2` | enum |  |  |  | read-only | 84 codes |  |
| `Error3` | enum |  |  |  | read-only | 84 codes |  |
| `Error4` | enum |  |  |  | read-only | 84 codes |  |
| `Error5` | enum |  |  |  | read-only | 84 codes |  |
| `Error6` | enum |  |  |  | read-only | 84 codes |  |
| `Error7` | enum |  |  |  | read-only | 84 codes |  |
| `Error8` | enum |  |  |  | read-only | 84 codes |  |
| `ErrorTime1` | measure |  |  |  | read-only |  |  |
| `ErrorTime2` | measure |  |  |  | read-only |  |  |
| `ErrorTime3` | measure |  |  |  | read-only |  |  |
| `ErrorTime4` | measure |  |  |  | read-only |  |  |
| `ErrorTime5` | measure |  |  |  | read-only |  |  |
| `ErrorTime6` | measure |  |  |  | read-only |  |  |
| `ErrorTime7` | measure |  |  |  | read-only |  |  |
| `ErrorTime8` | measure |  |  |  | read-only |  |  |
| `LatestError` | enum |  |  |  | read-only | 84 codes, see `common/dab_esybox.h` | Latest Error |
| `RF_EraseHistoricalFault` | enum |  |  |  | user | 1 Clear Historical Faults | Clear Error History (RF) |

## Firmware Updates

| Parameter | Type | Unit | Scale | Range | Writable by | Values | Entity |
|---|---|---|---|---|---|---|---|
| `CheckUpdates` | enum |  |  |  | user | 0 Check |  |
| `FirmwareStatus` | enum |  |  |  | read-only | 12 codes, see `common/dab_esybox.h` | Firmware Status |
| `UpdateFirmware` | enum |  |  |  | user | 1 Update |  |
| `UpdateProgress` *(h)* | measure | % |  |  | read-only |  |  |
| `UpdateResult` | enum |  |  |  | read-only | 18 codes, see `common/dab_esybox.h` | Update Result |

## Group Status

| Parameter | Type | Unit | Scale | Range | Writable by | Values | Entity |
|---|---|---|---|---|---|---|---|
| `ActiveInverterNumber` *(h)* | measure |  |  |  | read-only |  |  |
| `FaultPumpsNumber` *(h)* | measure |  |  |  | read-only |  |  |
| `GroupFlowGall` *(h)* | measure | gall/min | 0.1 |  | read-only |  |  |
| `GroupFlowLiter` *(h)* | measure | l/min | 0.1 |  | read-only |  |  |
| `GroupPower` *(h)* | measure | kW | 0.001 |  | read-only |  |  |
| `InverterPresentNumber` *(h)* | measure |  |  |  | read-only |  |  |
| `RunningPumpsNumber` *(h)* | measure |  |  |  | read-only |  |  |

## Other

| Parameter | Type | Unit | Scale | Range | Writable by | Values | Entity |
|---|---|---|---|---|---|---|---|
| `PR_RemotePressureSensor` | enum |  |  |  | R&D / local installer | 0 Disabled, 1 Enabled | Remote Pressure Sensor (PR) |

## Not in the definition

These appear in `getparams` but the definition document doesn't describe them. Units are inferred from the values.

| Parameter | Notes | Entity |
|---|---|---|
| `WSstatus` | cloud websocket, 0 while Wi-Fi is off |  |
| `MacWlan` |  | Wi-Fi MAC |
| `IpExt` | empty while Wi-Fi is off |  |
| `SignLevel` | %, 0 while Wi-Fi is off |  |
| `PW_ModifyPassword` |  |  |
| `RiFiCoEnable` |  | RiFiCo Enable |
| `ProductSerialNumber` |  | Serial Number |
| `HvVersion` |  | HV Version |
| `SV_SupplyVoltage` | V | Voltage |
| `SR_SupplyVoltageRange` *(h)* |  |  |
| `HO_PowerOnHours` *(h)* |  |  |
| `HO_PumpRunHours` *(h)* |  |  |
| `PartialEnergy` | 0.1 kWh | Partial Energy |
| `TotalEnergy` | 0.1 kWh | Total Energy |
| `GroupName` *(h)* |  |  |
| `InverterOnlineNumber` *(h)* |  |  |
| `ContemporaryInverterNumber` *(h)* |  |  |
| `PressureTarget` | 0 while the pump is idle |  |
| `CpuLoad` |  |  |
| `RamUsed` | B | RAM Used |
| `RamUsedMax` | B | RAM Used Max |
| `FactoryDefault` | Command. Presumably restores factory settings: **don't write it.** |  |
| `RiFiCoState` *(h)* |  |  |
| `RiFiCoTemperature` *(h)* |  |  |
| `RiFiCoUmidity` *(h)* |  |  |
| `UpTime` | s | Uptime |
| `PLMCode` *(h)* |  |  |
| `LostConnectionCounter` |  |  |
