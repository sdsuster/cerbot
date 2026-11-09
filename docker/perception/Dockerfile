
FROM ros:jazzy-ros-base

ENV DEBIAN_FRONTEND=noninteractive

# ROS and system dependencies
RUN apt-get update && apt-get install -y \
    python3-pip \
    python3-venv \
    python3-opencv \
    ros-jazzy-cv-bridge \
    ros-jazzy-vision-msgs \
    && rm -rf /var/lib/apt/lists/*

# Isolated Python environment, retaining ROS Python packages
RUN python3 -m venv --system-site-packages /opt/yolo-venv

ENV PATH="/opt/yolo-venv/bin:${PATH}"

RUN pip install --no-cache-dir --upgrade pip

# Keep NumPy compatible with the ROS 2 system packages
RUN pip install --no-cache-dir numpy==1.26.4

# PyTorch CUDA 12.6: compatible Pascal-era build
RUN pip install --no-cache-dir \
    torch==2.14.1 \
    torchvision==0.29.1 \
    --index-url https://download.pytorch.org/whl/cu126

# Install OpenCV and Ultralytics
RUN pip install --no-cache-dir opencv-python-headless==4.11.0.86

RUN pip install --no-cache-dir --no-deps ultralytics

RUN pip install --no-cache-dir \
    matplotlib pyyaml pillow requests scipy tqdm \
    psutil py-cpuinfo pandas seaborn ultralytics-thop polars

ENV ROS_DOMAIN_ID=0

CMD ["bash"]
