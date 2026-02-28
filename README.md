# Mediapipe-hand-gesture (基于 ROS 的 MediaPipe 手势识别)

本项目是一个基于 ROS (Robot Operating System) 和 Google MediaPipe 的实时手势识别节点。
它通过订阅 USB 摄像头的图像话题，利用 MediaPipe 提取手部 21 个关键点，通过计算手指关节的二维向量角度来进行手势分类。

在特定手势（如握拳 "right"）下，节点会实时发布掌根（Wrist / mark00）的 3D 坐标位置，可用于机械臂抓取、人机交互等下游任务。

## ✨ 功能特点

- **实时手势识别**：基于二维向量角度算法，支持多种常见手势的识别。
- **ROS 话题通信**：标准 ROS 节点化设计，完美接入现有的机器人系统。
- **坐标提取与发布**：当识别到特定指令手势时，自动提取并发布关键点空间坐标 (x, y, z)。
- **可视化输出**：实时渲染 MediaPipe 骨架并打上识别结果标签，通过 OpenCV 和 ROS Image 话题双向输出。

## 🖐️ 支持识别的手势

目前支持识别以下手势（基于手指弯曲角度判定）：
- `one` / `two` / `three` / `four` / `five` / `six` (数字 1-6)
- `Good` (点赞/大拇指)
- `F**K` (中指)
- `right` (全部弯曲/握拳状态)

> **注意**：当检测到 `right` (握拳) 手势时，程序会触发 `mark00point` 话题，发布掌根 (landmark[0]) 的坐标。

## 🛠️ 环境依赖

在运行此节点之前，请确保你的环境中安装了以下依赖：

- **ROS** (推荐 Noetic 版本，支持 Python3)
- **Python 3.x**
- **MediaPipe**: `pip install mediapipe`
- **OpenCV**: `pip install opencv-python`
- **ROS 包依赖**: `rospy`, `cv_bridge`, `sensor_msgs`, `geometry_msgs`

## 📡 ROS 节点信息

### 节点名称
`pose`

### 订阅话题 (Subscribed Topics)
- `/usb_cam/image_raw` ([sensor_msgs/Image]): 原始摄像头图像输入。需要配合 `usb_cam` 等相机节点使用。

### 发布话题 (Published Topics)
- `hands` ([sensor_msgs/Image]): 叠加了 MediaPipe 骨架和识别文字的渲染后图像。
- `mark00point` ([geometry_msgs/Point]): 当识别到 `right` 握拳手势时，发布的手腕基准点 (mark00) 的 x, y, z 坐标。

## 🚀 运行方法

1. **启动 ROS Master**
   ```bash
   roscore
   ```

2. **启动摄像头节点** (以 usb_cam 为例)
   ```bash
   roslaunch mediapipe_ros rgb_camera.launch
   ```

3. **运行本脚本**
   确保赋予脚本可执行权限，然后运行：
   ```bash
   chmod +x my_hands_gesture.py
   python3 my_hands_gesture.py
   ```

## 或直接
**启动 launch**
   ```bash
   roslaunch mediapipe_ros my_hands_gesture.launch
   ```

## 📜 参考

- 手势角度分类算法部分参考博客：[CSDN 博客链接](https://blog.csdn.net/weixin_45930948/article/details/115444916)


### 额外的小功能-控制指令转换节点 (`joypub_node.py`)
- **节点名**: `joypub`
- **功能**: 订阅手腕坐标，以画面中心 (0.5, 0.5) 为基准原点，设定死区(0.02)。根据手掌在画面中的上下左右偏移量，将相对运动趋势映射为 `sensor_msgs/Joy` 的轴(Axes)信号，实现类似物理摇杆的连续控制。
- **映射规则**:
  - 横向偏移 (Delta X) 控制 `axes[4]` (输出 1 或 -1)
  - 纵向偏移 (Delta Y) 控制 `axes[5]` (输出 1 或 -1)
- **订阅话题**: `mark00point` (`geometry_msgs/Point`)
- **发布话题**: `joy` (`sensor_msgs/Joy`)

## 🚀 运行方法

1. **启动 launch**
   ```bash
   roslaunch mediapipe_ros hand_joy.launch
   ```
