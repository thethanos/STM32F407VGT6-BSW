#include "EcuM.h"
#include "EcuM_PBcfg.h"

#include "EcuM_Cbk.h"
#include "Os.h"
#include "SchM.h"

static const EcuM_ConfigType* EcuM_ActiveConfigPtr = NULL_PTR;

void EcuM_Init(void) {
    EcuM_AL_DriverInitZero();

    EcuM_ActiveConfigPtr = EcuM_DeterminePbConfiguration();
    if (EcuM_ActiveConfigPtr == NULL_PTR || EcuM_ActiveConfigPtr->ConfigConsistencyHash != ECUM_CONFIG_CONSISTENCY_HASH) {
        EcuM_ErrorHook(ECUM_E_CONFIGURATION_DATA_INCONSISTENT);
        return;
    }

    EcuM_AL_DriverInitOne();

    StartOS(*EcuM_ActiveConfigPtr->DefaultAppMode);
}

void EcuM_StartupTwo(void) {       
    SchM_Init();
    //EcuM_AL_DriverInitTwo(EcuM_ActiveConfigPtr);
    //EcuM_AL_DriverInitThree(EcuM_ActiveConfigPtr);
    //(void)SetRelAlarm(Alarm_Bsw_5ms, 5, 5);   /* later: BswM */
    //(void)SetRelAlarm(Alarm_App_10ms, 10, 10);
}