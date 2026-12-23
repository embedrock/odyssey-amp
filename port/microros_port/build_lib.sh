#!/bin/bash
set -e
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

docker run --rm -v "${SCRIPT_DIR}:/project" \
    --env MICROROS_LIBRARY_FOLDER=build \
    microros/micro_ros_static_library_builder:humble
