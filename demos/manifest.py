# -*- coding: utf-8 -*-
"""学习工程包 Target 清单（供 gen_uvprojx.py 使用）。

每个 target 只需声明:
  name      : Target 名（同时作为输出 hex/axf 名前缀）
  app_files : app 目录下归属于该 Target 的源文件（相对包根目录）
  freertos  : 是否链接 FreeRTOS（05_rtos 用）
  extra_bsp: 可选，bsp 之外需要额外加入“bsp”组的文件（后续课程用，如 03 的 can.c）
所有 target 自动包含:
  - bsp      : bsp 下的 delay/gpio/uart/stm32f10x_it + extra_bsp
  - Startup    : startup_stm32f10x_hd.s + system_stm32f10x.c（引用 MDK-ARM/RTE 原文件）
  - Drivers/SPL: Drivers/src 全量 23 个标准外设源
"""

TARGETS = [
    {
        "name": "00_blank",
        "app_files": ["app\\00_blank\\main.c"],
        "freertos": False,
        "extra_bsp": [],
    },
    {
        "name": "01_gpio",
        "app_files": ["app\\01_gpio\\main.c"],
        "freertos": False,
        "extra_bsp": [],
    },
    {
        "name": "02_uart",
        "app_files": ["app\\02_uart\\main.c"],
        "freertos": False,
        "extra_bsp": [],
    },
    {
        "name": "03_can",
        "app_files": ["app\\03_can\\main.c"],
        "freertos": False,
        "extra_bsp": ["bsp\\can.c"],
    },
    {
        "name": "04_pwm",
        "app_files": ["app\\04_pwm\\main.c"],
        "freertos": False,
        "extra_bsp": ["bsp\\tim.c"],
    },
    {
        "name": "05_rtos",
        "app_files": ["app\\05_rtos\\main.c"],
        "freertos": True,
        "extra_bsp": [],
    },
    {
        "name": "06_i2c_mpu6050",
        "app_files": ["app\\06_i2c_mpu6050\\main.c"],
        "freertos": False,
        "extra_bsp": ["bsp\\i2c.c"],
    },
    {
        "name": "07_spi_w25q64",
        "app_files": ["app\\07_spi_w25q64\\main.c"],
        "freertos": False,
        "extra_bsp": ["bsp\\spi.c"],
    },
]
