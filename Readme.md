# IoT Project - OnlyYou

Đây là dự án IoT toàn diện bao gồm ứng dụng di động, dashboard web, backend server và firmware cho thiết bị ESP32. Hệ thống cho phép giám sát và điều khiển các thiết bị IoT từ xa.

## Cấu trúc Dự án

Dự án được tổ chức thành 4 thành phần chính:

| Thư mục | Thành phần | Công nghệ | Mô tả |
| :--- | :--- | :--- | :--- |
| **`app_new/`** | Mobile App | Flutter (Dart) | Ứng dụng người dùng để điều khiển thiết bị, kết nối BLE/Wi-Fi. |
| **`web/`** | IDashboard | ReactJS | Giao diện web quản trị, xem thống kê và biểu đồ. |
| **`backend_new/`** | Backend | Java (Spring Boot) | API Server, xử lý dữ liệu MQTT và quản lý hệ thống. |
| **`lab207/`** | Firmware | C (ESP-IDF) | Mã nguồn cho ESP32-C3, xử lý cảm biến và giao tiếp mạng. |

---

## Hướng dẫn Cài đặt & Chạy

### 1. Mobile App (Flutter)
Đảm bảo đã cài đặt Flutter SDK và giả lập hoặc thiết bị thật.

```bash
cd app
flutter pub get
flutter run
```

### 2. Web Dashboard (React)
Yêu cầu Node.js.

```bash
cd web
npm install
npm start
```
Ứng dụng sẽ chạy tại `http://localhost:3000`.

### 3. Backend (Spring Boot)
Yêu cầu Java Development Kit (JDK) 17+ và Maven.

```bash
cd backend
# Trên Windows
./mvnw.cmd spring-boot:run
# Trên Linux/Mac
./mvnw spring-boot:run
```
Server sẽ khởi động trên cổng mặc định (thường là 8080).

### 4. Firmware (ESP32)
Yêu cầu cài đặt khung làm việc ESP-IDF.

```bash
cd esp
idf.py set-target esp32c3
idf.py build
idf.py flash monitor
```

---

## Tính năng Chính

*   **Kết nối thông minh**: Provisioning thiết bị ESP32 qua BLE hoặc quét mã QR từ ứng dụng Mobile.
*   **Giám sát thời gian thực**: Theo dõi dữ liệu cảm biến (ví dụ: cảm biến dòng điện ACS712) liên tục.
*   **Thống kê trực quan**: Biểu đồ và báo cáo dữ liệu trên giao diện Web Dashboard.
*   **Điều khiển từ xa**: Bật/tắt và cấu hình thiết bị từ bất kỳ đâu.

## Công nghệ Sử dụng

*   **Frontend**: Flutter, ReactJS.
*   **Backend**: Spring Boot, Maven.
*   **IoT/Embedded**: ESP32-C3, ESP-IDF, MQTT.
