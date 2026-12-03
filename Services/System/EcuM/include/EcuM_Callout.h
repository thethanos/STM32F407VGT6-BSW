#ifndef ECUM_CBK_H
#define ECUM_CBK_H

#include "Compiler.h"
#include "Compiler_Cfg.h"
#include "EcuM_PBcfg.h"

FUNC_P2CONST(EcuM_ConfigType, AUTOMATIC, ECUM_CODE) EcuM_DeterminePbConfiguration(void);
FUNC(void, ECUM_CODE) EcuM_AL_DriverInitZero(void);
FUNC(void, ECUM_CODE) EcuM_AL_DriverInitOne(P2CONST(EcuM_ConfigType, AUTOMATIC, ECUM_APPL_CODE) ConfigPtr);

#endif // ECUM_CBK_H