#include "EcuM_PBcfg.h"

const EcuM_ConfigType EcuM_Config =
{
    .McuConfigPtr           = &Mcu_Config,
    .StartupClockSetting    = 0U,
    .PortConfigPtr          = &Port_Config,
    .GptConfigPtr           = &Gpt_Config,
    .DefaultAppMode         = &AppMode_Default,
    .ConfigConsistencyHash  = ECUM_CONFIG_CONSISTENCY_HASH
};