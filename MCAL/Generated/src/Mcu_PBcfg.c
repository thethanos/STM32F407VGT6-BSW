#include "Mcu_Cfg.h"
#include "Mcu_PBcfg.h"
#include "stm32f407xx.h" 

/* ========================================================================
 * 1. Clock Configuration
 * Target: SYSCLK = 168 MHz from 8 MHz HSE
 *  - PLLM = 8   -> fPLL_IN = 1 MHz   (8 MHz / 8)
 *  - PLLN = 336 -> fVCO    = 336 MHz (1 MHz * 336)
 *  - PLLP = 2   -> SYSCLK  = 168 MHz (336 MHz / 2)
 *  - PLLQ = 7   -> fPLL48  = 48 MHz  (336 MHz / 7), for USB/SDIO
 *  - HCLK = 168 MHz, APB1 = 42 MHz, APB2 = 84 MHz, Flash = 5 WS
 * ======================================================================== */
static const Mcu_ClockSettingConfigType Mcu_ClockSettingConfigData[] =
{
    {
        .McuClockSettingId                 = McuConf_McuClockSettingConfig_Clock_168MHz,
        .PllSource                         = MCU_PLL_SOURCE_HSE,
        .PllM                              = 8,
        .PllN                              = 336,
        .PllP                              = 2,
        .PllQ                              = 7,
        .AhbPrescaler                      = 1,          /* HCLK  = 168 MHz (max) */
        .Apb1Prescaler                     = 4,          /* PCLK1 = 42 MHz  (max 42) */
        .Apb2Prescaler                     = 2,          /* PCLK2 = 84 MHz  (max 84) */
        .FlashLatency                      = 5,          /* 5 WS @ 168 MHz, 3.3V */
        .UsePll                            = TRUE,
        .McuClockReferencePointFrequency   = MCU_HSE_FREQUENCY_HZ
    }
};

/* ========================================================================
 * 2. Mode Configuration
 * Low-power modes selectable via Mcu_SetMode()
 * ======================================================================== */
static const Mcu_ModeSettingConfigType Mcu_ModeSettingConfigData[] =
{
    {
        .ModeId         = McuConf_McuModeSettingConfig_Sleep,
        .PowerMode      = MCU_SLEEP,
        .PwrControlMask = 0x00000000,
        .SleepOnExit    = FALSE
    },
    {
        .ModeId         = McuConf_McuModeSettingConfig_Stop,
        .PowerMode      = MCU_STOP,
        .PwrControlMask = PWR_CR_LPDS,   /* low-power regulator in Stop */
        .SleepOnExit    = FALSE
    },
    {
        .ModeId         = McuConf_McuModeSettingConfig_Standby,
        .PowerMode      = MCU_STANDBY,
        .PwrControlMask = 0x00000000,
        .SleepOnExit    = FALSE
    }
};

/* ========================================================================
 * 3. RAM Sector Configuration
 * ======================================================================== */
static const Mcu_RamSectorSettingConfigType Mcu_RamSectorSettingConfigData[] =
{
    {
        /* SRAM1: 112 KB @ 0x20000000 */
        .RamBaseAddress = 0x20000000UL,
        .RamSizeBytes   = 0x0001C000UL,
        .DefaultValue   = 0x00,
        .WriteSize      = 4
    },
    {
        /* SRAM2: 16 KB @ 0x2001C000 */
        .RamBaseAddress = 0x2001C000UL,
        .RamSizeBytes   = 0x00004000UL,
        .DefaultValue   = 0x00,
        .WriteSize      = 4
    },
    {
        /* CCM RAM: 64 KB @ 0x10000000 */
        .RamBaseAddress = 0x10000000UL,
        .RamSizeBytes   = 0x00010000UL,
        .DefaultValue   = 0x00,
        .WriteSize      = 4
    }
};

/* ========================================================================
 * 4. Top-Level Configuration Root
 * ======================================================================== */
const Mcu_ConfigType Mcu_Config =
{
    .PwrControlInit                    = PWR_CR_VOS,     /* VOS = Scale 1 (0x4000) */
    .FlashAcrInit                      = 0x00000705,     /* 5 WS + Prefetch + I/D-Cache */
    .ClockFailureNotificationEnabled   = FALSE,

    .NumClockSettings                  = 1,
    .ClockSettings                     = Mcu_ClockSettingConfigData,

    .NumModeSettings                   = 3,
    .ModeSettings                      = Mcu_ModeSettingConfigData,

    .NumRamSectorSettings              = 3,
    .RamSectorSettings                 = Mcu_RamSectorSettingConfigData,

    .EnablePerformResetApi             = TRUE
};