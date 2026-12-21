set(TARGET_NAME odyssey_m4)

set(BSP_DIR "${CMAKE_SOURCE_DIR}/bsp_mp1")
set(CM4_DIR "${BSP_DIR}/CM4")
set(OPENAMP_DIR "${BSP_DIR}/Middlewares/Third_Party/OpenAMP")

# Собираем исходники из сгенерированного CubeMX проекта
file(GLOB_RECURSE CORE_SOURCES
    "${CM4_DIR}/Core/Src/*.c"
    "${BSP_DIR}/Common/System/*.c"
)

file(GLOB HAL_SOURCES
    "${BSP_DIR}/Drivers/STM32MP1xx_HAL_Driver/Src/*.c"
)
# Исключаем шаблоны HAL, если они попали в папку Src
list(FILTER HAL_SOURCES EXCLUDE REGEX ".*_template\\.c$")

file(GLOB_RECURSE OPENAMP_SOURCES
    "${OPENAMP_DIR}/open-amp/lib/*.c"
    "${OPENAMP_DIR}/libmetal/lib/*.c"
    "${OPENAMP_DIR}/virtual_driver/*.c"
)
# Оставляем только нужный порт libmetal (generic) и отбрасываем лишние платформы (linux, freertos, zephyr)
list(FILTER OPENAMP_SOURCES EXCLUDE REGEX ".*/system/(linux|freertos|zephyr|nuttx)/.*")

# Стартап-файл и линкер-скрипт (уточните имена файлов в bsp_mp1/CM4/)
file(GLOB STARTUP_ASM "${CM4_DIR}/*.s" "${CM4_DIR}/Core/Startup/*.s")
file(GLOB LINKER_SCRIPT "${CM4_DIR}/*.ld")

# Ваши прикладные исходники внутри firmware_m4/
file(GLOB_RECURSE APP_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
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
    "${BSP_DIR}/Drivers/STM32MP1xx_HAL_Driver/Inc"
    "${BSP_DIR}/Drivers/STM32MP1xx_HAL_Driver/Inc/Legacy"
    "${BSP_DIR}/Drivers/CMSIS/Device/ST/STM32MP1xx/Include"
    "${BSP_DIR}/Drivers/CMSIS/Include"
    "${OPENAMP_DIR}/open-amp/lib/include"
    "${OPENAMP_DIR}/libmetal/lib/include"
    "${OPENAMP_DIR}/virtual_driver"
)

target_link_options(${TARGET_NAME}.elf PRIVATE
    -T${LINKER_SCRIPT}
    -Wl,-Map=${CMAKE_BINARY_DIR}/${TARGET_NAME}.map
)

# Вывод размера прошивки после сборки
add_custom_command(TARGET ${TARGET_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${TARGET_NAME}.elf>
)
