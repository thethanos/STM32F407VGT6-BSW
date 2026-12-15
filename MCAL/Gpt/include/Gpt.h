#ifndef GPT_H
#define GPT_H

#include "Std_Types.h"
#include "Gpt_PBcfg.h"

#define GPT_INIT_SID                ((uint8)0x01)

#define GPT_E_ALREADY_INITIALIZED   ((uint8)0x0D)
#define GPT_E_INIT_FAILED           ((uint8)0x0E)

void Gpt_Init(const Gpt_ConfigType* ConfigPtr);

#endif // GPT_H