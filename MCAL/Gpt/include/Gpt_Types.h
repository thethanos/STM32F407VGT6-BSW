#ifndef GPT_TYPES_H
#define GPT_TYPES_H

#include "Std_Types.h"

typedef uint8   Gpt_ChannelType;
typedef uint32  Gpt_ValueType;

typedef void (*Gpt_NotificationType)(void);

typedef enum {
    GPT_CH_MODE_CONTINUOUS = 0U,
    GPT_CH_MODE_ONESHOT
} Gpt_ChannelModeType;

typedef enum {
    GPT_HW_TIM2 = 0U,
    GPT_HW_TIM3,
    GPT_HW_TIM4,
    GPT_HW_TIM5,
    GPT_HW_TIMER_COUNT
} Gpt_HwTimerType;

typedef struct {
    Gpt_HwTimerType         HwTimer;
    Gpt_ChannelModeType     ChannelMode;
    uint32                  Prescaler;
    Gpt_ValueType           TickValueMax;
    Gpt_NotificationType    Notification;
} Gpt_ChannelConfigType;

typedef struct {
    uint8                           NumChannels;
    const Gpt_ChannelConfigType*    Channels;
} Gpt_ConfigType;


#endif // GPT_TYPES_H