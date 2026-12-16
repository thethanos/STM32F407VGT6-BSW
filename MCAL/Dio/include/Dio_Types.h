#ifndef DIO_TYPES_H
#define DIO_TYPES_H

#include "Std_Types.h"

typedef uint16    Dio_ChannelType;
typedef uint8     Dio_PortType;
typedef uint16    Dio_PortLevelType;
typedef uint8     Dio_LevelType;

typedef struct {
    uint16          Mask;
    uint8           Offset;
    Dio_PortType    Port;
} Dio_ChannelGroupType;

#endif // DIO_TYPES_H