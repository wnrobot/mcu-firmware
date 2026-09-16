# AgroSmart 开发环境与烧录说明

**适用板卡**：AgroSmart（武汉未农智能科技有限公司）
**主控芯片**：STM32F103VET6（LQFP-100，512KB Flash，64KB SRAM）
**板卡版本**：26.2.27V0.7
**文档定位**：面向自研 C 代码的开发、构建与烧录操作规范

## 一、开发环境总览

AgroSmart 开发采用 **STM32CubeMX + Keil MDK-ARM** 工具链，配合 **ST-Link** 调试器完成代码生成、编译、烧录与在线调试。

| 工具/组件           | 推荐版本                           | 用途                                     |
| :------------------ | :--------------------------------- | :--------------------------------------- |
| Keil MDK-ARM        | v5.43 及以上                       | IDE、编译、下载、调试                    |
| ARM Compiler        | AC6（v6.18+）                      | C 代码编译                               |
| STM32F1xx_DFP       | 2.2.0                              | STM32F1 芯片支持包                       |
| STM32CubeMX         | 最新版                             | 引脚/时钟/外设图形化配置，生成初始化代码 |
| STM32Cube FW_F1     | V1.8.x                             | HAL 库                                   |
| ST-Link 驱动        | STSW-LINK009 / CubeProgrammer 随附 | 调试器识别                               |
| STM32CubeProgrammer | v2.15.0+                           | 独立烧录工具（可选）                     |
| FreeRTOS Kernel     | V10.x（推荐）                      | 实时操作系统                             |

> **强制要求**：Keil 安装路径必须为纯英文，不得包含空格或中文字符（如 `C:\Keil_v5`）。

## 二、软件安装与配置

### 2.1 安装顺序

1. **安装 Keil MDK-ARM**：完成安装后，通过 Pack Installer 安装 **STM32F1xx_DFP** 芯片支持包。
2. **安装 ARM Compiler 6**：MDK v5.43 默认搭载 AC6。若使用旧版 MDK 且需要使用 AC5，需单独安装 ARM Compiler 5。
3. **安装 STM32CubeMX**：运行依赖 **Java 1.7 及以上版本**，Windows 安装包自带 JRE，Linux/macOS 需预先安装 OpenJDK 11+。
4. **安装 ST-Link 驱动**：推荐通过 STM32CubeProgrammer 随附驱动安装。若此前使用过 ST-Link Utility，建议先在设备管理器中**完全卸载旧驱动**，勾选“尝试删除此设备的驱动程序”，然后重新插拔 ST-Link 让系统自动安装新驱动。

### 2.2 ST-Link 驱动验证

ST-Link 插入 PC 后，设备管理器中应出现 “STMicroelectronics STLink dongle” 或类似条目。若状态指示灯持续快速闪烁（约 2Hz 以上），表明 USB 枚举失败，极大概率是驱动未正确安装。

## 三、工程创建与配置

### 3.1 工程目录结构

根据《强制性编码规范》，自研代码目录划分如下：

text

```
AgroSmart_Project/
├── Core/              # CubeMX 生成代码（不全面重写，修改时最小侵入）
├── Application/       # 应用层：任务编排、业务逻辑
├── Services/          # 服务层：协议解析、遥测聚合、模式裁决
├── BSP/               # 板级支持：具体外设驱动
├── Platform/          # 平台层：HAL/LL 封装、寄存器操作集中处
├── Config/            # 配置：功能开关、限值、引脚映射、周期
├── Tests/             # 测试：宿主机测试、桩替换
├── Drivers/           # HAL/LL 与 CMSIS
└── Middlewares/       # FreeRTOS 等第三方中间件
```



> **强制**：`Application/` 与大多数 `Services/` **不得**直接操作寄存器或依赖芯片句柄；所有直接操作 HAL/LL 的代码必须集中在 `Platform/` 或 `BSP/`。

### 3.2 STM32CubeMX 配置要点

1. **芯片选型**：在 CubeMX 中搜索并选择 `STM32F103VETx`。
2. **时钟配置（RCC）**：
   - **HSE**：选择 **Crystal/Ceramic Resonator**，输入频率 **8MHz**。
   - **LSE**：若使用 RTC，选择 Crystal/Ceramic Resonator，频率 **32.768kHz**。
   - **PLL 配置**：HSE 经 PLL 9 倍频至 **72MHz** 作为系统主时钟（SYSCLK）。
