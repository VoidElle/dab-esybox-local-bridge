// Enum labels from the pump's own paramsDefinitionCompressed (esybox_40_80_maxiCPU, v35).
// Other models or firmware may use different codes; unknown codes show as the number.
#pragma once
#include <cstring>
#include <string>

namespace esybox {
struct Label { int v; const char *s; };

static const Label T0[] = {{0, "StandBy"}, {1, "Go"}, {2, "Fault"}, {3, "Manual Disable"}, {4, "Test Mode: Go"}, {5, "Test Mode: StandBy"}, {6, "Warning"}, {7, "Not Configurated"}, {8, "Function F1"}, {9, "Function F3"}, {10, "Function F4"}, {11, "No State"}};
static const Label T1[] = {{0, "SystemOk"}, {1, "InternalErrorE0.0"}, {2, "InternalErrorE0.1"}, {3, "InternalErrorE0.2"}, {4, "InternalErrorE0.3"}, {5, "InternalErrorE0.4"}, {6, "InternalErrorE0.5"}, {7, "InternalErrorE0.6"}, {8, "InternalErrorE0.7"}, {9, "InternalErrorE1.0"}, {10, "InternalErrorE1.1"}, {11, "InternalErrorE1.2"}, {12, "InternalErrorE2"}, {13, "InternalErrorE3"}, {14, "InternalErrorE4"}, {15, "InternalErrorE5"}, {16, "InternalErrorE6"}, {17, "InternalErrorE7"}, {18, "InternalErrorE8"}, {19, "InternalErrorE9"}, {20, "InternalErrorE10"}, {21, "InternalErrorE11"}, {22, "InternalErrorE12"}, {23, "InternalErrorE14"}, {24, "InternalErrorE15"}, {25, "InternalErrorE16"}, {26, "InternalErrorE13"}, {27, "ShortCircuitSC"}, {28, "ShortCircuitESC"}, {29, "MotorTrip"}, {30, "InternalErrorE17"}, {31, "InternalErrorE18"}, {32, "InternalErrorE19"}, {33, "InternalErrorE20"}, {34, "InternalErrorE21"}, {35, "InternalErrorE22"}, {36, "InternalErrorE23"}, {37, "InternalErrorPFC"}, {38, "OvercurrentDCC"}, {39, "VoltageErrorVSH"}, {40, "InternalErrorPD"}, {41, "VoltageErrorV0"}, {42, "VoltageErrorV5"}, {43, "VoltageErrorV3"}, {44, "VoltageErrorV5P"}, {45, "VoltageErrorV5F"}, {46, "OverTemperatureOT"}, {47, "OverTemperatureOBL"}, {48, "OverTemperatureOBH"}, {49, "LowVoltageVSL"}, {50, "LowVoltageLP"}, {51, "HighVoltageHP"}, {52, "NoError"}, {53, "PumpPositionPP"}, {54, "HotPumpPH"}, {55, "FluidHotHL"}, {56, "NoError"}, {57, "NoError"}, {58, "DryRunBL"}, {59, "PressureSensorBP1"}, {60, "PressureSensorBP2"}, {61, "PressureSensorBP3"}, {62, "NotConnectedPump"}, {63, "OverPressureOP"}, {64, "LossLK"}, {65, "AnticyclingEY"}, {66, "MaximumTimeTW"}, {67, "CurrentLimitHVL"}, {68, "NoError"}, {69, "NoError"}, {70, "NoError"}, {71, "NoError"}, {72, "NoError"}, {73, "NoError"}, {74, "Wireless Module Fault"}, {75, "Generic Fault"}, {150, "Warning Anti Cycling"}, {151, "FluidHotHL"}, {152, "[OBL Warn] LV Board Overtemperature"}, {153, "OverTemperatureOBH"}, {154, "[PD Warn] Power Down"}, {155, "[AL Warn] Anti Lock"}, {156, "[AF Warn] Anti Freeze"}, {157, "[BAT Warn] Battery Low"}};
static const Label T2[] = {{0, "NoError"}, {1, "InternalErrorE0.0"}, {2, "InternalErrorE0.1"}, {3, "InternalErrorE0.2"}, {4, "InternalErrorE0.3"}, {5, "InternalErrorE0.4"}, {6, "InternalErrorE0.5"}, {7, "InternalErrorE0.6"}, {8, "InternalErrorE0.7"}, {9, "InternalErrorE1.0"}, {10, "InternalErrorE1.1"}, {11, "InternalErrorE1.2"}, {12, "InternalErrorE2"}, {13, "InternalErrorE3"}, {14, "InternalErrorE4"}, {15, "InternalErrorE5"}, {16, "InternalErrorE6"}, {17, "InternalErrorE7"}, {18, "InternalErrorE8"}, {19, "InternalErrorE9"}, {20, "InternalErrorE10"}, {21, "InternalErrorE11"}, {22, "InternalErrorE12"}, {23, "InternalErrorE14"}, {24, "InternalErrorE15"}, {25, "InternalErrorE16"}, {26, "InternalErrorE13"}, {27, "ShortCircuitSC"}, {28, "ShortCircuitESC"}, {29, "MotorTrip"}, {30, "InternalErrorE17"}, {31, "InternalErrorE18"}, {32, "InternalErrorE19"}, {33, "InternalErrorE20"}, {34, "InternalErrorE21"}, {35, "InternalErrorE22"}, {36, "InternalErrorE23"}, {37, "InternalErrorPFC"}, {38, "OvercurrentDCC"}, {39, "VoltageErrorVSH"}, {40, "InternalErrorPD"}, {41, "VoltageErrorV0"}, {42, "VoltageErrorV5"}, {43, "VoltageErrorV3"}, {44, "VoltageErrorV5P"}, {45, "VoltageErrorV5F"}, {46, "OverTemperatureOT"}, {47, "OverTemperatureOBL"}, {48, "OverTemperatureOBH"}, {49, "LowVoltageVSL"}, {50, "LowVoltageLP"}, {51, "HighVoltageHP"}, {52, "NoError"}, {53, "PumpPositionPP"}, {54, "HotPumpPH"}, {55, "FluidHotHL"}, {56, "NoError"}, {57, "NoError"}, {58, "DryRunBL"}, {59, "PressureSensorBP1"}, {60, "PressureSensorBP2"}, {61, "PressureSensorBP3"}, {62, "NotConnectedPump"}, {63, "OverPressureOP"}, {64, "LossLK"}, {65, "AnticyclingEY"}, {66, "MaximumTimeTW"}, {67, "CurrentLimitHVL"}, {68, "NoError"}, {69, "NoError"}, {70, "NoError"}, {71, "NoError"}, {72, "NoError"}, {73, "NoError"}, {74, "Wireless Module Fault"}, {75, "Generic Fault"}, {150, "Warning Anti Cycling"}, {151, "FluidHotHL"}, {152, "[OBL Warn] LV Board Overtemperature"}, {153, "OverTemperatureOBH"}, {154, "[PD Warn] Power Down"}, {155, "[AL Warn] Anti Lock"}, {156, "[AF Warn] Anti Freeze"}, {157, "[BAT Warn] Battery Low"}};
static const Label T3[] = {{0, "--"}, {1, "Already Updated"}, {2, "Updates Available"}, {3, "Updating phase 1/2.."}, {4, "Completing phase 1/2.."}, {5, "Error in updating phase 1/2"}, {6, "Updating phase 2/2.."}, {7, "Completing phase 2/2.."}, {8, "Error in updating phase 2/2"}, {9, "Checking for phase 2/2.."}, {10, "Recover BL for 2/2"}, {11, "Needed for update for 2/2"}};
static const Label T4[] = {{1, "SUCCESS"}, {2, "FAIL"}, {3, "Poor SNR"}, {50, "ERR_SYNC_INTERNAL"}, {51, "ERR_SYNC_CUSTOM"}, {52, "WRONG_BOOTLOADER_FILESIZE"}, {53, "WRONG_BOOTLOADER_TYPE"}, {54, "ERR_LAUNCH_APPLICATION"}, {55, "ERR_CONNECTION"}, {56, "ERR_WRITE_INTERNAL_FLASH"}, {57, "ERR_ERASE_INTERNAL_FLASH"}, {58, "ERR_WRITE_EXTERNAL_FLASH"}, {59, "ERR_ERASE_EXTERNAL_FLASH"}, {60, "ERR_BOOTLOADER_VERSION"}, {61, "ERR_UNABLE_TO_OPEN_FILE"}, {62, "WRONG_UPDATE_FILESIZE"}, {63, "ERR_MISSING_CONTENT_LENGTH"}, {64, "INVALID_FW_SPIFFS"}};
static const Label T5[] = {{0, "Unconfigured"}, {1, "No Product"}, {102, "e.sybox max 85/120 3PH"}, {103, "e.sybox max 60/120 3PH"}, {104, "e.sybox max USA"}, {105, "e.sybox max 60/120 1PH"}, {107, "ESY I/O"}, {108, "e.symini 230"}, {109, "e.symini DV"}, {110, "e.sybox 1.5 KW"}, {111, "e.symini MI 230"}, {112, "e.symini MI DV"}};
static const Label T6[] = {{0, "Disabled"}, {1, "Enabled"}};
static const Label T7[] = {{0, "Disabled"}, {1, "Enabled"}, {2, "Smart"}};
static const Label T8[] = {{0, "Disabled"}, {1, "Float NO"}, {2, "Float NC"}, {3, "P aux NO"}, {4, "P aux NC"}, {5, "Enable NO"}, {6, "Enable NC"}, {7, "En. NO, reset"}, {8, "En. NC, reset"}, {9, "Reset fault"}, {10, "Low press. NO"}, {11, "Low press. NC"}, {12, "Low pr. NO MR"}, {13, "Low pr. NC MR"}};
static const Label T9[] = {{0, "Disabled NO"}, {1, "Disabled NC"}, {2, "Fault NO"}, {3, "Fault NC"}};
static const Label T10[] = {{0, "Disabled NO"}, {1, "Disabled NC"}, {2, "Run NO"}, {3, "Run NC"}};
static const Label T11[] = {{0, "0.0"}, {1, "0.1"}, {2, "0.2"}, {3, "0.3"}, {4, "0.4"}, {5, "0.5"}, {6, "0.6"}, {7, "0.7"}, {8, "0.8"}, {9, "0.9"}, {10, "1.0"}, {11, "1.2"}, {12, "1.4"}, {13, "1.6"}, {14, "1.8"}, {15, "2.0"}, {16, "2.5"}, {17, "3.0"}, {18, "3.5"}, {19, "4.0"}, {20, "4.5"}, {21, "5.0"}, {22, "6.0"}, {23, "7.0"}, {24, "8.0"}, {25, "9.0"}, {26, "10.0"}};
static const Label T12[] = {{1, "Auto"}, {2, "Reserve (pref.)"}};
static const Label T13[] = {{0, "Auto"}, {1, "1"}, {2, "2"}, {3, "3"}, {4, "4"}};
static const Label T14[] = {{0, "Italian"}, {1, "English"}, {2, "German"}, {3, "Spanish"}, {4, "Dutch"}, {5, "Swedish"}, {6, "Turkish"}, {7, "Romanian"}, {8, "Czech"}, {9, "Polish"}, {10, "Russian"}, {11, "Portuguese"}, {12, "Thai"}, {13, "French"}, {14, "Slovenian"}, {15, "Chinese"}, {16, "Arabic"}};
static const Label T15[] = {{0, "International"}, {1, "Anglo-American"}};
static const Label T16[] = {{1, "Rigid"}, {2, "Elastic"}};
static const Label T17[] = {{0, "--"}, {1, "Enable"}, {2, "Disable"}};
static const Label T18[] = {{20, "+ 20"}, {30, "+ 30"}, {40, "+ 40"}};
static const Label T19[] = {{20, "- 20"}, {30, "- 30"}, {40, "- 40"}};

struct Enum { const char *param; const Label *t; size_t n; };
static const Enum ENUMS[] = {
  {"PumpStatus", T0, sizeof(T0) / sizeof(Label)},
  {"SystemStatus", T1, sizeof(T1) / sizeof(Label)},
  {"LatestError", T2, sizeof(T2) / sizeof(Label)},
  {"FirmwareStatus", T3, sizeof(T3) / sizeof(Label)},
  {"UpdateResult", T4, sizeof(T4) / sizeof(Label)},
  {"ProductType", T5, sizeof(T5) / sizeof(Label)},
  {"AE_AntiLock", T6, sizeof(T6) / sizeof(Label)},
  {"AF_AntiFreeze", T6, sizeof(T6) / sizeof(Label)},
  {"AY_AntiCycling", T7, sizeof(T7) / sizeof(Label)},
  {"I1_Input1Function", T8, sizeof(T8) / sizeof(Label)},
  {"I2_Input2Function", T8, sizeof(T8) / sizeof(Label)},
  {"I3_Input3Function", T8, sizeof(T8) / sizeof(Label)},
  {"I4_Input4Function", T8, sizeof(T8) / sizeof(Label)},
  {"O1_Output1Function", T9, sizeof(T9) / sizeof(Label)},
  {"O2_Output2Function", T10, sizeof(T10) / sizeof(Label)},
  {"GI_IntegralGainRigidPlant", T11, sizeof(T11) / sizeof(Label)},
  {"GP_ProportionalGainRigidPlant", T11, sizeof(T11) / sizeof(Label)},
  {"IC_InverterConfig", T12, sizeof(T12) / sizeof(Label)},
  {"NC_ActiveContemporaryInverters", T13, sizeof(T13) / sizeof(Label)},
  {"LA_Language", T14, sizeof(T14) / sizeof(Label)},
  {"MS_MeasureSystem", T15, sizeof(T15) / sizeof(Label)},
  {"OD_PlantType", T16, sizeof(T16) / sizeof(Label)},
  {"PR_RemotePressureSensor", T6, sizeof(T6) / sizeof(Label)},
  {"PumpDisable", T17, sizeof(T17) / sizeof(Label)},
  {"PowerShowerBoost", T18, sizeof(T18) / sizeof(Label)},
  {"SleepModeReduction", T19, sizeof(T19) / sizeof(Label)},
};

inline const Enum *find(const char *param) {
  for (const auto &e : ENUMS)
    if (!strcmp(e.param, param)) return &e;
  return nullptr;
}

// Label for a raw value; the number itself when the code is unknown.
inline std::string label(const char *param, int v) {
  if (auto *e = find(param))
    for (size_t i = 0; i < e->n; i++)
      if (e->t[i].v == v) return e->t[i].s;
  return std::to_string(v);
}

// Raw value for a label (select options), -1 when unknown.
inline int code(const char *param, const std::string &s) {
  if (auto *e = find(param))
    for (size_t i = 0; i < e->n; i++)
      if (s == e->t[i].s) return e->t[i].v;
  return -1;
}
}  // namespace esybox
