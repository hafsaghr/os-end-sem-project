# Zephyr RTOS on RISC-V using QEMU

A hands-on implementation of multi-threading in Zephyr RTOS running on RISC-V architecture using QEMU emulation. This project demonstrates real-time task scheduling, concurrent execution, and deterministic timing without requiring physical hardware.

## 📋 Project Overview

This project explores Real-Time Operating System (RTOS) concepts by deploying Zephyr RTOS on a virtual RISC-V platform. It implements two concurrent threads with different execution periods to demonstrate:

- Priority-based preemptive scheduling
- Multi-threading and context switching
- Real-time timing behavior
- Thread synchronization using sleep functions

## 🛠️ Tools & Technologies

- **RTOS:** Zephyr RTOS (open-source, scalable)
- **Architecture:** RISC-V 32-bit (qemu_riscv32)
- **Emulator:** QEMU
- **Build Tools:** West, CMake
- **SDK:** Zephyr SDK v0.16.x
- **Host OS:** Ubuntu Linux 20.04+

## 🚀 Features

- **Thread 1:** Executes every 1 second
- **Thread 2:** Executes every 2 seconds
- Both threads run concurrently with execution counters and timestamps
- Demonstrates proper RTOS scheduling and timing accuracy

## 📦 Prerequisites

### System Requirements
- Ubuntu Linux (20.04 or later)
- 4GB+ RAM
- 10GB+ free disk space
- Internet connection for downloading dependencies

### Required Packages
```bash
sudo apt update
sudo apt install --no-install-recommends git cmake ninja-build gperf \
  ccache dfu-util device-tree-compiler wget \
  python3-dev python3-pip python3-setuptools python3-tk python3-wheel \
  xz-utils file make gcc gcc-multilib g++-multilib libsdl2-dev \
  libmagic1 qemu-system-misc qemu-system-riscv32
```

## 🔧 Installation & Setup

### 1. Create Python Virtual Environment
```bash
# Create virtual environment outside project directory
mkdir ~/zephyrenv
python3 -m venv ~/zephyrenv
source ~/zephyrenv/bin/activate
```

### 2. Install West Meta-Tool
```bash
pip install west
```

### 3. Initialize Zephyr Workspace
```bash
# Create workspace directory
mkdir ~/zephyrproject
cd ~/zephyrproject

# Clone Zephyr
git clone https://github.com/zephyrproject-rtos/zephyr

# Initialize west with local manifest
west init -l zephyr

# Update all modules (this takes 10-30 minutes)
west update

# Install Python dependencies
pip install -r ~/zephyrproject/zephyr/scripts/requirements.txt
```

### 4. Install Zephyr SDK
```bash
# Download SDK
cd ~
wget https://github.com/zephyrproject-rtos/sdk-ng/releases/download/v0.16.5/zephyr-sdk-0.16.5_linux-x86_64.tar.xz

# Extract
tar xvf zephyr-sdk-0.16.5_linux-x86_64.tar.xz

# Run setup
cd zephyr-sdk-0.16.5
./setup.sh -t riscv64-zephyr-elf -h -c
```

### 5. Configure Environment Variables
```bash
# Add to ~/.bashrc
echo 'export ZEPHYR_BASE=~/zephyrproject/zephyr' >> ~/.bashrc
echo 'export ZEPHYR_SDK_INSTALL_DIR=~/zephyr-sdk-0.16.5' >> ~/.bashrc

# Reload configuration
source ~/.bashrc

# Activate Zephyr environment
source ~/zephyrproject/zephyr/zephyr-env.sh
```

## 📝 Project Structure
```
zephyr-rtos-project/
├── src/
│   └── main.c              # Multi-threading implementation
├── CMakeLists.txt          # Build configuration
├── prj.conf                # Kernel configuration
├── docs/                   # Documentation and screenshots
└── README.md               # This file
```

## 🏃 Building and Running

### Build the Application
```bash
# Navigate to project directory
cd ~/zephyrproject
mkdir my_rtos_app
cd my_rtos_app

# Copy project files (main.c, CMakeLists.txt, prj.conf)

# Build for RISC-V QEMU
west build -p auto -b qemu_riscv32
```

### Run on QEMU
```bash
west build -t run
```

### Exit QEMU

Press `Ctrl + A`, then release and press `X`

## 📊 Expected Output
```
=================================================
Zephyr RTOS Multi-Threading Demo on RISC-V
=================================================

Thread 1: Started - Priority: 7
Thread 2: Started - Priority: 7
Main: Both threads created successfully
Main: Scheduler will manage thread execution

[Thread 1] Running - Execution count: 1 - Time: 15 ms
[Thread 2] Running - Execution count: 1 - Time: 20 ms
[Thread 1] Running - Execution count: 2 - Time: 1015 ms
[Thread 2] Running - Execution count: 2 - Time: 2020 ms
[Thread 1] Running - Execution count: 3 - Time: 2015 ms
...
```

## 🎯 Key Concepts Demonstrated

### 1. Thread Creation
```c
k_tid_t thread_id = k_thread_create(&thread_data, thread_stack,
                                     K_THREAD_STACK_SIZEOF(thread_stack),
                                     thread_entry_function,
                                     NULL, NULL, NULL,
                                     PRIORITY, 0, K_NO_WAIT);
```

### 2. Thread Sleep (Context Switching)
```c
k_sleep(K_MSEC(1000));  // Sleep for 1 second
```

### 3. Real-Time Scheduling
- Priority-based preemptive scheduler
- Cooperative and preemptive threads
- Deterministic timing guarantees

## 🐛 Troubleshooting

### Issue: "west: command not found"
```bash
pip install --upgrade west
export PATH=$PATH:~/.local/bin
```

### Issue: Build fails with "Zephyr SDK not found"
```bash
export ZEPHYR_SDK_INSTALL_DIR=~/zephyr-sdk-0.16.5
```

### Issue: QEMU doesn't start
```bash
sudo apt install qemu-system-riscv32
qemu-system-riscv32 --version
```

## 📚 Learning Outcomes

- Understanding of RTOS scheduling and threading mechanisms
- Hands-on experience with Zephyr RTOS development
- Familiarity with RISC-V architecture and cross-compilation
- Experience with QEMU-based embedded systems emulation
- Knowledge of build systems (west, CMake) and configuration (Kconfig)

## 📖 References

- [Zephyr Project Documentation](https://docs.zephyrproject.org/)
- [RISC-V Specifications](https://riscv.org/technical/specifications/)
- [QEMU Documentation](https://www.qemu.org/documentation/)
- [Zephyr GitHub Repository](https://github.com/zephyrproject-rtos/zephyr)

## 📄 License

This project is for educational purposes as part of Operating Systems Lab coursework at NUST.

## 🏫 Institution

**National University of Sciences and Technology (NUST)**  
Operating Systems Lab Assessment  
December 2025
