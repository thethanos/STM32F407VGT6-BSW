#ifndef ECUM_PB_CFG_H
#define ECUM_PB_CFG_H

#include "Os.h"
#include "Mcu_Types.h"
#include "Port_Types.h"
#include "Gpt_Types.h"

#define ECUM_CONFIG_CONSISTENCY_HASH (0xC0FFEE42U) // should be generated

typedef struct {
    const Mcu_ConfigType*   McuConfigPtr;
    Mcu_ClockType           StartupClockSetting;
    const Port_ConfigType*  PortConfigPtr;
    const Gpt_ConfigType*   GptConfigPtr;
    const AppModeType*      DefaultAppMode;
    uint32                  ConfigConsistencyHash;
} EcuM_ConfigType;

extern const EcuM_ConfigType EcuM_Config;

#endif // ECUM_PB_CFG_H