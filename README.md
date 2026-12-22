# Bài tập lớn A3 – Nhóm 4: Giao hàng chặng cuối

- Học phần: Lập trình hướng đối tượng (INF211).
- Trường Đại học Sư phạm Hà Nội 2 – Viện Công nghệ thông tin.
- Ngôn ngữ: C++17.
- Kho mã nguồn: https://github.com/257140210001-creator/NH-M-4

## 1. Giới thiệu

Chương trình mô phỏng việc tiếp nhận đơn hàng, tính cước, phân công shipper, cập nhật trạng thái giao hàng, tra cứu và thống kê. Chương trình sử dụng giao diện dòng lệnh và vận dụng đóng gói, kế thừa, đa hình, mẫu thiết kế Strategy và Factory.

## 2. Hướng dẫn biên dịch và chạy

### Trên GitHub Codespaces (hoặc Linux có g++)

1. Mở kho mã nguồn, chọn nhánh `main`.
2. Chọn **Code → Codespaces** và mở hoặc tạo Codespace từ nhánh main.
3. Mở Terminal tại thư mục chứa `main.cpp` và thư mục `src`.
4. Biên dịch:

```bash
g++ -std=c++17 -I. -Isrc *.cpp src/*.cpp -o nhom4
```

5. Chạy chương trình:

```bash
./nhom4
```

### Trên Windows (VS Code và PowerShell)

Cần cài trình biên dịch g++ hỗ trợ C++17 và thêm vào PATH. Mở toàn bộ thư mục dự án. Thực hiện:

```powershell
g++ -std=c++17 -I. -Isrc (Get-ChildItem -File -Filter *.cpp).FullName (Get-ChildItem -Path src -File -Filter *.cpp).FullName -o nhom4.exe
.\nhom4.exe
```

Sau khi sửa mã nguồn, biên dịch lại rồi chạy. Không cần cơ sở dữ liệu hay thư viện ngoài thư viện chuẩn C++.

## 3. Menu chương trình

| Lựa chọn | Chức năng |
| --- | --- |
| 1 | Tạo đơn hàng: nhập loại dịch vụ, thông tin người gửi, người nhận, khối lượng, kích thước và khoảng cách. |
| 2 | Chọn cách tính cước đang áp dụng cho các đơn mới. |
| 3 | Phân công shipper theo mã đơn và mã shipper. |
| 4 | Cập nhật trạng thái đơn hàng. |
| 5 | Tra cứu thông tin và cước theo mã đơn. |
| 6 | Thống kê thu nhập shipper và doanh thu theo loại dịch vụ. |
| 0 | Thoát chương trình. |

Khi nhập số thập phân, sử dụng dấu chấm (ví dụ: 2.5). Khi dữ liệu không hợp lệ, chương trình báo lỗi và trở về menu; chọn lại chức năng để thực hiện tiếp.

## 4. Ví dụ chạy thử

Mở một phiên chạy mới, chọn mục 1 rồi nhập:

| Trường | Giá trị mẫu |
| --- | --- |
| Loại đơn | 1 (Thường) |
| Tên người gửi | An |
| Điện thoại người gửi | 0900000001 |
| Tên người nhận | Linh |
| Điện thoại người nhận | 0900000002 |
| Khối lượng | 2 kg |
| Dài | 50 cm |
| Rộng | 30 cm |
| Cao | 20 cm |
| Khoảng cách | 5 km |

Mỗi giá trị nhập trên một dòng. Chương trình tạo đơn mã 1, thời gian dự kiến 60 phút. Mặc định tính cước theo cân nặng.

| Thao tác tiếp theo | Giá trị cần nhập lần lượt (mỗi số một dòng) | Kết quả mong đợi |
| --- | --- | --- |
| Tra cứu đơn | 5, 1 | Cước tạm tính 12.000 đồng. |
| Phân công | 3, 1, 1 | Phân công Minh (xe máy). |
| Bắt đầu giao | 4, 1, 2 | Chuyển sang Đang giao, chốt cước 12.000 đồng. |
| Hoàn thành giao | 4, 1, 3 | Chuyển sang Đã giao. |
| Thống kê | 6 | Minh có 1 đơn đã giao, thu nhập 10.000 đồng; dịch vụ Thường có doanh thu 12.000 đồng. |
| Thoát | 0 | Kết thúc chương trình. |

Có thể chọn mục 2 trước khi bắt đầu giao để thử các cách tính cước khác; khi đó kết quả tiền cước sẽ thay đổi.

## 5. Quy tắc nghiệp vụ và giả định mô phỏng

### Tính cước

| Cách tính | Cước cơ bản |
| --- | --- |
| Theo cân nặng (mặc định) | 6.000 × khối lượng thực (kg) |
| Theo khoảng cách | 4.000 × khoảng cách (km) |
| Theo khối lượng quy đổi | 6.000 × max(khối lượng thực, dài × rộng × cao / 5.000) |

Kích thước tính bằng cm; cước cơ bản được làm tròn đến đồng. Tổng cước bằng cước cơ bản cộng phụ phí dịch vụ.

