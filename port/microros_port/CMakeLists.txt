set(UROS_UTILS_DIR "${CMAKE_SOURCE_DIR}/modules/micro_ros_stm32cubemx_utils")
set(UROS_BUILD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/build")

add_library(microros_lib STATIC IMPORTED GLOBAL)
set_target_properties(microros_lib PROPERTIES
    IMPORTED_LOCATION "${UROS_BUILD_DIR}/libmicroros.a"
    INTERFACE_INCLUDE_DIRECTORIES "${UROS_BUILD_DIR}/include"
)

add_library(microros_support STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/openamp_transport.c"
    "${UROS_UTILS_DIR}/extra_sources/microros_allocators.c"
    "${UROS_UTILS_DIR}/extra_sources/microros_time.c"
    "${UROS_UTILS_DIR}/extra_sources/custom_memory_manager.c"
)

target_include_directories(microros_support PUBLIC
    "${UROS_BUILD_DIR}/include"
    "${CMAKE_SOURCE_DIR}/bsp_mp1/CM4/Core/Inc"
    "${CMAKE_SOURCE_DIR}/bsp_mp1/Middlewares/Third_Party/OpenAMP/virtual_driver"
)

target_link_libraries(microros_support PUBLIC
    microros_lib
    freertos_kernel
)
