#include "EcuM.h"
#include "EcuM_PBcfg.h"

#include "EcuM_Cbk.h"
#include "Os.h"

static const EcuM_ConfigType* EcuM_ActiveConfigPtr = NULL_PTR;

void EcuM_Init(void) {
    EcuM_AL_DriverInitZero();

    EcuM_ActiveConfigPtr = EcuM_DeterminePbConfiguration();
    if (EcuM_ActiveConfigPtr == NULL_PTR || EcuM_ActiveConfigPtr->ConfigConsistencyHash != ECUM_CONFIG_CONSISTENCY_HASH) {
        EcuM_ErrorHook(ECUM_E_CONFIGURATION_DATA_INCONSISTENT);
        return;
    }

    EcuM_AL_DriverInitOne(EcuM_ActiveConfigPtr);
    EcuM_StartupTwo();
    StartOS(*EcuM_ActiveConfigPtr->DefaultAppMode);
}

void EcuM_StartupTwo(void) {
}