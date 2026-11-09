#!/bin/bash

docker run --rm \
    --gpus all \
    --network host \
    --ipc host \
    --user "$(id -u):$(id -g)" \
    -e NVIDIA_DRIVER_CAPABILITIES=graphics,utility,compute \
    -v /usr/share/glvnd/egl_vendor.d/10_nvidia.json:/usr/share/glvnd/egl_vendor.d/10_nvidia.json:ro \
    mybot-perception:dev