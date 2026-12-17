cmake_minimum_required(VERSION 3.22)

file(GLOB SERVICES_GENERATED_SOURCES CMAKE_CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Generated/src/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Generated/src/*.S"
)

file(GLOB KERNEL_SRC CMAKE_CONFIGURE_DEPENDS
    #${CMAKE_CURRENT_SOURCE_DIR}/autosar/*.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Os/trampolineos/kernel/*.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Os/trampolineos/bsp/*.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Os/trampolineos/bsp/*.S
)

list(FILTER KERNEL_SRC EXCLUDE REGEX ".*/tpl_os_(multicore|event)_kernel\\.c$")

add_library(services STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Det/src/Det.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Dem/src/Dem.c
    ${CMAKE_CURRENT_SOURCE_DIR}/System/EcuM/src/EcuM.c
    ${CMAKE_CURRENT_SOURCE_DIR}/System/EcuM/src/EcuM_Cbk.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Os/src/Os_Callouts.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Os/src/Os_Isr.c
    ${KERNEL_SRC}
    ${SERVICES_GENERATED_SOURCES}
)

target_include_directories(services PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Det/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Dem/include
    ${CMAKE_CURRENT_SOURCE_DIR}/System/EcuM/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Os/trampolineos/autosar
    ${CMAKE_CURRENT_SOURCE_DIR}/Os/trampolineos/kernel
    ${CMAKE_CURRENT_SOURCE_DIR}/Os/trampolineos/bsp
    ${CMAKE_CURRENT_SOURCE_DIR}/Generated/include
)

target_link_libraries(services PRIVATE common mcal stm32cubemx)