#ifndef ECUM_CBK_H
#define ECUM_CBK_H

#include "Std_Types.h"
#include "EcuM_PBcfg.h"

#define ECUM_E_MCU_INIT_FAILED                  ((uint16)0x15)
#define ECUM_E_RAM_CHECK_FAILED                 ((uint16)0x16)
#define ECUM_E_CONFIGURATION_DATA_INCONSISTENT  ((uint16)0x17)

const EcuM_ConfigType* EcuM_DeterminePbConfiguration(void);
void EcuM_AL_DriverInitZero(void);
void EcuM_AL_DriverInitOne(const EcuM_ConfigType* ConfigPtr);

void EcuM_ErrorHook(uint16 reason);

#endif // ECUM_CBK_H