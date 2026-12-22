add_library(freertos_config INTERFACE)
target_include_directories(freertos_config SYSTEM INTERFACE
    ${CMAKE_SOURCE_DIR}/port/freertos_port
)

set( FREERTOS_PORT GCC_ARM_CM4F CACHE STRING "FreeRTOS port" FORCE)
set( FREERTOS_HEAP "4" CACHE STRING "" FORCE)



add_library(freertos_support STATIC 
    freertos.c
    freertos_hook.c
)

target_link_libraries(freertos_support PUBLIC 
    freertos_kernel
    freertos_config
)

target_include_directories(freertos_support PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)