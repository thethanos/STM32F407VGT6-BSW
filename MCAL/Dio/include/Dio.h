#ifndef DIO_H
#define DIO_H

#include "Dio_Types.h"
#include "Dio_Cfg.h"

#define DIO_READCHANNEL_SID             ((uint8)0x00)
#define DIO_WRITECHANNEL_SID            ((uint8)0x01)
#define DIO_READPORT_SID                ((uint8)0x02)
#define DIO_WRITEPORT_SID               ((uint8)0x03)
#define DIO_FLIPCHANNEL_SID             ((uint8)0x11)

#define DIO_E_PARAM_INVALID_CHANNEL_ID  ((uint8)0x0A)
#define DIO_E_PARAM_INVALID_PORT_ID     ((uint8)0x14)

Dio_LevelType       Dio_ReadChannel(Dio_ChannelType ChannelID);
void                Dio_WriteChannel(Dio_ChannelType ChannelID, Dio_LevelType Level);
Dio_PortLevelType   Dio_ReadPort(Dio_PortType PortID);
void                Dio_WritePort(Dio_PortType PortID, Dio_PortLevelType Level);
Dio_LevelType       Dio_FlipChannel(Dio_ChannelType ChannelID);

#endif // DIO_H