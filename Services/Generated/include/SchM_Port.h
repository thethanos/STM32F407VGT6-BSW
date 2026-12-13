#ifndef SCHM_PORT_H
#define SCHM_PORT_H

#include "Os.h"

#define SchM_Enter_Port_PORT_EXCLUSIVE_AREA_0() SuspendAllInterrupts()
#define SchM_Exit_Port_PORT_EXCLUSIVE_AREA_0()  ResumeAllInterrupts()

#endif // SCHM_PORT_H