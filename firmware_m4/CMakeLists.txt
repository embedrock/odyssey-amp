set(TARGET_NAME odyssey_m4)

set(BSP_DIR "${CMAKE_SOURCE_DIR}/bsp_mp1")
set(CM4_DIR "${BSP_DIR}/CM4")
set(HAL_DIR "${BSP_DIR}/Drivers/STM32MP1xx_HAL_Driver")
set(OPENAMP_DIR "${BSP_DIR}/Middlewares/Third_Party/OpenAMP")

set(CORE_SOURCES
    "${CM4_DIR}/Core/Src/main.c"
    "${CM4_DIR}/Core/Src/gpio.c"
    "${CM4_DIR}/Core/Src/ipcc.c"
    "${CM4_DIR}/OPENAMP/openamp.c"
    "${CM4_DIR}/OPENAMP/mbox_ipcc.c"
    "${CM4_DIR}/OPENAMP/rsc_table.c"
    "${CM4_DIR}/Core/Src/stm32mp1xx_it.c"
    "${CM4_DIR}/Core/Src/stm32mp1xx_hal_msp.c"
    "${CM4_DIR}/Core/Src/syscalls.c"
    "${CM4_DIR}/Core/Src/sysmem.c"
    "${BSP_DIR}/Common/System/system_stm32mp1xx.c"
)

set(HAL_SOURCES
    "${HAL_DIR}/Src/stm32mp1xx_hal.c"
    "${HAL_DIR}/Src/stm32mp1xx_hal_cortex.c"
    "${HAL_DIR}/Src/stm32mp1xx_hal_dma.c"
    "${HAL_DIR}/Src/stm32mp1xx_hal_dma_ex.c"
    "${HAL_DIR}/Src/stm32mp1xx_hal_exti.c"
    "${HAL_DIR}/Src/stm32mp1xx_hal_gpio.c"
    "${HAL_DIR}/Src/stm32mp1xx_hal_hsem.c"
    "${HAL_DIR}/Src/stm32mp1xx_hal_ipcc.c"
    "${HAL_DIR}/Src/stm32mp1xx_hal_mdma.c"
    "${HAL_DIR}/Src/stm32mp1xx_hal_pwr.c"
    "${HAL_DIR}/Src/stm32mp1xx_hal_pwr_ex.c"
    "${HAL_DIR}/Src/stm32mp1xx_hal_rcc.c"
    "${HAL_DIR}/Src/stm32mp1xx_hal_rcc_ex.c"
#    "${HAL_DIR}/Src/stm32mp1xx_hal_tim.c"
#    "${HAL_DIR}/Src/stm32mp1xx_hal_tim_ex.c"
)

set(OPENAMP_SOURCES
    "${OPENAMP_DIR}/open-amp/lib/remoteproc/remoteproc_virtio.c"
    "${OPENAMP_DIR}/open-amp/lib/rpmsg/rpmsg.c"
    "${OPENAMP_DIR}/open-amp/lib/rpmsg/rpmsg_virtio.c"
    "${OPENAMP_DIR}/open-amp/lib/virtio/virtio.c"
    "${OPENAMP_DIR}/open-amp/lib/virtio/virtqueue.c"
    "${OPENAMP_DIR}/libmetal/lib/device.c"
    "${OPENAMP_DIR}/libmetal/lib/init.c"
    "${OPENAMP_DIR}/libmetal/lib/io.c"
    "${OPENAMP_DIR}/libmetal/lib/log.c"
    "${OPENAMP_DIR}/libmetal/lib/shmem.c"
    "${OPENAMP_DIR}/libmetal/lib/system/generic/time.c"
    "${OPENAMP_DIR}/libmetal/lib/system/generic/generic_io.c"
    "${OPENAMP_DIR}/libmetal/lib/system/generic/generic_device.c"
    "${OPENAMP_DIR}/libmetal/lib/system/generic/generic_init.c"
    #"${OPENAMP_DIR}/libmetal/lib/system/generic/template/sys.c"
    "${CMAKE_SOURCE_DIR}/firmware_m4/core/src/metal_sys_port.c"
    "${OPENAMP_DIR}/virtual_driver/virt_uart.c"
    "${CM4_DIR}/OPENAMP/openamp_log.c"
)

set(STARTUP_ASM "${CM4_DIR}/Core/Startup/startup_stm32mp157cacx.s")
set(LINKER_SCRIPT "${CM4_DIR}/STM32MP157CACX_RAM.ld")

set(APP_SOURCES
    # "${CMAKE_CURRENT_SOURCE_DIR}/src/app.c"
)

add_executable(${TARGET_NAME}.elf
    ${CORE_SOURCES}
    ${HAL_SOURCES}
    ${OPENAMP_SOURCES}
    ${APP_SOURCES}
    ${STARTUP_ASM}
)

target_include_directories(${TARGET_NAME}.elf PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CM4_DIR}/Core/Inc"
    "${HAL_DIR}/Inc"
    "${HAL_DIR}/Inc/Legacy"
    "${BSP_DIR}/Drivers/CMSIS/Device/ST/STM32MP1xx/Include"
    "${BSP_DIR}/Drivers/CMSIS/Include"
    "${OPENAMP_DIR}/open-amp/lib/include"
    "${OPENAMP_DIR}/libmetal/lib/include"
    "${OPENAMP_DIR}/virtual_driver"
    "${CM4_DIR}/OPENAMP"
)

target_link_options(${TARGET_NAME}.elf PRIVATE
    -T${LINKER_SCRIPT}
    -Wl,-Map=${CMAKE_BINARY_DIR}/${TARGET_NAME}.map
)

#------------------------------------------------------------
#------------- freertos platform specific config ------------
#------------------------------------------------------------
add_library(freertos_config INTERFACE)
target_include_directories(freertos_config SYSTEM INTERFACE
    ${CMAKE_SOURCE_DIR}/port/freertos_port
)

set( FREERTOS_PORT GCC_ARM_CM4F CACHE STRING "FreeRTOS port" FORCE)
set( FREERTOS_HEAP "4" CACHE STRING "" FORCE)




add_custom_command(TARGET ${TARGET_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${TARGET_NAME}.elf>
)

# ssh-copy-id debian@192.168.1.50
set(BOARD_HOST "debian@192.168.1.50" CACHE STRING "SSH target for board deploy")
set(RPROC_DIR "/sys/class/remoteproc/remoteproc0")

add_custom_target(deploy
    COMMAND scp $<TARGET_FILE:${TARGET_NAME}.elf> ${BOARD_HOST}:/lib/firmware/
    COMMAND ssh ${BOARD_HOST} "echo stop | sudo tee ${RPROC_DIR}/state || true"
    COMMAND ssh ${BOARD_HOST} "echo ${TARGET_NAME}.elf | sudo tee ${RPROC_DIR}/firmware"
    COMMAND ssh ${BOARD_HOST} "echo start | sudo tee ${RPROC_DIR}/state"
    COMMAND ssh ${BOARD_HOST} "sleep 0.2 && sudo cat /sys/kernel/debug/remoteproc/remoteproc0/trace0"

    DEPENDS ${TARGET_NAME}.elf
    COMMENT "Deploying ${TARGET_NAME}.elf to ${BOARD_HOST} and starting M4..."
)

