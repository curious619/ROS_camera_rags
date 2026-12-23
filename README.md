# ROS_camera_rags
走行中のロボットに搭載した Intel RealSense D435 から床に置かれた雑巾を認識・3Dマッピングし、SocketCAN 経由で別PCの自己位置を受信、送信を行い、STM32へ回収指令を送るためのコード

**1だけは絶対に読んどいて**

## １. インストールすべきもの（多分足りてる）
### ① ROS 2 パッケージ & 開発ライブラリ

```bash
sudo apt update
sudo apt install -y \
  ros-jazzy-realsense2-camera \
  ros-jazzy-realsense2-camera-msgs \
  ros-jazzy-rclcpp-components \
  ros-jazzy-tf2-ros \
  ros-jazzy-ros2-socketcan \
  ros-jazzy-can-msgs \
  ros-jazzy-rviz2 \
  libopencv-dev \
  libeigen3-dev \
  can-utils
```

### ② Intel OpenVINO C++ ランタイム・開発ライブラリ

```bash
wget -qO- https://apt.repos.intel.com/intel-gpg-keys/GPG-PUB-KEY-INTEL-SW-PRODUCTS.PUB | gpg --dearmor | sudo tee /usr/share/keyrings/intel-openvino-archive-keyring.gpg > /dev/null
echo "deb [signed-by=/usr/share/keyrings/intel-openvino-archive-keyring.gpg] https://apt.repos.intel.com/openvino ubuntu24 main" | sudo tee /etc/apt/sources.list.d/intel-openvino.list
sudo apt update
sudo apt install -y openvino
```

## 2. 起動・動作確認方法
現状モデルを８０種類全部認識するため他のものをすべて認識してしまうのでモデルができるまで実践待ってもらえると嬉しい。（一応椅子のバージョンもありますが...欲しかったら言ってください、そいつはしっかり動きます）
次のコミットまでには直します。
### ① 机上テスト起動（カメラ認識 ＋ 3DLIDAR
```bash
source ~/ROS2_camera_rags/install/setup.bash
ros2 launch robot_bringup vision_only.launch.py
```
### ② RViz2 で映像と3DLIDAR認識位置を見る
```bash
source ~/ROS2_camera_rags/install/setup.bash
rviz2 -d ~/ROS2_camera_NWS/install/robot_bringup/share/robot_bringup/rviz/debug.rviz
```

### ③ 処理時間とトピックの時間の確認（今ならカメラからの画像受信が11ms~15msが妥当
```bash
source ~/ROS2_camera_rags/install/setup.bash
ros2 topic echo /perception/detections --field infer_ms 
ros2 topic hz /perception/detections                      
ros2 topic echo /mapper/targets                          
```
