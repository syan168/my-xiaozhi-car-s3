# 小智 AI 智能小车（ESP32-S3 四驱版）

基于 [xiaozhi-esp32](https://github.com/78/xiaozhi-esp32) 与 [ZHINENG-xiaoche-C3MINI](https://github.com/mohutubiao/ZHINENG-xiaoche-C3MINI) 深度适配移植的 **ESP32-S3 + 1.54 寸 IPS 彩屏 + 4WD 四驱差速 AI 智能小车**。

**板型** `xiaozhi-car-s3` ｜ **主控** ESP32-S3-N16R8（16MB Flash + 8MB PSRAM）｜ **驱动** DRV8833（带 STBY 急停）｜ **显示** 1.54" ST7789 IPS 240×240 彩屏

---

## 1. 核心功能

- **纯语音免按键唤醒**：开启 AFE + WakeNet9 模型，直接喊 **“你好小智”** 即可唤醒对话。
- **语音指挥运动**：支持 **“往前走两秒”“后退”“左转”“右转”“转个圈”“跳个舞”“探索模式”** 等自然语言指令，大模型通过 MCP 工具自动编排执行。
- **待机动态大眼睛**：待机、聆听与说话状态均通过 1.54 寸 IPS 彩屏显示会眨眼、左右张望、随情绪变化的 **RoboEyes 动态眼睛**。
- **手机网页双摇杆遥控**：连上 Wi-Fi 后设备在 80 端口启动 Web 服务，手机浏览器访问小车 IP 即可用双摇杆实时驾驶、调节全局速度上限与修正转向。
- **双电源物理隔离**：主控与电机动力独立供电、公共地互联，配有 470µF 储能电容与 10kΩ STBY 硬件下拉，杜绝上电抽搐和掉电重启。
- **无传感器兼容**：未接入 VL53L0X 激光避障模块时自动进入 `kNoSensor` 状态放行前进；接入后重启即可自动启用防碰撞与防跌落保护。

---

## 2. 硬件配置与引脚定义（对照小智 V3.0 扩展底板原理图）

| 模块 | 引脚 / 端口 | 详细说明 |
| :--- | :--- | :--- |
| **主控核心** | ESP32-S3-N16R8 | 双核 240MHz，16MB Flash，8MB Octal PSRAM |
| **1.54" IPS 彩屏 (`U13`)** | `SCL=21, SDA=47, RES=45, DC=40, CS=41, BLK=42` | ST7789 SPI 驱动（240×240），背光 PWM 使用 `LEDC_CHANNEL_0` |
| **INMP441 麦克风 (`U9`)** | `WS=4, SCK=5, SD=6` | I2S 数字音频输入（Simplex） |
| **MAX98357A 功放 (`U3`)** | `DOUT=7, BCLK=15, LRCK=16` | I2S 数字音频输出，驱动喇叭 |
| **板载交互按键** | `BOOT=0` | 开机按住进配网 / 运行期切换对话状态 |
| **DRV8833 电机驱动** | `AIN1=18, AIN2=17, BIN1=13, BIN2=10, STBY=9` | 四驱同侧并联差速驱动（`LEDC_CHANNEL_4~7`），`STBY` 接 10kΩ 下拉电阻到 GND |
| **VL53L0X 激光避障（预留）** | `SDA=11, SCL=12` | I2C 接口（0x29），可随时选装 |

### 供电架构
- **主控电源**：3.7V 聚合物锂电池接小智底板 `B+/B-` 接口。
- **动力电源**：3.7V 14500 锂电池正极串联 `SS12D00` 物理拨动开关接 DRV8833 `VM`，负极接 `GND`；在 `VM–GND` 就近并联 **470µF 16V** 电解电容。
- **共地要求**：小智底板 `GND` 与 DRV8833 信号 `GND` 必须用导线相连。

---

## 3. 手机网页遥控 & 语音指令

1. **配网**：首次开机手机连接 `Xiaozhi-xxxx` 热点，浏览器打开 `192.168.4.1` 配置 2.4G Wi-Fi。
2. **唤醒**：直接喊 **“你好小智”**。
3. **网页遥控**：对小智说 **“你的 IP 地址是多少”**，同局域网下手机浏览器打开 `http://<小车IP>`，点击进入控制页面即可使用双摇杆遥控。

---

## 4. 编译与烧录

### 方式一：GitHub Actions 云端自动编译（推荐）
推送代码至 `main` 分支后，GitHub Actions（基于 `espressif/idf:release-v5.5` 容器）会自动编译并上传成品 `xiaozhi-car-s3-firmware`（内含 `merged-binary.bin`）。

### 方式二：本地 ESP-IDF 编译
环境：**ESP-IDF v5.5+**，目标芯片 `esp32s3`：

```bash
python scripts/release.py xiaozhi-car-s3 --name xiaozhi-car-s3
```

### 一键烧录合并固件
使用 `esptool` 将编译好的 `merged-binary.bin` 从 `0x0` 地址写入（端口按实际修改）：

```bash
esptool --chip esp32s3 --port COM8 --baud 921600 write-flash -z 0x0 merged-binary.bin
```

---

## 5. 致谢与许可证

- 基于 [78/xiaozhi-esp32](https://github.com/78/xiaozhi-esp32)（MIT）与 [mohutubiao/ZHINENG-xiaoche-C3MINI](https://github.com/mohutubiao/ZHINENG-xiaoche-C3MINI)（GPL-3.0）二次开发。
- 本项目遵循 **GNU General Public License v3.0** 开源协议，详见 [LICENSE](LICENSE)。
