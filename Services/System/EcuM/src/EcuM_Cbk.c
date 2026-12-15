#include "EcuM_Cbk.h"

#include "EcuM_PBcfg.h"
#include "Mcu.h"
#include "Port.h"
#include "Gpt.h"

const EcuM_ConfigType* EcuM_DeterminePbConfiguration(void) {
    return &EcuM_Config;
}

void EcuM_AL_DriverInitZero(void) {}

void EcuM_AL_DriverInitOne() {
    Mcu_Init(EcuM_Config.McuConfigPtr);

#if (MCU_INIT_CLOCK == STD_ON)
    if (Mcu_InitClock(EcuM_Config.StartupClockSetting) != E_OK) {
        EcuM_ErrorHook(ECUM_E_MCU_INIT_FAILED);
        return;
    }
#endif

#if (MCU_NO_PLL == STD_OFF)
    while (Mcu_GetPllStatus() != MCU_PLL_LOCKED);
    Mcu_DistributePllClock();
#endif

    Port_Init(EcuM_Config.PortConfigPtr);
    Gpt_Init(EcuM_Config.GptConfigPtr);
}

void EcuM_ErrorHook(uint16 reason) {
    (void)reason;

    while(1);
}