3. **调试接口**：在 **SYS** 中将 Debug 设置为 **Serial Wire**（SWD），对应 PA13（SWDIO）、PA14（SWCLK）。
4. **时基源**：将 **Timebase Source** 设置为 **SysTick**（若使用 FreeRTOS，CubeMX 会自动将 HAL 时基切换至其他定时器，如 TIM1）。
5. **FreeRTOS 配置**（若使用）：
   - 在 Middleware 中选择 **FREERTOS**，接口选择 **CMSIS_V2**。
   - 在 **Config parameters** 中确认 `configTOTAL_HEAP_SIZE` 足够（STM32F103VET6 有 64KB SRAM，建议堆区不超过 20KB，具体按任务数量与栈大小估算）。
   - **强制**：任务栈大小必须按职责预估，禁止在关键任务或深调用链中定义大局部数组或大结构体。

### 3.3 生成 Keil 工程

在 CubeMX 的 **Project Manager** 中：

- **Toolchain/IDE** 选择 **MDK-ARM V5**。
- 填写工程名称与路径。
- 点击 **GENERATE CODE**，生成后可直接点击 **Open Project** 打开 Keil 工程。

> **禁止**：不要在 CubeMX 生成的 `Core/` 目录中直接编写自研业务逻辑。自研代码应放在 `Application/`、`Services/` 等独立目录中。

### 3.4 Keil 工程关键配置

打开 Keil 工程后，进入 **Project → Options for Target**，逐项确认：

**Target 选项卡**：

- 芯片型号自动显示为 `STM32F103VE`。
- 确认 Flash 算法已自动选择（通常为 `STM32F10x High-density Flash`）。

**C/C++ 选项卡**：

- **Define** 中应包含：`USE_HAL_DRIVER`、`STM32F103xE`。
- **Include Paths** 中应包含所有自研模块的头文件目录（`../Application/Inc`、`../Services/Inc` 等），以及 HAL 库路径。
- **优化级别建议**：Debug 配置使用 `-O0`，Release 配置使用 `-Os`（优先体积优化）。

**Debug 选项卡**：

- 下拉菜单选择 **ST-Link Debugger**。
- 点击 **Settings**，进入子配置页。

**Output 选项卡**：

- 勾选 **Create HEX File**（便于使用 CubeProgrammer 独立烧录）。

**构建配置（强制规范要求）** ：

- **必须**在提交前完成一次真实构建，构建目标明确。
- **禁止**根据阅读代码直接宣称“可用”【风险标准 7.1】。
- 若存在多个构建目录或历史产物，**必须**清理混淆，确保当前联调固件来源唯一。

## 四、ST-Link 调试器配置

### 4.1 物理连接

| 信号线    | ST-Link 引脚 | STM32 目标板引脚 | 必须性                           |
| :-------- | :----------- | :--------------- | :------------------------------- |
| **SWDIO** | SWDIO        | **PA13**         | **必须**                         |
| **SWCLK** | SWCLK        | **PA14**         | **必须**                         |
| **GND**   | GND          | GND              | **必须**                         |
| **VCC**   | 3.3V         | VCC              | 可选（目标板独立供电时建议断开） |

> 推荐使用 **20cm 以内**的杜邦线或排线连接；长线需降低 SWCLK 时钟频率。

### 4.2 Keil 中的调试器设置

在 **Debug → Settings** 中配置：

| 参数项             | 必须设置                       | 说明                        |
| :----------------- | :----------------------------- | :-------------------------- |
| **Port**           | **SW**（不是 JTAG）            | STM32F103VET6 推荐 SWD 模式 |
| **Max Clock**      | 1MHz~4MHz（首次连接建议 1MHz） | 降低频率可提高连接稳定性    |
| **Reset**          | `SYSRESETREQ` 或 `VECTRESET`   | 下载后自动复位              |
| **Flash Download** | 勾选 **Reset and Run**         | 下载完成后自动运行程序      |

配置正确后，Settings 窗口右下角应识别到 **SW Device** 和芯片 ID（`ARM CoreSight SW-DP`）。若未识别，依次排查：

1. 目标板是否已上电（VDD ≥ 2.0V，典型 3.3V）。
2. SWDIO/SWCLK/GND 三线是否导通（万用表检查）。
3. PA13/PA14 是否被其他外设复用且未释放。
4. 尝试降低 SWCLK 频率至 1MHz 以下。

## 五、烧录操作

### 5.1 方式一：Keil 内直接烧录（推荐日常开发）

1. 完成 Debug 配置后，点击工具栏 **Load** 按钮（或按 F8）。
2. Keil 自动执行编译 → 下载 → 复位运行。
3. 观察输出窗口的 `Programming Done. Verify OK.` 提示。

