set(UROS_UTILS_DIR "${CMAKE_SOURCE_DIR}/modules/micro_ros_stm32cubemx_utils")
set(UROS_BUILD_DIR "${CMAKE_SOURCE_DIR}/modules/micro_ros_stm32cubemx_utils/microros_static_library/libmicroros")

add_library(microros_lib STATIC IMPORTED GLOBAL)
set_target_properties(microros_lib PROPERTIES
    IMPORTED_LOCATION "${UROS_BUILD_DIR}/libmicroros.a"
    INTERFACE_INCLUDE_DIRECTORIES "${UROS_BUILD_DIR}/microros_include"
)

add_library(microros_support STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/openamp_transport.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/microros_time.c"
    "${CMAKE_SOURCE_DIR}/modules/micro_ros_stm32cubemx_utils/extra_sources/microros_allocators.c"
#    "${CMAKE_SOURCE_DIR}/modules/micro_ros_stm32cubemx_utils/extra_sources/microros_time.c"
    "${CMAKE_SOURCE_DIR}/modules/micro_ros_stm32cubemx_utils/extra_sources/custom_memory_manager.c"
#    "${CMAKE_SOURCE_DIR}/bsp_mp1/CM4/OPENAMP/openamp.c"
#    "${CMAKE_SOURCE_DIR}/bsp_mp1/CM4/OPENAMP/openamp.c"
)

#target_include_directories(microros_support PUBLIC
#    "${UROS_BUILD_DIR}/microros_include"
#    "${CMAKE_SOURCE_DIR}/bsp_mp1/CM4/Core/Inc"
#    "${CMAKE_SOURCE_DIR}/bsp_mp1/Middlewares/Third_Party/OpenAMP/virtual_driver"
#)

# Прописываем пути к заголовкам
target_include_directories(microros_support PUBLIC
    "${UROS_BUILD_DIR}/microros_include"
    "${CMAKE_SOURCE_DIR}/bsp_mp1/CM4/Core/Inc"
    "${CMAKE_SOURCE_DIR}/bsp_mp1/CM4/OPENAMP"


    # Путь к твоему кастомному виртуальному UART
    "${CMAKE_SOURCE_DIR}/bsp_mp1/Middlewares/Third_Party/OpenAMP/virtual_driver"
    
"${CMAKE_SOURCE_DIR}/bsp_mp1/Middlewares/Third_Party/OpenAMP/libmetal/lib/include"


    # ДОБАВЬ ЭТУ СТРОКУ: Путь к корневным заголовкам OpenAMP (где лежит openamp.h)
    "${CMAKE_SOURCE_DIR}/bsp_mp1/Middlewares/Third_Party/OpenAMP/open-amp/lib/include"
    "${CMAKE_SOURCE_DIR}/bsp_mp1/CM4/Drivers/STM32MP1xx_HAL_Driver/Inc"
)

target_link_libraries(microros_support PUBLIC
    microros_lib
    freertos_kernel
)
