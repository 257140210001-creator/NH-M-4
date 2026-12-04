Chủ đề 4: Giao hàng chặng cuối 
Mô tả bài toán: Công ty giao hàng nhận đơn thường, đơn nhanh, đơn hỏa tốc và đơn cồng kềnh. Mỗi đơn có người gửi, người nhận, khối 
lượng, kích thước, khoảng cách và trạng thái (Moi, DangGiao, DaGiao, Huy). Cước tính theo một trong các cách: theo cân nặng, theo 
khoảng cách vận chuyển (km), hoặc theo thể tích quy đổi (lấy giá trị lớn hơn). Shipper đi xe máy chỉ nhận đơn nhẹ; shipper xe tải nhận 
đơn cồng kềnh. Hệ thống phân công, theo dõi trạng thái và thống kê thu nhập shipper. 
Yêu cầu khai báo lớp: - - - 
DonHang (TT) → DonThuong → DonNhanh → DonHoaToc; nhánh DonCongKenh. 
Shipper (TT) → ShipperXeMay → ShipperXeTai. 
CachTinhCuoc (TT) (Strategy); enum class TrangThai; KhachHang, QuanLyGiaoHang, DonHangFactory. 
Kế thừa và đa hình: tinhCuoc(), thoiGianDuKien() ảo. Shipper::coTheNhan(const DonHang&) ảo. 
Chương trình phải có menu dạng lặp lại cho đến khi người dùng chọn thoát: - 
Hiển thị danh sách đánh số, người dùng nhập số để chọn; có mục 0. Thoát. - - - 
Kiểm tra dữ liệu nhập: nhập chữ vào chỗ số, nhập ngoài phạm vi, nhập rỗng đều không làm chương trình dừng hoặc lặp vô hạn 
(dùng cin.fail(), cin.clear(), cin.ignore() hoặc đọc dòng bằng getline rồi chuyển đổi). 
Mỗi lựa chọn được tách thành một hàm riêng; không viết toàn bộ logic trong main. 
Lỗi nghiệp vụ được báo bằng thông điệp rõ ràng; chương trình quay lại menu. 
Menu chức năng: Tạo đơn; Chọn cách tính cước; Phân công shipper; Cập nhật trạng thái; Tra cứu đơn; Thống kê theo shipper và theo 
loại dịch vụ. 
Lưu ý: Chuyển trạng thái phải hợp lệ (không từ DaGiao về Moi); kiểm tra tại một hàm duy nhất.