### 5.2 方式二：STM32CubeProgrammer（独立烧录）

适用于需要批量烧录、校验或擦除芯片的场景。

**步骤**：

1. 打开 STM32CubeProgrammer。
2. 连接方式选择 **ST-LINK**，接口选择 **SWD**，点击 **Connect**。
3. 连接成功后，界面显示芯片型号和 Flash 大小。
4. 点击 **Erasing & Programming**：
   - 可选 **Erase Chip**（全片擦除）或 **Erase Sectors**（按扇区擦除）。
   - 点击 **Browse** 选择编译生成的 `.hex` 或 `.bin` 文件。
   - 勾选 **Verify programming** 进行校验。
5. 点击 **Start Programming** 开始烧录。

**BOOT0 跳线说明**：

- **正常烧录**：BOOT0 = **0**（从主 Flash 启动）。
- **若芯片被锁定或无法连接**：将 BOOT0 跳线帽接至 **高电平**（3.3V），上电后烧录，完成后恢复 **低电平** 并复位运行。

### 5.3 烧录后验证

烧录完成后**必须**进行基本验证：

- 观察板载状态指示灯或串口输出。
- 若程序包含 FreeRTOS，确认任务正常调度（如通过串口打印任务心跳）。
- **禁止**仅以“烧录成功”作为通过依据；**必须**确认行为与预期一致【风险标准 7.3】。

## 六、FreeRTOS 环境专项说明

### 6.1 FreeRTOS 源码裁剪

从 FreeRTOS 官网获取源码后，`portable/` 目录下**只需保留**：

- `RVDS/ARM_CM3`（STM32F103 为 Cortex-M3 内核）
- `MemMang`（内存管理，推荐使用 `heap_4.c`）

其余架构目录可删除，以减少工程冗余。

### 6.2 Keil 工程分组

在 Keil 中创建两个分组：

| 分组名                | 添加文件                                                     |
| :-------------------- | :----------------------------------------------------------- |
| **FreeRTOS_CORE**     | `tasks.c`、`queue.c`、`list.c`、`timers.c`（可选 `event_groups.c`、`croutine.c`） |
| **FreeRTOS_PORTABLE** | `portable/RVDS/ARM_CM3/port.c`、`portable/MemMang/heap_4.c`  |

**头文件路径**需添加：

- `./Middlewares/FreeRTOS/Source/include`
- `./Middlewares/FreeRTOS/Source/portable/RVDS/ARM_CM3`

### 6.3 FreeRTOSConfig.h 关键配置

`FreeRTOSConfig.h` 必须放置在 `Core/Inc/` 或自研 `Config/` 目录中，并在 Keil 的 Include Paths 中正确引用。关键配置项：

c

```
#define configUSE_PREEMPTION            1   // 抢占式调度
#define configCPU_CLOCK_HZ              72000000UL
#define configTICK_RATE_HZ              1000        // 1ms 节拍
#define configTOTAL_HEAP_SIZE           ( ( size_t ) ( 20 * 1024 ) )  // 按实际任务估算
#define configMAX_PRIORITIES            7
#define configMINIMAL_STACK_SIZE        128         // 按职责预估，不可盲目沿用默认值
```



> **强制**：`configTOTAL_HEAP_SIZE` 必须根据实际任务数量和栈大小预估，**禁止**凭经验随意设置。高优先级任务栈**必须**预留安全余量，并启用栈溢出钩子（`configCHECK_FOR_STACK_OVERFLOW = 2`）。

### 6.4 FreeRTOS 中断优先级配置

STM32F103 的 NVIC 优先级分组需与 FreeRTOS 匹配：

```
// 在 main() 中，HAL_Init() 之后调用
HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);  // 4 位抢占优先级，0 位子优先级
```

`FreeRTOSConfig.h` 中：

```
#define configPRIO_BITS                 4
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY      15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY  5
#define configKERNEL_INTERRUPT_PRIORITY   ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS) )
```

> **强制**：任何调用 FreeRTOS API 的中断，其优先级数值**必须** ≥ `configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY`（即优先级不高于 5）。**禁止**在 ISR 中使用非 `FromISR` 版本的 API。

## 七、提交与联调准入门槛

根据《通用风险标准与准入门槛》，在烧录并进入下一阶段前，**必须**确认以下事项：

### 7.1 提交前最低门槛

