#include "EcuM_PBcfg.h"
#include "Mcu_Cfg.h"
#include "Mcu_PBcfg.h"
#include "Port_PBcfg.h"
#include "Gpt_PBcfg.h"

const EcuM_ConfigType EcuM_Config =
{
    .McuConfigPtr           = &Mcu_Config,
    .StartupClockSetting    = McuConf_McuClockSettingConfig_Clock_168MHz,
    .PortConfigPtr          = &Port_Config,
    .GptConfigPtr           = &Gpt_Config,
    .DefaultAppMode         = &AppMode_Default,
    .ConfigConsistencyHash  = ECUM_CONFIG_CONSISTENCY_HASH
};