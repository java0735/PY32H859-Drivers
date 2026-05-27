# PY32H859-Drivers

普冉半导体 (Puya Semiconductor) **PY32H859** 系列 MCU 的外设驱动库与 CMSIS 支持包。

本仓库聚合了与 PY32H859 相关的 Arm CMSIS、Puya 官方 HAL 驱动、官方 Start Kit 板级支持，并附一个把寄存器表生成 CMSIS 设备头的小工具，便于直接接入 Keil MDK / IAR / GCC 等 Cortex-M 工具链。

## 目录结构

```
PY32H859-Drivers/
├── Doc/
│   └── PCD100 寄存器列表260519_zgl.xlsx         寄存器定义表，gen_header.py 的输入
├── Drivers/
│   ├── BSP/
│   │   └── PY32H859xx_Start_Kit/                官方 Start Kit 开发板的 LED / Key 板级支持
│   ├── CMSIS/                                    Arm CMSIS
│   │   ├── Core/  Include/  Device/  Driver/  RTOS2/
│   │   ├── ARM.CMSIS.pdsc
│   │   └── LICENSE                               CMSIS 自带的 Apache 2.0 全文
│   └── PY32H859_HAL_Driver/                      Puya 官方 HAL 驱动
│       ├── Inc/                                  头文件
│       └── Src/                                  源文件
├── Tools/
│   └── gen_header.py                             从 Doc/ 的寄存器表生成 CMSIS 设备头
├── LICENSE                                       许可证总览（各组件协议）
└── README.md
```

## 使用

### 接入到你的工程

将以下路径加入工程的 include 与 source 列表：

- `Drivers/CMSIS/Core/Include`，`Drivers/CMSIS/Device/PUYA/PY32H859/Include`
- `Drivers/PY32H859_HAL_Driver/Inc`、`Drivers/PY32H859_HAL_Driver/Src`
- 可选：`Drivers/BSP/PY32H859xx_Start_Kit/`（仅当你使用 Puya 官方 Start Kit 开发板）

启动文件位于 `Drivers/CMSIS/Device/PUYA/PY32H859/Source/` 下，按目标工具链选用对应版本。

### 重新生成 CMSIS 设备头

当 `Doc/` 中的寄存器表更新后，可重新生成 `py32h859xI.h`：

```sh
pip install openpyxl
python Tools/gen_header.py
```

默认读 `Doc/PCD100 寄存器列表260519_zgl.xlsx`，写出到 `Drivers/CMSIS/Device/PUYA/PY32H859/Include/py32h859xI.h`。可用 `--excel <path>` / `--output <path>` / `--dry-run` 自定义。

## 许可证

本仓库聚合了多方组件，各部分许可证不同，**整体不可视为单一协议**。详细总览见根目录 [`LICENSE`](./LICENSE)：

| 组件 | 许可证 | 版权持有者 |
|---|---|---|
| `Drivers/CMSIS/` | Apache License 2.0 | Arm Limited |
| `Drivers/PY32H859_HAL_Driver/` | BSD 3-Clause | Puya Semiconductor |
| `Drivers/BSP/` | BSD 3-Clause | Puya Semiconductor / STMicroelectronics |
| `Tools/gen_header.py` 及其生成的 `py32h859xI.h` | BSD 3-Clause | 本仓库贡献者 |
| `Doc/` 寄存器表 | 仅供参考 | 普冉半导体 |

引用或再分发上游代码时，请保留各源文件原有的版权与许可声明。

## 致谢

- [Puya Semiconductor](https://www.puyasemi.com/) —— PY32H859 芯片与官方 HAL / BSP 源码
- [Arm CMSIS](https://github.com/ARM-software/CMSIS_5) —— Cortex-M 标准外设抽象层
