# RK3568 无图形库三线程贪吃蛇 | C++ 嵌入式 Linux 学习项目

一个面向 **C++ / 嵌入式 Linux 学习** 的小项目：在 **RK3568** 开发板上，不依赖 Qt、LVGL、SDL 等图形库，直接通过 **Framebuffer** 绘制画面，通过 **Linux input 子系统** 读取触摸屏滑动方向，并使用 **三线程 + std::mutex** 完成游戏主循环、触摸输入和终端控制。

项目目标不是做完整商业游戏，而是通过一个可运行的闭环，把 **C++ 面向对象、Linux 设备文件、mmap 显存映射、input_event 解析、多线程同步和板端调试** 串联起来，作为嵌入式软件岗位的学习型作品。

---

## 这个项目在仓库矩阵中的定位

本仓库与我的其他项目形成互补：

| 仓库 | 核心能力 | 语言/框架 |
|---|---|---|
| [v4l2-enum-formats](https://github.com/zdfda/v4l2-enum-formats) | V4L2 采集、MMAP 零拷贝、YUYV→RGB、直写 `/dev/fb0` | C |
| [lvgl-rk356x-...-desktop](https://github.com/zdfda/lvgl-rk356x-embedded-linux-framebuffer-gui-c-rockchip-desktop-mplayer) | LVGL GUI、文件 IO、Socket、GPIO、进程/线程 | C，LVGL 9 |
| [my-qoi-encoder](https://github.com/zdfda/my-qoi-encoder) | 二进制格式设计、位级编码、无损压缩、BMP 解析 | C99 |
| [stm32-smart-lock](https://github.com/zdfda/stm32-smart-lock) | STM32 HAL、MQTT、多传感器融合、状态机、安全优先级 | C，STM32F103 |
| [rk-yolov5-video-stream](https://github.com/zdfda/rk-yolov5-video-stream) | RKNN NPU 推理、V4L2 流式采集、Framebuffer 画框 | C |
| **本项目（贪吃蛇）** | **C++ 面向对象 + 三线程 + mutex + 触摸 input 事件 + 无图形库交互闭环** | **C++11，std::thread + std::mutex** |

这个项目补上的关键拼图：

- V4L2 和 YOLOv5 项目证明了能用 C 处理 **采集 → 处理 → 显示** 的单线程流水线；
- LVGL 桌面证明了能用 C 构建 **复杂 GUI 应用**；
- STM32 智能锁证明了能做 **多传感器状态机和安全逻辑**；
- QOI 编码器证明了能深入 **二进制格式和位级操作**；
- 本项目展示 **C++ 面向对象封装、多线程异步输入（触摸）、mutex 保护共享状态、无图形库实时刷新主循环**。这在嵌入式 HMI、工业控制、交互设备中比"单线程循环 + 全局变量"更接近实际工程写法。

---

## 项目亮点

### 1. 三线程架构 + std::mutex

| 线程 | 入口 | 职责 |
|---|---|---|
| 主线程 | `main()` / `env::env_updata()` | 游戏主循环、画面刷新、蛇移动、食物刷新、碰撞检测、得分统计 |
| 触摸线程 | `fun1()` | 阻塞读取 `/dev/input/event6`，解析滑动方向，调用 `touch::set_forword()` |
| 终端控制线程 | `fun2()` | 终端菜单、暂停/继续、方向控制、日志查看/清空 |

共享状态 `touch::_forward`（当前移动方向）由 **静态 `std::mutex`** 保护：

```cpp
static mutex mtx;
static int _forward;
// get_forward() / set_forword() 内部加锁
```

展示了多线程程序中最核心的纪律：任何被多个线程读写的共享变量都必须有同步机制。

### 2. 无图形库，直接 mmap Framebuffer

`fb` 类打开 `/dev/fb0`，`mmap` 映射显存；`draw` 类按二维像素数组写 ARGB：

```cpp
int (*p_fb)[fb::_w] = (int(*)[fb::_w])fb::p_fb;
p_fb[y][x] = _color;
```

与 V4L2 项目的"采集到显示"、YOLOv5 项目的"采集到推理到显示"共享同一套 Framebuffer 底层能力，本项目的用法是 **由用户输入驱动画面实时更新**。

### 3. 触摸 input_event 原始解析

触摸线程直接 `read` `struct input_event`，解析 `EV_ABS / ABS_X / ABS_Y` 记录起止坐标，`EV_KEY / BTN_TOUCH / value==0` 判断抬手，根据滑动向量判断方向。LVGL 桌面项目通过 evdev 处理触摸，但 LVGL 屏蔽了 event 解析细节；本项目自己动手解析，证明理解 Linux input 子系统的原始事件格式。

### 4. C++ 面向对象封装

- `fb`：设备打开 / mmap / munmap / close，构造获取资源，析构释放；
- `draw`：画点、画矩形、矩形边框，持有颜色状态；
- `touch`：设备 fd、方向共享状态、静态 mutex、静态 get/set；
- `env`：游戏环境、主循环、食物、碰撞、计分；
- `snap`：蛇身路径（`std::list<point>`）、长度、方向、移动逻辑；
- `food`：食物类型、位置、颜色、是否被吃；
- `linux_time`：时间封装，用于计时和日志。


展示了 C++ 在嵌入式中的实际价值：**把设备资源、状态和操作封装成对象，让资源生命周期和业务逻辑绑定**。

### 5. 与 STM32 智能锁的状态优先级设计呼应

STM32 智能锁有"火灾报警优先于防盗、睡眠模式拒绝开门"的优先级设计；本项目有 **暂停 / 运行状态切换** 和 **炸弹 / 加速 / 护盾三种食物效果** 对游戏状态的影响。两者共同体现对"共享状态在不同输入下的优先级和切换"的持续关注。

---

## 硬件与运行环境

| 项目 | 说明 |
|---|---|
| 开发板 | RK3568 |
| 系统 | 嵌入式 Linux |
| 显示设备 | `/dev/fb0`，默认 1024×600 |
| 触摸设备 | `/dev/input/event6`，可根据实际节点修改 |
| 图形库 | 无，直接操作 Framebuffer |
| 语言 / 标准 | C++11 |
| 线程 | `std::thread` + `pthread` |

运行前确认设备节点：

```bash
ls /dev/fb*
cat /proc/bus/input/devices
```

如果触摸节点不是 `event6`，修改：

```cpp
touch touch1("/dev/input/event6");
```

---

## 三线程数据流

```text
                 +----------------------+
                 |      主线程           |
                 |  env::env_updata()   |
                 |  游戏循环/绘制/碰撞   |
                 +----------+-----------+
                            |
                            | get_forward()
                            v
                 +----------------------+
                 | touch::_forward      |
                 | static std::mutex    |
                 +----------+-----------+
                            ^
                            | set_forword()
        +-------------------+-------------------+
        |                                       |
+-------+--------+                     +--------+--------+
| 触摸线程 fun1  |                     | 终端线程 fun2   |
| read input_event|                    | 菜单/方向控制   |
+----------------+                     +-----------------+
```

---

## 无图形库绘制方案

1. `fb` 构造函数 `open("/dev/fb0", O_RDWR)`；
2. `mmap` 将显存映射到用户空间；
3. `draw` 将 `p_fb` 按 `int (*)[width]` 解释为二维像素数组；
4. `draw_point(x, y)` 写入 ARGB 颜色；
5. `draw_rect()` 绘制边框 + 填充，用于蛇身、食物、背景格子；
6. `fb` 析构时 `munmap` + `close`。

覆盖嵌入式 Linux 显示中最基础也最常被忽略的一环：**显存映射、像素格式、直接绘制、资源释放**。

---

## 触摸方向解析

```cpp
while (1) {
    int r = read(_fd, &event, sizeof(event));
    if (event.type == EV_ABS && event.code == ABS_X) { ... }
    if (event.type == EV_ABS && event.code == ABS_Y) { ... }
    if (event.type == EV_KEY && event.code == BTN_TOUCH && event.value == 0) break;
}
// 根据 start/end 差值判断滑动方向，映射为 1上 2左 3下 4右
```

实践了 **Linux input 子系统、`struct input_event`、设备节点阻塞读取和触摸手势方向识别**。

---

## 功能说明

- 蛇按固定时间步移动
- 触摸屏滑动控制方向
- 终端输入控制方向
- 暂停 / 继续
- 食物随机刷新
- 食物类型：普通食物（加分加长）、炸弹（无护盾则游戏结束）、加速（临时提高速度）、护盾（获得保护）
- 游戏结束记录分数到 `snap.log/score`
- 终端菜单支持查看和清空历史记录

---

## 项目结构

```text
.
├── main.cpp              # 入口，创建三线程，启动游戏
├── env.cpp / env.h       # 游戏环境、主循环、绘制、碰撞、食物逻辑
├── snap.cpp / snap.h     # 蛇对象，路径、长度、方向、移动
├── food.cpp / food.h     # 食物类型、颜色、位置、是否被吃
├── fb.cpp / fb.h         # Framebuffer open / mmap / munmap
├── draw.cpp / draw.h     # 画点、画矩形、矩形边框
├── control_forward.cpp   # 触摸 input_event 解析 + 方向共享状态 + mutex
├── control_forward.h
├── time.cpp / time.h     # 时间封装，计时和日志
└── snap.log/score        # 分数历史记录
```

---

## 编译与运行

```bash
g++ main.cpp env.cpp snap.cpp food.cpp draw.cpp fb.cpp control_forward.cpp time.cpp \
    -o snake -lpthread -std=c++11
sudo ./snake
```

或配置 `/dev/fb0` 和 `/dev/input/event6` 权限后直接运行：

```bash
./snake
```

---

## C++ 学习收获

- **类与对象封装**：设备、绘制、蛇、食物、环境、时间分别建模
- **构造 / 析构管理资源**：`fb` 和 `touch` 在析构时释放 fd 和映射内存
- **静态成员 + 静态函数**：`touch::_forward`、`touch::mtx`、`touch::get_forward()`
- **STL 容器**：`std::list<point>` 维护蛇身路径
- **运算符重载**：`snap::point::operator==`
- **多线程**：`std::thread` 创建触摸线程和终端控制线程
- **互斥锁**：`std::mutex` 保护共享方向状态
- **Linux 系统调用**：`open/read/close`、`mmap/munmap`、`fopen/fclose`
- **模块化设计**：头文件 + 源文件拆分，降低耦合

**简历条目建议**：

> 基于 RK3568 实现无图形库三线程贪吃蛇：不依赖 Qt/LVGL，直接 `mmap` 映射 `/dev/fb0` 完成像素级绘制；解析 Linux input 子系统 `input_event` 实现触摸滑动方向控制；采用三线程架构分离游戏主循环、触摸输入和终端控制，使用 `std::mutex` 保护共享方向状态；完成蛇身、食物、碰撞、计分和日志功能。

---

## 已知限制与改进方向

- `/dev/fb0` 和 `/dev/input/event6` 硬编码，可改为配置文件或命令行参数
- 使用原子退出标志替代 `pthread_cancel`，提升线程退出安全性
- 增加设备打开失败、`read` 返回错误等分支处理
- 适配不同 Framebuffer 分辨率和像素格式（RGB565 / ARGB8888）
- 使用脏矩形或双缓冲优化绘制
- 增加 Makefile / CMake，补充交叉编译脚本
- 对食物刷新、碰撞逻辑增加更系统的测试

---

## 总结

这个贪吃蛇项目在仓库矩阵中扮演"**C++ + 多线程 + 无图形库交互**"的角色：它和 V4L2 采集、LVGL 桌面、YOLOv5 流媒体共享同一套 Framebuffer 底层能力，但侧重点从"采集/推理/显示"转向"**用户输入驱动实时刷新 + 共享状态并发保护**"。对于嵌入式软件岗位，它展示的不只是"会写一个游戏"，而是 **C++ 面向对象封装、Linux 设备文件操作、`input_event` 原始解析、`std::mutex` 多线程纪律和板端调试** 的综合实践。
```
