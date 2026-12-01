#include "Port_PBcfg.h"

/* ============================================================================
 * Generated Port configuration — STM32F407VGT6
 *
 * Pin ID encoding (see Gpio_Hw.h): PinId = (PortIndex << 4) | PinIndex
 *   Port B = 0x10..0x1F, Port C = 0x20..0x2F
 *
 * Port C: all 16 pins = DIO input,  no pull
 * Port B: all 16 pins = DIO output, push-pull, low speed, initially LOW
 * ========================================================================== */

#define PORT_C_INPUT_PIN(n)                             \
    {                                                   \
        .PinId               = (Port_PinType)(0x20U | (n)), \
        .InitialMode         = PORT_PIN_MODE_DIO,       \
        .Direction           = PORT_PIN_IN,             \
        .DirectionChangeable = FALSE,                   \
        .LevelValue          = PORT_PIN_LEVEL_LOW,      \
        .Pull                = PORT_PIN_PULL_DOWN,      \
        .OutputType          = PORT_PIN_OTYPE_PUSH_PULL,\
        .Speed               = PORT_PIN_SPEED_LOW       \
    }

#define PORT_B_OUTPUT_PIN(n)                            \
    {                                                   \
        .PinId               = (Port_PinType)(0x10U | (n)), \
        .InitialMode         = PORT_PIN_MODE_DIO,       \
        .Direction           = PORT_PIN_OUT,            \
        .DirectionChangeable = FALSE,                   \
        .LevelValue          = PORT_PIN_LEVEL_LOW,      \
        .Pull                = PORT_PIN_PULL_NONE,      \
        .OutputType          = PORT_PIN_OTYPE_PUSH_PULL,\
        .Speed               = PORT_PIN_SPEED_LOW       \
    }

static const Port_PinConfigType Port_PinConfigData[] =
{
    /* Port C — inputs */
    PORT_C_INPUT_PIN(0),  PORT_C_INPUT_PIN(1),  PORT_C_INPUT_PIN(2),  PORT_C_INPUT_PIN(3),
    PORT_C_INPUT_PIN(4),  PORT_C_INPUT_PIN(5),  PORT_C_INPUT_PIN(6),  PORT_C_INPUT_PIN(7),
    PORT_C_INPUT_PIN(8),  PORT_C_INPUT_PIN(9),  PORT_C_INPUT_PIN(10), PORT_C_INPUT_PIN(11),
    PORT_C_INPUT_PIN(12), PORT_C_INPUT_PIN(13), PORT_C_INPUT_PIN(14), PORT_C_INPUT_PIN(15),

    /* Port B — outputs */
    PORT_B_OUTPUT_PIN(0),  PORT_B_OUTPUT_PIN(1),  PORT_B_OUTPUT_PIN(2),  PORT_B_OUTPUT_PIN(3),
    PORT_B_OUTPUT_PIN(4),  PORT_B_OUTPUT_PIN(5),  PORT_B_OUTPUT_PIN(6),  PORT_B_OUTPUT_PIN(7),
    PORT_B_OUTPUT_PIN(8),  PORT_B_OUTPUT_PIN(9),  PORT_B_OUTPUT_PIN(10), PORT_B_OUTPUT_PIN(11),
    PORT_B_OUTPUT_PIN(12), PORT_B_OUTPUT_PIN(13), PORT_B_OUTPUT_PIN(14), PORT_B_OUTPUT_PIN(15)
};

const Port_ConfigType Port_Config =
{
    .NumberOfPortPins = (uint16)(sizeof(Port_PinConfigData) / sizeof(Port_PinConfigData[0])),
    .Pins             = Port_PinConfigData
};