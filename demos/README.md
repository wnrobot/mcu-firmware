# 嵌入式入门级别教程 · 示例工程（STM32F103VE 学习工程包）

> 这是一个**独立、自包含**的学习工程包：可整体拷贝到任意位置使用，**不依赖任何其它工程**。
> 6 个示例由浅入深覆盖 GPIO → UART → CAN → PWM → FreeRTOS/IWDG，全部用**本开发板真实资源**演示。
> 详细原理与硬件依据见 `docs/` 下三个文档。

---

## 1. 快速开始

| 步骤 | 操作 |
|---|---|
| 1 | 安装 **Keil MDK5** + `Keil.STM32F1xx_DFP` 设备包（提供 `stm32f10x.h`/SVD） |
| 2 | 打开某个示例工程，如 `projects\02_uart\02_uart.uvprojx` |
| 3 | `Options for Target → Device` 确认 **STM32F103VE**；`Target` 页勾选 **Use MicroLIB** |
| 4 | `Rebuild (F7)` → Build Output 应为 `0 Error(s)`；产物在 `projects\<名>\Objects\<名>.axf/.hex` |
| 5 | ST-Link 接 **P2 DEBUG_PORT**（SWDIO=PA13、SWCLK=PA14、GND）；`Options → Debug` 选 **ST-Link Debugger**、Port=SW |
| 6 | `Download (F8)` 烧录；串口用**板载 USB-C**（115200 8N1）观察打印 |
> 06/07 两个示例**无需外接任何器件**（读写板上 MPU6050 与 W25Q64）；接线、时序与验证见
> `docs/策略A_拆分实施方案.md` 的 §6.8 / §6.9，以及 `docs/外设模块学习手册.md` 的 §8.5 / §10.1。

> 命令行构建（可选）：
> ```powershell
> Remove-Item "projects\<名>\Objects" -Recurse -Force -ErrorAction SilentlyContinue
> & 'D:\keil5\UV4\UV4.exe' -b 'projects\<名>\<名>.uvprojx'
> # 日志：projects\<名>\Objects\<名>.build_log.htm
> ```

## 2. 硬件前提（本包按该开发板适配）

| 资源 | 板上实际 | 本包用法 |
|---|---|---|
| 主控 | STM32F103，LQFP100，HSE 8MHz → 72MHz | — |
| 调试 | P2 DEBUG_PORT（3V3/PA13/PA14/GND） | ST-Link SWD |
| 串口 | **USB-C + CH340G → USART1(PA9/PA10)** | 直接用 USB 线连 PC，**无需外部 USB-TTL** |
| 输出指示 | 板载**继电器 K3(PB0)/K2(PB1)**（高电平吸合，带指示 LED） | 板上**没有用户 LED**，故用继电器做指示 |
| 数字输入 | **P12 端子 IN_2 → PE8**（经 LVT-214 + 1K/10K） | 板上**没有用户按键**（K1 是复位键） |
| CAN | 板载收发器 U7 SN65VHD230（PA12/PA11） | CANH/CANL 走 P7/P4；**R14=120R 由 J2 跳线**决定 |
| PWM | **PA7 = TIM3_CH2 → 板上 P14（5V/DIN/GND）** | 与整机 WS2812 灯带同一引脚/通道 |
| 板载器件 | MPU6050（I²C1: PB6/PB7）、W25Q64（SPI2: PB12-15） | **本包已提供** `06_i2c_mpu6050`（软件模拟 I²C）与 `07_spi_w25q64`（默认只读，擦写测试带开关） |

## 3. 示例一览（建议按顺序学习）

| 工程 | 学习点 | 接线 | 预期现象 |
|---|---|---|---|
| `projects/00_blank/` | 时钟/GPIO/printf 最小闭环 | 仅 USB-C 线 | 继电器 K3 每 1s 吸合→释放；串口打印 `tick=N` |
| `projects/01_gpio/` | GPIO 输出 + 数字输入轮询 | IN_2(P12) 给低电平（无 24V 源可用杜邦线短接 GND） | IN_2 触发 → 继电器 K3 吸合并打印；恢复 → 断开 |
| `projects/02_uart/` | USART1 RXNE 中断接收回显 | 板载 USB-C | 串口助手发送内容原样回显；每秒打印 `rx_bytes` |
| `projects/03_can/` | bxCAN 位时序/过滤器/中断；自发自收 | 默认无需外设；进阶用板载 CAN(P7/P4) | 每 500ms 打印 `ok/fail/rx_total/rx_ok` 统计；收到测试帧后继电器 K3 吸合 |
| `projects/04_pwm/` | TIM PWM：时基/占空比，呼吸灯 | P14 的 DIN(PA7) 接示波器或 LED | 20kHz PWM，脉宽 0→100%→0；串口打印 duty |
| `projects/05_rtos/` | FreeRTOS 任务/队列 + IWDG 看门狗 | 仅 USB-C 线 | 每秒打印消息统计（N≈5）、继电器每 1s 翻转 |
| `projects/06_i2c_mpu6050/` | 软件模拟 I²C（GPIO 位翻转）：起始/停止/ACK/重复起始 | 无需外接（板载 MPU6050） | 串口打印 `WHO_AM_I=0x68` 与加速度/温度/角速度；继电器吸合 |
| `projects/07_spi_w25q64/` | SPI2 全双工 + 软件片选 + Flash 命令集 | 无需外接（板载 W25Q64） | 串口打印 `JEDEC ID = EF 40 17` 与首 16 字节；继电器吸合 |

