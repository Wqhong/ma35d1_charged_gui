# 充电控制测试模块

## 目录结构

```
simu_test/
├── README.md              # 本说明文件
├── charger_control_test_guide.md  # 详细指导书
├── charger_control_base.h         # 充电控制基类头文件
├── charger_control_base.cpp       # 充电控制基类实现
├── custom_charger_control.cpp     # 自定义业务逻辑实现
└── CMakeLists.txt                  # 构建配置文件
```

## 功能说明

此目录包含充电控制测试模块的代码，主要用于模拟充电桩的状态变化过程，并通过UNIX域套接字与界面进程进行通信。

### 主要文件功能

- **charger_control_test_guide.md**：详细的指导书，提供了功能划分和开发指南
- **charger_control_base.h/cpp**：充电控制基类，封装了通用的通信和模拟逻辑
- **custom_charger_control.cpp**：自定义业务逻辑实现，继承基类并保持与原测试程序一致的行为
- **CMakeLists.txt**：构建配置文件，用于编译测试程序

## 使用方法

测试进程有专门的构建工程，应在其中修改和构建。

### 运行程序

运行构建后的测试程序时，请确保GUI进程已启动。

### 3. 开发新的业务逻辑

要开发新的业务逻辑模块，只需：

1. 继承 `ChargerControlBase` 类
2. 实现 `processStateChange` 方法
3. 可选：重写 `simulateCharging` 方法以自定义充电模拟逻辑

详细的开发指南请参考 `charger_control_test_guide.md` 文件。

## 注意事项

1. 根据测试框架要求，运行GUI进程前，请确保测试进程已启动
2. 使用Ctrl+C可以优雅退出程序
3. 通信使用UNIX域套接字，默认路径为 `/tmp/charger_comm_socket`
4. 测试进程收到SIGHUP信号会重新初始化并重新连接界面进程