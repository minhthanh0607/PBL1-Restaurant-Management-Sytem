# 🍽️ Báo Cáo PBL1: Hệ Thống Quản Lý Nhà Hàng (C++)
**Đại học Bách Khoa - Đại học Đà Nẵng** **Học phần:** PBL1 - Lập Trình  
**Giảng viên hướng dẫn:** Thầy Nguyễn Duy Nhật Viễn

---

## 👥 1. Thành viên nhóm & Phân công nhiệm vụ (Nhóm 2 - Lớp 25VDT)

| Tên thành viên | Mã số sinh viên | Mức độ đóng góp (%) |
| :--- | :---: | :---: |
| **Võ Quang Bách** | 106250325 | 50% |
| **Nguyễn Minh Thành** | 106250375 | 50% |

---

## 🚀 2. Giới thiệu dự án
Đây là đồ án môn học PBL1, tập trung xây dựng một phần mềm quản lý nhà hàng chạy trên nền tảng Console bằng ngôn ngữ **C++**. 
Hệ thống áp dụng triệt để các đặc trưng của **Lập trình hướng đối tượng (OOP)** (Đóng gói, Kế thừa, Đa hình, Trừu tượng) để phân quyền người dùng và thao tác dữ liệu, kết hợp với kỹ thuật **Đọc/Ghi file (File I/O)** để lưu trữ thông tin không bị mất đi sau khi tắt chương trình.

---

## ✨ 3. Các chức năng chính

### 🔐 Hệ thống phân quyền & Tài khoản
* Đăng ký / Đăng nhập với 3 vai trò: **Quản lý**, **Nhân viên**, và **Khách hàng**.
* Tính năng bảo mật mã xác thực (`NV2026`/`QL2026`) khi đăng ký tài khoản Quản lý/Nhân viên.
* Khóa tài khoản tạm thời (10 giây) nếu nhập sai mật khẩu quá 3 lần.

### 🥩 Quản lý Thực đơn (Dành cho Quản lý)
* Thêm món ăn mới (Tự động cấp phát ID theo loại: Khai vị, Món chính, Tráng miệng).
* Xóa món ăn khỏi menu theo ID.
* Lưu và cập nhật thực đơn đồng bộ với file `ThucDon.txt`.

### 🪑 Vận hành & Quản lý Bàn ăn (Dành cho Nhân viên/Quản lý)
* **Xếp bàn tại chỗ:** Tự động lọc ra danh sách bàn trống và không bị vướng lịch đặt trước trong khung giờ khách dùng bữa.
* **Nhận lịch đặt bàn:** Kiểm tra logic chống trùng lịch thông minh. Hiển thị trực quan các khung giờ còn trống (từ 17h00 - 23h00) của từng bàn.
* **Hủy lịch / Cập nhật trạng thái:** Xử lý nhanh các thay đổi về trạng thái bàn (Trống/Có Khách/Bảo trì).
* **Cấu hình bàn ăn (Quản lý):** Thêm bàn, xóa bàn, chỉnh sửa sức chứa và đặt lại toàn bộ lịch đặt trong ngày.

### 💰 Gọi món & Xuất hóa đơn
* Khách hàng gọi món theo ID thực đơn.
* Tự động tính toán tổng tiền hóa đơn.
* **Xuất Bill:** Xuất hóa đơn ra file `.txt` chi tiết từng món, gom nhóm số lượng và tích hợp thông tin số tài khoản MB Bank để khách thanh toán.

---

## 🛠️ 4. Công nghệ sử dụng
* **Ngôn ngữ:** C++ (Standard C++11 trở lên).
* **Kỹ thuật cốt lõi:** Object-Oriented Programming (OOP), Vector (STL), File stream (`fstream`), Thuật toán sắp xếp (`sort`).
* **Môi trường phát triển IDE:** Visual Studio Code / Dev-C++.

---

## ▶️ 5. Video demo
* [Video Demo PBL1 - Bách - Thành](https://youtu.be/OxNiB6x7OWM?si=J-ZIYOAQMQMR2s0J)
