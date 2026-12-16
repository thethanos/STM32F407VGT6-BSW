#include "Gpt_Cfg.h"
#include "Gpt_PBcfg.h"

static const Gpt_ChannelConfigType Gpt_ChannelConfig[GPT_CHANNEL_COUNT] = {
    {   /* GptChannel_Periodic: TIM2, 32-bit */
        .HwTimer      = GPT_HW_TIM2,
        .ChannelMode  = GPT_CH_MODE_CONTINUOUS,
        .Prescaler    = 83U,                /* 84 MHz / 84 = 1 us tick */
        .TickValueMax = 0xFFFFFFFFUL,
        .Notification = NULL_PTR            /* wired in step 4/5 */
    },
    {   /* GptChannel_OneShot: TIM3, 16-bit -> ARR max 0xFFFF */
        .HwTimer      = GPT_HW_TIM3,
        .ChannelMode  = GPT_CH_MODE_ONESHOT,
        .Prescaler    = 83U,
        .TickValueMax = 0x10000UL,
        .Notification = NULL_PTR
    }
};

const Gpt_ConfigType Gpt_Config = {
    .NumChannels = GPT_CHANNEL_COUNT,
    .Channels    = Gpt_ChannelConfig
};