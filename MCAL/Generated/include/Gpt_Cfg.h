#ifndef GPT_CFG_H
#define GPT_CFG_H

#include "Std_Types.h"

#define GPT_CFG_AR_RELEASE_MAJOR_VERSION        4U
#define GPT_CFG_AR_RELEASE_MINOR_VERSION        10U
#define GPT_CFG_AR_RELEASE_REVISION_VERSION     0U
#define GPT_CFG_SW_MAJOR_VERSION                1U
#define GPT_CFG_SW_MINOR_VERSION                0U
#define GPT_CFG_SW_PATCH_VERSION                0U

#define GPT_MODULE_ID                           ((uint16)100)
#define GPT_INSTANCE_ID                         ((uint8)0)

#define GPT_DEV_ERROR_DETECT                    STD_ON

#define GPT_TIMER_CLOCK_HZ                      84000000UL
#define GPT_CHANNEL_COUNT                       2U

#define GptConf_GptChannelConfiguration_GptChannel_Periodic     0U
#define GptConf_GptChannelConfiguration_GptChannel_OneShot      1U

#endif // GPT_CFG_H