- 完成一次**真实构建**，构建目标明确（Debug/Release 不可混淆）。
- 本次改动涉及的关键链路已做对应验证。
- 不存在**阻断项**（详见《编码规范》第 8.1 节）。
- 高风险项已修复，或有明确临时隔离措施和责任说明。
- **发布路径无未隔离调试代码**（如残留 `printf`、临时 bypass、调试 stub）。

### 7.2 联调前最低门槛

- 当前联调固件来源**唯一**，target/profile 明确。
- 通信、控制、执行、反馈**四条关键链路**已确认。
- 关键命令具备 **timeout/freshness/session** 控制。
- 高优先级任务、ISR、关键共享状态已做风险复查。
- **关键安全闸门没有被绕过**。

### 7.3 禁止项（一票否决）

以下任一情况出现时，代码**不得**烧录进入正式基线：

- 未检查可失败接口的返回值。
- 外部输入未经校验直接参与数组访问、偏移计算或状态切换。
- ISR 中执行业务解析、复杂逻辑、阻塞操作或日志输出。
- 共享状态跨任务/中断访问却无明确同步策略。
- 用 `volatile` 代替同步设计。
- 使用指针到 `uint32_t` 的截断转换。
- 对外暴露模块内部全局可写状态。

## 八、常见问题速查

| 现象                    | 可能原因                                          | 处理动作                                                     |
| :---------------------- | :------------------------------------------------ | :----------------------------------------------------------- |
| Keil 无法识别 ST-Link   | 驱动未安装或旧驱动冲突                            | 设备管理器卸载旧驱动，重新插拔安装                           |
| Settings 中无 SW Device | SWD 接线错误/目标板未供电                         | 检查 PA13/PA14/GND 连通性，测量 3.3V                         |
| 烧录后无运行            | BOOT0 跳线错误/未勾选 Reset and Run               | 确认 BOOT0=0，勾选 Flash Download → Reset and Run            |
| 芯片被锁无法连接        | 读保护或选项字节错误                              | 将 BOOT0 置高电平后连接，执行全片擦除                        |
| FreeRTOS 任务不调度     | 中断优先级配置错误/未调用 `vTaskStartScheduler()` | 检查 NVIC 分组与 `configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY` |
| 编译通过但行为异常      | 只验证编译未验证行为                              | **必须**回看主链路，在真实硬件上验证关键链路                 |

> **总结**：开发环境搭建完成后，**每次烧录前必须满足提交前最低门槛**；进入联调前**必须满足联调前最低门槛**。没有验证证据，不得宣称通过；有阻断项，不得进入正式基线。

----------------------------

## **开发环境说明**

| 组件                   | 推荐版本/型号                      | 备注与说明                                                   |
| :--------------------- | :--------------------------------- | :----------------------------------------------------------- |
| **集成开发环境 (IDE)** | **Keil MDK-ARM v5.43.121**         | 当前稳定性与兼容性最佳的版本。请注意，**安装路径必须为纯英文，不能包含空格或中文字符**（如 `C:\Keil_v5`）。 |
| **编译器 (Compiler)**  | **ARM Compiler 6.18 (AC6)**        | MDK v5.43.121 默认搭载。如果使用旧版MDK，也可选择 **ARM Compiler 5 (AC5)**，但AC6在新项目上优化更好。 |
| **芯片支持包 (DFP)**   | **Keil.STM32F1xx_DFP.2.2.0.pack**  | 这是MDK识别STM32F1系列芯片所必需的。安装后在新建工程时选择 `STM32F103VE` 系列。 |
| **初始化代码生成器**   | **STM32CubeMX** (最新版即可)       | 用于图形化配置引脚、时钟树，并自动生成初始化代码。注意其运行依赖 **Java (V1.7及以上版本)** 环境。 |
| **HAL库**              | **STM32Cube FW_F1 V1.8.x**         | 即STM32F1的HAL库，`STM32CubeMX`会自动下载匹配的版本。        |
| **标准外设库 (SPL)**   | **STM32F10x_StdPeriph_Lib_V3.5.0** | 这是旧版的“标准库”，适合习惯寄存器操作或对代码体积有极致要求的开发者。目前新项目更推荐使用HAL库。 |
| **下载/调试器**        | **ST-LINK V2**                     | 官方推荐的调试器，性价比高且兼容性最好。此外，**J-Link** 和 **DAP-Link** 也都是成熟可靠的选择。 |
| **调试器驱动**         | 对应调试器的官方驱动程序           | 例如ST-LINK需安装ST官方的驱动，确保系统能识别设备。          |