#ifndef SCHM_MCU_H
#define SCHM_MCU_H

#include "Os.h"

#define SchM_Enter_Mcu_MCU_EXCLUSIVE_AREA_0()   SuspendAllInterrupts()
#define SchM_Exit_Mcu_MCU_EXCLUSIVE_AREA_0()    ResumeAllInterrupts()

#endif // SCHM_MCU_H