> - 03_can 进阶：把 `app/03_can/main.c` 的 `CAN_DEMO_LOOPBACK` 改 `0` 后重编译，接板上 CANH/CANL 观察；注意 **J2 跳线/R14 终端电阻**（整条总线只能有两个 120Ω）。
> - 05_rtos 进阶：`IWDG_DEMO_ENABLE` 改 `1` 可演示“任务饿死 → 看门狗复位”，**演示完务必改回 0**。

## 4. 目录结构

```
示例工程/                      # 本包根目录（可放任意位置）
├─ projects/<示例名>/         # 每示例一个独立 Keil 工程（各自 Objects/Listings 隔离）
├─ bsp/                       # 平台层：从整机 Core/Src 裁剪的基础驱动（delay/gpio/uart/can/tim + it）
│   └─ inc/                   # 头文件 + stm32f10x_conf.h + FreeRTOSConfig.h + cmsis/
├─ app/<示例名>/main.c        # 各示例业务代码
├─ lib/                       # ★ 自包含依赖（不再引用整机工程）
│   ├─ Drivers/{src,inc}            # ST 标准外设库 SPL
│   ├─ FreeRTOS/{src,include,port}  # FreeRTOS + CM3 port + MemMang/heap_4
│   ├─ Device/STM32F103VE/          # startup_stm32f10x_hd.s、system_stm32f10x.c
│   └─ template/project.uvprojx     # 生成器用的 Keil 工程模板
├─ docs/                      # 模块学习手册 / 拆分方案 / 开发板硬件分析
├─ gen_uvprojx.py             # 由 manifest 重新生成 6 个工程
├─ manifest.py                # 示例清单（源文件 / 是否含 FreeRTOS）
└─ README.md
```

## 5. 新增/修改示例

1. 新建 `app/<名字>/main.c`（入口 `main()`）；
2. 在 `manifest.py` 的 `TARGETS` 里加一项：`app_files`、需要外设驱动时填 `extra_bsp`、需要 RTOS 时 `"freertos": True`；
3. 运行 `python gen_uvprojx.py` 重新生成全部工程 → 打开 `projects/<名字>/<名字>.uvprojx` 编译。

## 6. 文档索引（`docs/`）

| 文档 | 内容 |
|---|---|
| `外设模块学习手册.md` | 对照**整机固件**的模块精讲（GPIO/UART/CAN/PWM/SPI/IWDG、接线与观测方法） |
| `开发板硬件分析.md` | 原理图分析：板载资源、引脚分配、与学习示例的适配结论 |
| `策略A_拆分实施方案.md` | 本学习工程包的由来、结构、各示例的接线/编译/烧录/验证手册 |

> - 06_i2c_mpu6050：若打印 `MPU6050 not found`，检查 PB6/PB7 是否被 P11 排针上的外部器件拉低、10K 上拉是否在位；地址 0x68/0x69 由板上 AD0 决定（示例会自动探测）。
> - 07_spi_w25q64：默认**只读**（读 ID + 读数据）；要做擦写验证需把 `W25Q_DEMO_ERASE_WRITE` 改成 `1` 并重新编译 —— 它只会擦除**最后一个 4KB 扇区**。

> 两份文档均已包含 **I²C / SPI 示例**的接线、时序要点、寄存器/命令速查与验证、排障内容。

## 7. 常见问题

- **串口无输出**：确认用**板载 USB-C** 那一路（CH340 驱动已装），115200 8N1。
- **听到继电器“咔嗒”声**：正常 —— 板上无用户 LED，示例用继电器 K3 作输出指示；不想要可在 app 里注释 `OUT_TOGGLE()`。
- **01_gpio 输入没反应**：IN_2 需要被拉低才触发；无 24V 源可用杜邦线把 IN_2 与 IN_COM/GND 短接验证（先对丝印确认）。
- **03_can Normal 模式抓不到帧**：查分析仪 1Mbps、CANH/CANL 接法、**J2/R14 终端电阻**设置。
- **05_rtos 反复复位**：把 `IWDG_DEMO_ENABLE` 改回 `0` 重新烧录。
- **编译报 `core_cm3.h` 找不到**：CMSIS 头已随包（`bsp/inc/cmsis`），若仍报错请检查工程 IncludePath。
- **换电脑后打不开/编译失败**：确认已安装与工程匹配的 `Keil.STM32F1xx_DFP`；本包内路径全为相对路径，可整体移动。
