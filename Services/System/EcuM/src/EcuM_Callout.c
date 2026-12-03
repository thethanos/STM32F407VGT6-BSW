#include "EcuM_Callout.h"

#include "EcuM_PBcfg.h"
#include "Mcu.h"

FUNC_P2CONST(EcuM_ConfigType, AUTOMATIC, ECUM_CODE) EcuM_DeterminePbConfiguration(void) {
    return &EcuM_Config;
}

FUNC(void, ECUM_CODE) EcuM_AL_DriverInitZero(void) {}

FUNC(void, ECUM_CODE) EcuM_AL_DriverInitOne(P2CONST(EcuM_ConfigType, AUTOMATIC, ECUM_APPL_CONST) ConfigPtr) {
    if ((ConfigPtr == NULL_PTR) || (ConfigPtr->McuConfigPtr == NULL_PTR)) {
        // use error hook
        return;
    }

    Mcu_Init(ConfigPtr->McuConfigPtr);

#if (MCU_INIT_CLOCK == STD_ON)
    if (Mcu_InitClock(ConfigPtr->StartupClockSetting) != E_OK) {
        // use error hook
        return;
    }
#endif

#if (MCU_NO_PLL == STD_OFF)
    while (Mcu_GetPllStatus() != MCU_PLL_LOCKED);
    Mcu_DistributePllClock();
#endif
}