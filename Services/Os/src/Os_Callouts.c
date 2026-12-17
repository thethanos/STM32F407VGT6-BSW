#include "Std_Types.h"
#include "Os.h"
#include "tpl_machine_interface.h"

void StartupHook(void) {
    tpl_enable_os_interrupts();
}
void ErrorHook(StatusType) {}
void ShutdownHook(StatusType) {}