#ifndef SCHM_GPT_H
#define SCHM_GPT_H

#include "Os.h"

#define SchM_Enter_Gpt_GPT_EXCLUSIVE_AREA_0()   SuspendAllInterrupts()
#define SchM_Exit_Gpt_GPT_EXCLUSIVE_AREA_0()    ResumeAllInterrupts()

#endif // SCHM_GPT_H