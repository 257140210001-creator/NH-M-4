# Nhóm 4 — Chủ đề 4: Giao hàng chặng cuối

Chương trình console C++17 mô phỏng tạo đơn, chọn cách tính cước, phân công shipper,
cập nhật trạng thái, tra cứu và thống kê. Dữ liệu tồn tại trong một lần chạy.

## Biên dịch và chạy

Chạy từ thư mục gốc của repo bằng g++ hỗ trợ C++17:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic src/*.cpp -o giaohang
./giaohang
```

Trên Windows, có thể dùng lệnh biên dịch dưới đây trong PowerShell,
sau đó chạy `./giaohang.exe`.

```powershell
g++ -std=c++17 src/main.cpp src/NhapLieu.cpp src/QuanLyGiaoHang.cpp src/DonHang.cpp src/CachTinhCuoc.cpp src/Shipper.cpp -o giaohang.exe
```

Nhập số 0 để thoát. Số thập phân nhập bằng dấu chấm. Chương trình có ba shipper mẫu.

## Phần việc

| Nhánh | Phụ trách | Nội dung PR vòng 1 |
|---|---|---|
| menu-nhap-lieu | Lê Nguyễn Hoài An | Menu, kiểm tra đầu vào và hướng dẫn chạy |
| don-hang | Nguyễn Thị Ngọc Hà | Tạo khách, các loại đơn, phụ phí, thời gian dự kiến và Factory |
| tinh-cuoc | Đỗ Hiền Linh | Ba công thức tính cước và đổi Strategy |
| shipper-trang-thai | Vũ Huyền Trang | Phân công, trạng thái, tra cứu và thống kê |

Các nhánh mở PR về main. Các tệp .cpp được thêm lần đầu trên nhánh phụ trách.
Lệnh biên dịch dùng cho bản đã ghép đủ bốn phần. Bản main dùng để báo cáo
cần chạy đủ sáu chức năng.

## Quy ước nghiệp vụ

- Có bốn loại đơn. Phụ phí theo thứ tự thường, nhanh, hỏa tốc, cồng kềnh là 0, 10.000, 25.000 và 30.000 đồng.
- Cước cơ bản tính 6.000 đ/kg thực, 4.000 đ/km hoặc 6.000 đ/kg quy đổi. Cách quy đổi dùng thể tích chia 5.000 và lấy số lớn hơn giữa kg quy đổi và kg thực.
- Xe máy nhận đơn nhẹ tối đa 15 kg và từ chối đơn cồng kềnh. Xe tải nhận đơn hợp lệ theo mô phỏng.
- Đơn chốt cước khi bắt đầu giao. Thu nhập shipper tính 10.000 đồng cho mỗi đơn đã giao.
