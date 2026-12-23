#!/bin/bash
set -e

#docker pull --platform linux/amd64 microros/micro_ros_static_library_builder:humble
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

echo "building micro-ROS static library in: ${SCRIPT_DIR}"

docker run --rm --platform linux/amd64 \
    -v "${SCRIPT_DIR}:/project" \
    microros/micro_ros_static_library_builder:humble \
    -p generic

#docker run -it --rm --platform linux/amd64 -v "${SCRIPT_DIR}:/project" --env MICROROS_LIBRARY_FOLDER=modules/micro_ros_stm32cubemx_utils/microros_static_library --entrypoint /bin/bash microros/micro_ros_static_library_builder:humble