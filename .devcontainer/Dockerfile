FROM mcr.microsoft.com/devcontainers/cpp:1-ubuntu-22.04

# Install additional packages for IPC development
RUN apt-get update && export DEBIAN_FRONTEND=noninteractive \
    && apt-get -y install --no-install-recommends \
        build-essential \
        gdb \
        valgrind \
        strace \
        htop \
        tree \
        vim \
        iputils-ping \
    && apt-get autoremove -y && apt-get clean -y

# Create a non-root user
ARG USERNAME=vscode
ARG USER_UID=1000
ARG USER_GID=$USER_UID

# Set working directory
WORKDIR /workspace

# Switch to non-root user
USER $USERNAME