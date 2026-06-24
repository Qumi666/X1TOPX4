# X1TOPX4

X1TOPX4 是为 X1 飞控整理的 PX4 板级固件文件。仓库按主控频率提供了 3 套板级目录，传感器和外设总线配置保持一致，主要区别是板级命名和主控运行频率。

## 目录说明

| 目录 | 说明 |
| --- | --- |
| `X1_360MHz/` | X1 飞控 360 MHz 版本板级文件 |
| `X1_400MHz/` | X1 飞控 400 MHz 版本板级文件 |
| `X1_480MHz/` | X1 飞控 480 MHz 版本板级文件 |

每个目录都包含 PX4 板级配置文件、启动脚本和底层总线定义，例如：

- `default.px4board`：PX4 模块和驱动裁剪配置。
- `init/rc.board_sensors`：板载传感器启动脚本。
- `src/spi.cpp`：SPI 总线和片选配置。
- `src/i2c.cpp`：I2C 总线配置。
- `src/board_config.h`：GPIO、电源、ADC、硬件版本等板级定义。
- `src/SPL06_SPI.cpp`：可选替换的 SPL06 SPI 驱动文件。

## 板载传感器和接口

根据板级文件，X1 默认启动的板载传感器如下：

| 传感器 | 用途 | 接口/总线 | 片选或地址 | 默认状态 |
| --- | --- | --- | --- | --- |
| SPL06 | 气压计 | SPI1 | CS: PB1 | 默认启动，`spl06 -s start` |
| BMI088 Accel | 加速度计 | SPI4 | CS: PC13 | 默认启动，`bmi088 -A -R 12 -s start` |
| BMI088 Gyro | 陀螺仪 | SPI4 | CS: PI8 | 默认启动，`bmi088 -G -R 12 -s start` |
| BMM150 | 磁力计 | SPI4 | CS: PI4 | 板级 SPI 中有定义，但当前 `default.px4board` 默认关闭驱动 |
| SPI Flash | 存储器件 | SPI5 | CS: PF10 | 板级定义存在，当前参数默认存储在 microSD |

`src/spi.cpp` 里还定义了另一组 BMI088 片选：

| 传感器定义 | 接口/总线 | 片选 |
| --- | --- | --- |
| BMI088 Gyro | SPI4 | PI10 |
| BMI088 Accel | SPI4 | PI11 |

当前启动脚本只用 `bmi088 -A/-G -s start` 启动 SPI 内部总线上的 BMI088，实际由 PX4 驱动按总线配置探测匹配设备。

## I2C 总线

`src/i2c.cpp` 定义了 4 路 I2C：

| I2C 总线 | 类型 | 说明 |
| --- | --- | --- |
| I2C1 | 外部 | 外设扩展总线 |
| I2C2 | 外部 | GPS 接口上的外部罗盘总线，启动脚本执行 `i2c_launcher start -b 2` |
| I2C3 | 外部 | 外设扩展总线 |
| I2C4 | 内部 | 板内 I2C 总线 |

`board_config.h` 中还定义了 `PX4_I2C_OBDEV_SE050` 地址 `0x48`，以及 SPL06 的数据就绪引脚 `PG5`。

## ADC 和电源检测

板级文件启用了 `board_adc start`，并定义了以下 ADC 检测项：

- 3.3 V 传感器电源检测：SENSORS1、SENSORS2、SENSORS3、SENSORS4。
- 5 V 电源检测：`ADC_SCALED_V5_CHANNEL`。
- 6.6 V / 3.3 V ADC 检测：`ADC_ADC3_6V6_CHANNEL`、`ADC_ADC3_3V3_CHANNEL`。
- 硬件版本/修订检测：`HW_VER`、`HW_REV`。

## SPL06 高度漂移修正

仓库中每个频率目录都提供了修改过的 `src/SPL06_SPI.cpp`。如果遇到 SPL06 高度漂移问题，可以选择将对应频率目录里的该文件替换到 PX4 源码中的 SPL06 SPI 驱动实现，再重新编译固件。

是否使用该修改文件是可选项：

- 默认构建可以只使用 X1 的板级文件。
- 如果实际飞行或静置测试中发现 SPL06 高度数据漂移，再启用修改过的 `SPL06_SPI.cpp`。

## 使用建议

1. 根据 X1 主控频率选择对应目录：`X1_360MHz`、`X1_400MHz` 或 `X1_480MHz`。
2. 将对应目录作为 PX4 的板级目录使用。
3. 按需选择是否替换 `SPL06_SPI.cpp`。
4. 编译并烧录对应的 PX4 固件。

三套频率版本的传感器总线定义一致，README 中的传感器和接口说明适用于 `X1_360MHz`、`X1_400MHz`、`X1_480MHz`。
