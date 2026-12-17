#include "Gpt_Types.h"
#include "Os.h"
#include "Gpt_Irq.h"

ISR(Gpt_Tim2_Isr) {
    Gpt_ProcessIsr(GPT_HW_TIM2);
}

ISR(Gpt_Tim3_Isr) {
    Gpt_ProcessIsr(GPT_HW_TIM3);
}