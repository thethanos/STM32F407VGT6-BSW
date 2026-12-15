#include "Gpt.h"
#include "Det.h"
#include "Gpt_PBcfg.h"
#include "stm32f407xx.h"

#define GPT_NO_CHANNEL ((Gpt_ChannelType)0xFFU)

typedef enum {
    GPT_STATE_UNINIT = 0U,
    GPT_STATE_INITIALIZED,
    GPT_STATE_RUNNING,
    GPT_STATE_STOPPED,
    GPT_STATE_EXPIRED
} Gpt_ChannelStateType;

typedef struct {
    Gpt_ChannelStateType    State;
    boolean                 NotificationEnabled;
} Gpt_ChannelRuntimeType;

static const Gpt_ConfigType* Gpt_ConfigPtr = NULL_PTR;

static Gpt_ChannelType Gpt_HwToChannel[GPT_HW_TIMER_COUNT] = {
    GPT_NO_CHANNEL,
    GPT_NO_CHANNEL,
    GPT_NO_CHANNEL,
    GPT_NO_CHANNEL
};

static TIM_TypeDef* const Gpt_HwBase[GPT_HW_TIMER_COUNT] = {
    TIM2, 
    TIM3,
    TIM4, 
    TIM5
};

static const uint32 Gpt_HwClkEn[GPT_HW_TIMER_COUNT] = {
    RCC_APB1ENR_TIM2EN,
    RCC_APB1ENR_TIM3EN,
    RCC_APB1ENR_TIM4EN,
    RCC_APB1ENR_TIM5EN
};

static Gpt_ChannelRuntimeType Gpt_ChannelRt[GPT_CHANNEL_COUNT];

void Gpt_Init(const Gpt_ConfigType* ConfigPtr) {
    if (ConfigPtr == NULL_PTR || (ConfigPtr->NumChannels > GPT_CHANNEL_COUNT)) {
#if (GPT_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(GPT_MODULE_ID, GPT_INSTANCE_ID, GPT_INIT_SID, GPT_E_INIT_FAILED);
#endif
        return;
    }

    for (Gpt_ChannelType channel = 0U; channel < ConfigPtr->NumChannels; channel++) {
        const Gpt_ChannelConfigType* cfg = &ConfigPtr->Channels[channel];
        TIM_TypeDef* tim = Gpt_HwBase[cfg->HwTimer];

        RCC->APB1ENR |= Gpt_HwClkEn[cfg->HwTimer];
        (void)RCC->APB1ENR;

        tim->CR1    = TIM_CR1_URS | ((cfg->ChannelMode == GPT_CH_MODE_ONESHOT) ? TIM_CR1_OPM : 0U);
        tim->PSC    = cfg->Prescaler;
        tim->EGR    = TIM_EGR_UG;
        tim->SR     = 0U;
        tim->DIER   = TIM_DIER_UIE;

        Gpt_HwToChannel[cfg->HwTimer]               = channel;
        Gpt_ChannelRt[channel].State                = GPT_STATE_INITIALIZED;
        Gpt_ChannelRt[channel].NotificationEnabled  = FALSE;
    }

    Gpt_ConfigPtr = ConfigPtr;
}