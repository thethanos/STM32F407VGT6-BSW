#include "Gpt.h"
#include "Det.h"
#include "SchM_Gpt.h"
#include "Gpt_Irq.h"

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
    Gpt_ValueType           TargetTime;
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

void Gpt_StartTimer(Gpt_ChannelType Channel, Gpt_ValueType Value) {
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    if (Gpt_ConfigPtr == NULL_PTR) {
        (void)Det_ReportError(GPT_MODULE_ID, GPT_INSTANCE_ID, GPT_STARTTIMER_SID, GPT_E_UNINIT);
        return;
    }

    if (Channel >= Gpt_ConfigPtr->NumChannels) {
        (void)Det_ReportError(GPT_MODULE_ID, GPT_INSTANCE_ID, GPT_STARTTIMER_SID, GPT_E_PARAM_CHANNEL);
        return;
    }

    if ((Value < 2U) || (Value > Gpt_ConfigPtr->Channels[Channel].TickValueMax)) {
        (void)Det_ReportError(GPT_MODULE_ID, GPT_INSTANCE_ID, GPT_STARTTIMER_SID, GPT_E_PARAM_VALUE);
        return;
    }
#endif

    TIM_TypeDef* const tim = Gpt_HwBase[Gpt_ConfigPtr->Channels[Channel].HwTimer];

    SchM_Enter_Gpt_GPT_EXCLUSIVE_AREA_0();

    if (Gpt_ChannelRt[Channel].State == GPT_STATE_RUNNING) {
        SchM_Exit_Gpt_GPT_EXCLUSIVE_AREA_0();
        (void)Det_ReportRuntimeError(GPT_MODULE_ID, GPT_INSTANCE_ID, GPT_STARTTIMER_SID, GPT_E_BUSY);
        return;
    }

    tim->CR1 &= ~TIM_CR1_CEN;
    tim->CNT = 0U;
    tim->ARR = Value - 1U;
    tim->SR = ~TIM_SR_UIF;

    Gpt_ChannelRt[Channel].TargetTime = Value;
    Gpt_ChannelRt[Channel].State      = GPT_STATE_RUNNING;

    tim->CR1 |= TIM_CR1_CEN;

    SchM_Exit_Gpt_GPT_EXCLUSIVE_AREA_0();
}

void Gpt_StopTimer(Gpt_ChannelType Channel) {
#if (GPT_DEV_ERROR_DETECT == STD_ON)
    if (Gpt_ConfigPtr == NULL_PTR) {
        (void)Det_ReportError(GPT_MODULE_ID, GPT_INSTANCE_ID, GPT_STOPTIMER_SID, GPT_E_UNINIT);
        return;
    }

    if (Channel >= Gpt_ConfigPtr->NumChannels) {
        (void)Det_ReportError(GPT_MODULE_ID, GPT_INSTANCE_ID, GPT_STOPTIMER_SID, GPT_E_PARAM_CHANNEL);
        return;
    }
#endif

    TIM_TypeDef* const tim = Gpt_HwBase[Gpt_ConfigPtr->Channels[Channel].HwTimer];

    SchM_Enter_Gpt_GPT_EXCLUSIVE_AREA_0();

    if (Gpt_ChannelRt[Channel].State == GPT_STATE_RUNNING) {
        tim->CR1 &= ~TIM_CR1_CEN;
        tim->SR = ~TIM_SR_UIF;
        Gpt_ChannelRt[Channel].State = GPT_STATE_STOPPED;
    }

    SchM_Exit_Gpt_GPT_EXCLUSIVE_AREA_0();
}

void Gpt_ProcessIsr(Gpt_HwTimerType HwTimer) {
    TIM_TypeDef* const tim = Gpt_HwBase[HwTimer];

    if ((tim->SR & TIM_SR_UIF) == 0U) {
        return;
    }

    tim->SR = ~TIM_SR_UIF;
    (void)tim->SR;

    const Gpt_ChannelType channel = Gpt_HwToChannel[HwTimer];
    if ((Gpt_ConfigPtr == NULL_PTR) || (channel == GPT_NO_CHANNEL)) {
        return;
    }

    const Gpt_ChannelConfigType* const cfg = &Gpt_ConfigPtr->Channels[channel];
    if (cfg->ChannelMode == GPT_CH_MODE_ONESHOT) {
        Gpt_ChannelRt[channel].State = GPT_STATE_EXPIRED;
    }

    if ((Gpt_ChannelRt[channel].NotificationEnabled == TRUE) && (cfg->Notification != NULL_PTR)) {
        cfg->Notification();
    }
}