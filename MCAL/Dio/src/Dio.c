#include "Dio.h"
#include "Det.h"
#include "Gpio_Hw.h"
#include "SchM_Dio.h"

#define DIO_PORT_MASK 0xFFFFU
#define GPIO_BSRR_RESET_SHIFT 16U

Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelID) {
    if (GpioHw_IsPinIdValid(ChannelID) == FALSE) {
#if (DIO_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_READCHANNEL_SID, DIO_E_PARAM_INVALID_CHANNEL_ID);
#endif
        return STD_LOW;
    }

    GPIO_TypeDef* const port = GpioHw_Port(GpioHw_PortIdx(ChannelID));
    uint32 pinMask = GpioHw_PinMask(ChannelID);

    if ((port->IDR & pinMask) != 0U) {
        return STD_HIGH;
    }
    return STD_LOW;
}

void Dio_WriteChannel(Dio_ChannelType ChannelID, Dio_LevelType Level) {
    if (GpioHw_IsPinIdValid(ChannelID) == FALSE) {
#if (DIO_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_WRITECHANNEL_SID, DIO_E_PARAM_INVALID_CHANNEL_ID);
#endif
        return;
    }

    GPIO_TypeDef* const port = GpioHw_Port(GpioHw_PortIdx(ChannelID));
    const uint32 pinMask = GpioHw_PinMask(ChannelID);

    if (Level == STD_HIGH) {
        port->BSRR = pinMask;
        return;
    }

    port->BSRR = (pinMask << GPIO_BSRR_RESET_SHIFT);
}

Dio_PortLevelType Dio_ReadPort(Dio_PortType PortID) {
    if (GpioHw_IsPortValid(PortID) == FALSE) {
#if (DIO_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_READPORT_SID, DIO_E_PARAM_INVALID_PORT_ID);
#endif
        return 0U;
    }
    GPIO_TypeDef* port = GpioHw_Port(PortID);
    return (Dio_PortLevelType)(port->IDR & DIO_PORT_MASK);
}

void Dio_WritePort(Dio_PortType PortID, Dio_PortLevelType Level) {
    if (GpioHw_IsPortValid(PortID) == FALSE) {
#if (DIO_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_WRITEPORT_SID, DIO_E_PARAM_INVALID_PORT_ID);
#endif
        return;
    }


    GPIO_TypeDef* const port = GpioHw_Port(PortID);
    const uint32 outMask = GpioHw_OutputMask(port);
    const uint32 set     = (uint32)Level & outMask;
    const uint32 reset   = (~(uint32)Level & outMask);
    port->BSRR = set | (reset << GPIO_BSRR_RESET_SHIFT);
}

Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelID) {
    if (GpioHw_IsPinIdValid(ChannelID) == FALSE) {
#if (DIO_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_FLIPCHANNEL_SID, DIO_E_PARAM_INVALID_CHANNEL_ID);
#endif
        return STD_LOW;
    }

    GPIO_TypeDef* const port = GpioHw_Port(GpioHw_PortIdx(ChannelID));
    uint32 pinMask = GpioHw_PinMask(ChannelID);

    if ((GpioHw_OutputMask(port) & pinMask) == 0U) {
        return ((port->IDR & pinMask) != 0U) ? STD_HIGH : STD_LOW;
    }

    SchM_Enter_Dio_DIO_EXCLUSIVE_AREA_0();
    const uint32 odr = port->ODR;
    port->BSRR = ((odr & pinMask) << GPIO_BSRR_RESET_SHIFT) | (~odr & pinMask);
    SchM_Exit_Dio_DIO_EXCLUSIVE_AREA_0();
    
    if ((odr & pinMask) != 0U) {
        return STD_LOW;
    }
    return STD_HIGH;
}
