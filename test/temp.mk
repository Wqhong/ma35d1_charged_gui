# 临时Makefile用于构建测试进程
# 这个Makefile会在构建完成后自动保留

# 编译器设置
CXX_LOCAL = g++

# 尝试使用环境变量中的交叉编译器前缀，如果没有则使用默认值
CXX_ARM_PREFIX ?= $(CROSS_COMPILE)
ifeq ($(CXX_ARM_PREFIX),)
    CXX_ARM_PREFIX = aarch64-linux-gnu-
endif
CXX_ARM = $(CXX_ARM_PREFIX)g++

# 源文件 - 只构建chargercontroltest.cpp，不使用testbusinessmodule（依赖Qt且无人使用）
SRCS = chargercontroltest.cpp
OBJS = $(SRCS:.cpp=.o)

# 编译选项
CXXFLAGS = -std=c++11 -pthread -Wall -Wextra

# 根据BUILD_TYPE选择目标
ifeq ($(BUILD_TYPE), local)
    TARGET = LinuxControlTest
    CXX = $(CXX_LOCAL)
else ifeq ($(BUILD_TYPE), arm)
    TARGET = ArmControlTest
    # 检查交叉编译器是否存在
    ifeq ($(shell command -v $(CXX_ARM) 2> /dev/null),)
        # 如果交叉编译器不存在，显示警告并退出
        $(warning "ARM交叉编译器 $(CXX_ARM) 未找到，跳过ARM测试进程构建")
        TARGET = skip_build
        CXX = echo
    else
        CXX = $(CXX_ARM)
        # 根据编译器前缀选择合适的ARM架构编译选项
        ifneq (,$(findstring aarch64,$(CXX_ARM_PREFIX)))
            # 64位ARM架构
            CXXFLAGS += -march=armv8-a
        else ifneq (,$(findstring arm-linux-gnueabihf,$(CXX_ARM_PREFIX)))
            # 32位ARM架构，带硬件浮点
            CXXFLAGS += -march=armv7-a -mtune=cortex-a9 -mfpu=neon -mfloat-abi=hard
        else
            # 默认ARM架构选项
            CXXFLAGS += -march=armv7-a
        endif
    endif
else
    TARGET = LinuxControlTest
    CXX = $(CXX_LOCAL)
endif

all: $(TARGET)

$(TARGET): $(OBJS)
ifeq ($(TARGET), skip_build)
	@echo "ARM交叉编译器未找到，跳过构建ARM测试进程"
else
	$(CXX) $(CXXFLAGS) -o $@ $^
endif

%.o: %.cpp
ifeq ($(TARGET), skip_build)
	@echo "ARM交叉编译器未找到，跳过编译目标文件"
else
	$(CXX) $(CXXFLAGS) -c $< -o $@
endif

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean