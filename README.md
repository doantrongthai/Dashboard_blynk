# Hướng dẫn truy cập Dashboard Blynk — Hệ thống IoT Giám sát Lớp học

## 1. Dashboard này dùng để làm gì

Theo dõi real-time và điều khiển từ xa:

| Pin | Tên | Ý nghĩa |
|---|---|---|
| V0 | Nhiet Do | Nhiệt độ (°C) |
| V1 | Do Am | Độ ẩm (%) |
| V2 | Anh Sang | Ánh sáng (lux) |
| V3 | Cong Suat | Công suất tức thời (W) |
| V4 | Dien Nang | Điện năng tích lũy (kWh) |
| V5 | Relay Quat 1 | Bật/tắt quạt 1 |
| V6 | Relay Quat 2 | Bật/tắt quạt 2 |
| V7 | Relay Den 1 | Bật/tắt đèn 1 |
| V8 | Relay Den 2 | Bật/tắt đèn 2 |

## 2. Cách truy cập (chủ dự án — có tài khoản Blynk)

**Trên máy tính (Web Dashboard):**
1. Vào **blynk.cloud**
2. Đăng nhập bằng tài khoản Blynk đã tạo dashboard
3. Vào mục **Web Dashboard** (menu bên trái) → xem/điều khiển trực tiếp

**Trên điện thoại (App Blynk):**
1. Tải app **Blynk IoT** (App Store / Google Play)
2. Đăng nhập cùng tài khoản đã dùng trên web
3. Chọn thiết bị (Device) tương ứng → xem/điều khiển

## 3. Cách chia sẻ cho người khác xem (giáo viên, giám khảo, thành viên nhóm)

Blynk hiện **không hỗ trợ link xem công khai không cần tài khoản**. Người xem bắt buộc phải có tài khoản Blynk (tạo miễn phí, chỉ cần email, mất ~30 giây).

Các bước mời:
1. Mở **Web Dashboard** → menu (dấu 3 chấm góc trên) → **Manage Access**
2. Nhập **email** người cần xem
3. Chọn quyền **View only** (chỉ xem số liệu, không sửa được widget/cấu hình)
4. Gửi lời mời

Người được mời sẽ nhận email → bấm link → tạo tài khoản (nếu chưa có) → đăng nhập → thấy ngay dashboard, số liệu cập nhật real-time.

## 4. Lưu ý khi dùng

- Dashboard chỉ hiển thị dữ liệu **khi ESP32 đang bật và kết nối WiFi thành công**. Nếu ESP32 mất mạng/tắt nguồn, dashboard sẽ hiện trạng thái thiết bị **Offline** và số liệu dừng cập nhật.
- Nút bật/tắt quạt/đèn trên dashboard chỉ tác động được khi thiết bị đang **Online**.
- Không chia sẻ **Auth Token** (trong file code `.ino`) cho người ngoài — ai có token này có thể giả mạo thiết bị gửi dữ liệu lên dashboard.
