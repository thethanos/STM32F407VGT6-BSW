#ifndef STD_TYPES_H
#define STD_TYPES_H

#include "Platform_Types.h"

#define STD_TYPES_AR_RELEASE_MAJOR_VERSION      (24U)
#define STD_TYPES_AR_RELEASE_MINOR_VERSION      (11U)
#define STD_TYPES_AR_RELEASE_REVISION_VERSION   (1U)

typedef uint8_t  Std_ReturnType;

#ifndef STATUSTYPES_DEFINED
#define STATUSTYPES_DEFINED

#define STD_ON                                  (0x01U)
#define STD_OFF                                 (0x00U)

#define NULL_PTR                                (void*)0

#ifndef E_OK_DEFINED
#define E_OK_DEFINED
#define E_OK                                    ((Std_ReturnType)0x00U)
#endif

#ifndef E_NOT_OK_DEFINED
#define E_NOT_OK_DEFINED
#define E_NOT_OK                                ((Std_ReturnType)0x01U)
#endif

#endif

#define STD_HIGH                                (0x01U)
#define STD_LOW                                 (0x00U)

#define STD_ACTIVE                              (0x01U)
#define STD_IDLE                                (0x00U)

typedef struct {
    uint16 vendorID;
    uint16 moduleID;
    uint8  sw_major_version;
    uint8  sw_minor_version;
    uint8  sw_patch_version;
} Std_VersionInfoType;

#endif // STD_TYPES_H