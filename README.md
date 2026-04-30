# Computing Network Assignment 11

## 项目概述

本项目包含三个网络协议相关的实验任务：

1. **Task1**: NTP 服务器实现
2. **Task2**: 停等协议模拟
3. **Task3**: 滑动窗口机制模拟



## Task1: NTP 服务器

### 功能描述

实现一个简易的 NTP（网络时间协议）服务器，从命令行参数获取时间字符串，能够响应 Windows 系统的时间同步请求。

### 使用方法

1. **运行**：以管理员身份打开命令提示符，执行：
   ```cmd
   Task1.exe "2019-05-01 10:41:00"
   ```
2. **同步时间**：
   - 打开「控制面板」→「时钟和区域」→「日期和时间」→「Internet 时间」→「更改设置」
   - 在「服务器」输入框中填入 `localhost`
   - 点击「立即更新」

### 注意事项

- 需要管理员权限运行（绑定端口 123 需要权限）
- 修改系统时间可能影响依赖时间戳的程序

## Task2: 停等协议模拟

### 功能描述

使用线程模拟停等协议（Stop-and-Wait），包含：
- 发送方发送数据包
- 接收方返回确认信息（ACK）
- 随机丢包机制（30% 概率）
- 超时重传机制（2秒超时）



### 输出示例

```
Stop-and-Wait Protocol Simulation (Loss probability: 30%)
Sender: Sending packet 0
Sender: Packet 0 sent successfully
Receiver: Received packet 0
Receiver: ACK sent for packet 0
Sender: Received ACK for packet 0
...
```

## Task3: 滑动窗口机制模拟

### 功能描述

使用线程模拟滑动窗口协议（Sliding Window），包含：
- 发送方和接收方线程
- 窗口大小为 4
- 随机丢包机制（20% 概率）
- 监控线程每秒输出窗口状态



### 监控输出内容

每秒输出一次窗口状态：

```
=== Window Status ===
Sender:
  Sent & ACKed: 1
  Sent & UnACKed: 2
  Allowed & Not Sent: 1
  Not Allowed: 3
Receiver:
  ACKed & Delivered: 1
  Allowed to Receive: 3
  Not Allowed to Receive: 3
Window Sizes:
  Advertised Window: 4
  Available Window: 2
=====================
```
