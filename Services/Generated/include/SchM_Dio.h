#ifndef SCHM_DIO_H
#define SCHM_DIO_H

#include "Os.h"

#define SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_0()   SuspendAllInterrupts()
#define SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_0()    ResumeAllInterrupts()

#endif // SCHM_DIO_H