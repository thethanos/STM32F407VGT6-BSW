#ifndef GPT_H
#define GPT_H

#include "Std_Types.h"
#include "Gpt_PBcfg.h"

#define GPT_INIT_SID                ((uint8)0x01)
#define GPT_STARTTIMER_SID          ((uint8)0x05)
#define GPT_STOPTIMER_SID           ((uint8)0x06)

#define GPT_E_UNINIT                ((uint8)0x0A)
#define GPT_E_BUSY                  ((uint8)0x0B)
#define GPT_E_ALREADY_INITIALIZED   ((uint8)0x0D)
#define GPT_E_INIT_FAILED           ((uint8)0x0E)
#define GPT_E_PARAM_CHANNEL         ((uint8)0x14)
#define GPT_E_PARAM_VALUE           ((uint8)0x15)

void Gpt_Init(const Gpt_ConfigType* ConfigPtr);
void Gpt_StartTimer(Gpt_ChannelType Channel, Gpt_ValueType Value);
void Gpt_StopTimer(Gpt_ChannelType Channel);

#endif // GPT_H