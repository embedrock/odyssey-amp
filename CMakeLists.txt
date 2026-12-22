cmake_minimum_required(VERSION 3.22)

project(odyssey-amp C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Обязательные макросы для STM32MP157C (Cortex-M4) и OpenAMP
add_compile_definitions(
    CORE_CM4
    STM32MP157Cxx
    USE_HAL_DRIVER
    LINUX_RPROC_MASTER
    VIRTIO_USE_DCACHE
    NO_ATOMIC_64_SUPPORT
    METAL_INTERNAL
    METAL_MAX_DEVICE_REGIONS=2
    __LOG_TRACE_IO_
)

add_subdirectory(firmware_m4)
add_subdirectory(modules)
add_subdirectory(port)