| Dịch vụ | Phụ phí | Thời gian dự kiến |
| --- | ---: | ---: |
| Thường | 0 đồng | 60 phút |
| Nhanh | 10.000 đồng | 40 phút |
| Hỏa tốc | 25.000 đồng | 20 phút |
| Cồng kềnh | 30.000 đồng | 90 phút |

Các mức giá, thời gian dự kiến và hệ số quy đổi là giả định nghiệp vụ dùng cho mô phỏng, không phải báo giá hay thời gian giao hàng thực tế.

### Phân công và trạng thái

Danh sách shipper mẫu được tạo khi khởi động:

| Mã | Tên | Phương tiện |
| --- | --- | --- |
| 1 | Minh | Xe máy |
| 2 | Lan | Xe tải |
| 3 | Huy | Xe máy |

- Xe máy nhận đơn không cồng kềnh với khối lượng không quá 15 kg.
- Xe tải nhận mọi đơn có dữ liệu hợp lệ trong phạm vi mô phỏng.
- Chỉ phân công hoặc đổi shipper khi đơn còn Mới.
- Luồng giao thành công: Mới → Đang giao → Đã giao. Phải phân công shipper trước khi chuyển sang Đang giao.
- Có thể hủy đơn khi Mới hoặc Đang giao. Không chuyển ngược trạng thái và không hủy đơn đã giao.
- Đơn Mới có cước tạm tính theo cách tính hiện tại. Cước được chốt khi bắt đầu giao; đổi cách tính sau đó không ảnh hưởng đến đơn Đang giao hoặc Đã giao. Cước đơn Hủy bằng 0.
- Doanh thu và thu nhập shipper chỉ ghi nhận từ đơn Đã giao; thu nhập giả định là 10.000 đồng/đơn.

### Phạm vi dữ liệu

Khối lượng từ 0,01 đến 1.000 kg; từng kích thước từ 0,01 đến 250 cm; khoảng cách từ 0,01 đến 1.000 km. Tên và điện thoại không được bỏ trống. Điện thoại chưa được kiểm tra định dạng chuyên biệt.

Dữ liệu đơn hàng chỉ tồn tại trong bộ nhớ trong phiên chạy. Khi thoát, dữ liệu không được lưu lại. Chương trình không dùng cơ sở dữ liệu, GPS, kết nối API hoặc chức năng quản lý shipper động.

## 6. Cấu trúc mã nguồn

```text
NH-M-4/
├── main.cpp
├── NhapLieu.h
├── NhapLieu.cpp
├── QuanLyGiaoHang.h
├── QuanLyGiaoHang.cpp
├── Shipper.h
├── Shipper.cpp
├── src/
│   ├── DonHang.h
│   ├── DonHang.cpp
│   ├── CachTinhCuoc.h
│   ├── CachTinhCuoc.cpp
│   └── TraCuu.cpp
├── README.md
└── AI_LOG.md
```

| Tệp | Trách nhiệm |
| --- | --- |
| main.cpp | Menu và điều khiển chương trình. |
| NhapLieu.h/.cpp | Các hàm nhập và kiểm tra dữ liệu. |
| QuanLyGiaoHang.h/.cpp | Khai báo lớp quản lý, khởi tạo và tạo đơn. |
| Shipper.h/.cpp | Cây lớp shipper, phân công, trạng thái và thống kê thu nhập. |
| src/DonHang.h/.cpp | Dữ liệu khách hàng và đơn hàng, cây kế thừa, Factory, phụ phí và thời gian dự kiến. |
| src/CachTinhCuoc.h/.cpp | Ba Strategy tính cước và lựa chọn cách tính. |
| src/TraCuu.cpp | Tìm đơn, hiển thị cước, tra cứu và thống kê doanh thu theo dịch vụ. |

## 7. Thành viên và phân công

| Thành viên | Mã sinh viên | Phụ trách sau điều chỉnh phân công |
| --- | --- | --- |
| Lê Nguyễn Hoài An (nhóm trưởng) | 257140210001 | Menu, nhập liệu, tạo đơn, tích hợp và duyệt Pull Request. |
| Nguyễn Thị Ngọc Hà | 257140210036 | Khách hàng, các lớp đơn hàng, Factory, phụ phí và thời gian dự kiến. |
| Đỗ Hiền Linh | 237140210086 | Các cách tính cước, đổi cách tính, tra cứu, hiển thị cước và thống kê theo dịch vụ. |
| Vũ Huyền Trang | 257140210116 | Các lớp shipper, phân công, cập nhật trạng thái và thống kê thu nhập. |

Thành viên làm việc trên nhánh cá nhân, commit, push và gửi Pull Request; nhóm trưởng kiểm tra và tích hợp vào main.

## 8. Kiểm thử và sử dụng AI

Các ca kiểm thử và kết quả được trình bày trong Chương 4 của báo cáo. Nhật ký công cụ AI, yêu cầu hỗ trợ, nội dung sử dụng và các điều chỉnh được ghi trong [AI_LOG.md](AI_LOG.md).
