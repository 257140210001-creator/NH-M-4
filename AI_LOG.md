# Nhật ký sử dụng AI

**Học phần:** Lập trình hướng đối tượng (INF211)  
**Bài tập lớn A3:** Nhóm 4 – Chủ đề 4: Giao hàng chặng cuối  
**Công cụ sử dụng:** ChatGPT  
**Thời gian:** Tháng 12/2026

## 1. Nội dung sử dụng AI

Bảng dưới đây tổng hợp những nội dung trao đổi tiêu biểu liên quan đến bài tập lớn, tập trung vào phân tích yêu cầu, phân công, học tập kiến thức C++, kiểm tra mã nguồn và kiểm thử chương trình. Các câu hỏi được tóm tắt từ quá trình trao đổi.

| Nội dung | Câu hỏi hoặc yêu cầu hỗ trợ | Kết quả sử dụng | Điều chỉnh hoặc lưu ý |
| --- | --- | --- | --- |
| Phân tích và phân công | Cần chia các chức năng của chương trình cho bốn thành viên như thế nào? | Tham khảo cách phân chia lớp, chức năng và nhiệm vụ trên các nhánh GitHub. | Điều chỉnh theo khối lượng công việc và sự thống nhất của nhóm; trưởng nhóm duyệt Pull Request. |
| Kiến thức hướng đối tượng | Phân biệt kế thừa public, protected, private; hàm ảo, hàm ảo thuần túy và override là gì? | Hiểu cách kiểm soát truy cập, ghi đè phương thức và thực hiện đa hình. | Đối chiếu với kiến thức học phần và cây lớp DonHang, Shipper trong chương trình. |
| Con trỏ và tham chiếu | Vì sao sao chép con trỏ vẫn có thể sửa đối tượng gốc? const và unique_ptr có tác dụng gì? | Hiểu cách truyền tham số, sử dụng con trỏ cơ sở và quản lý đối tượng bằng unique_ptr. | Giữ unique_ptr thay vì chuyển sang quản lý cấp phát và giải phóng thủ công. |
| Tổ chức mã nguồn | Vì sao tách tệp .h và .cpp? pragma once, khai báo trước lớp và phương thức static có ý nghĩa gì? | Hiểu cách khai báo, định nghĩa và liên kết các tệp; giải thích cách gọi DonHangFactory::taoDon(). | Giữ cấu trúc file phù hợp với trách nhiệm của từng lớp và từng chức năng. |
| Đọc hiểu và rà soát mã | Vì sao QuanLyGiaoHang được khai báo ngoài vòng while? Các hàm nhập liệu trả bool và nhận tham chiếu để làm gì? | Hiểu cách duy trì dữ liệu giữa các lượt chọn menu, kiểm tra đầu vào và trả kết quả qua tham chiếu. AI cũng hỗ trợ đề xuất, soạn thảo và chỉnh sửa mã để triển khai các chức năng. | Ưu tiên cách viết dễ đọc; bỏ nạp chồng toán tử in tự định nghĩa và kiểm tra giới hạn khi sinh mã đơn không cần thiết trong phạm vi hiện tại. |
| Kiểm tra nghiệp vụ | Đổi cách tính cước có ảnh hưởng đến đơn đã giao không? Khi nào được phân công và chuyển trạng thái? | Làm rõ cước tạm tính, cước đã chốt, cước đơn hủy và điều kiện chuyển trạng thái. | Các mức giá, thời gian dự kiến và dữ liệu shipper được xác định là giả định mô phỏng của bài tập. |
| Kiểm tra và chạy chương trình | Cần biên dịch những tệp nào? Vì sao gặp lỗi include hoặc trùng tệp khi tích hợp? | Tham khảo cách biên dịch C++17, nhận diện lỗi đường dẫn và kiểm tra mã nguồn tích hợp. | Kiểm tra lại cấu trúc thư mục, phiên bản mã và kết quả chạy thực tế. |
| Kiểm thử | Cần kiểm tra những trường hợp bình thường, trường hợp biên và lỗi nhập nào? | Tham khảo ca kiểm thử, kiểm tra đầu ra của chương trình và tổng hợp kết quả. | Đối chiếu kết quả thực thi với yêu cầu đề bài; chạy lại khi mã nguồn thay đổi. |
| Chuẩn bị báo cáo | Cần trình bày cấu trúc lớp, kết quả kiểm thử và hướng dẫn chạy như thế nào? | Hỗ trợ lập dàn ý, soạn thảo và rà soát tài liệu Word, slide và README. | Đối chiếu tài liệu với mã nguồn, đề cương báo cáo và minh chứng thực tế trước khi nộp. |

## 2. Nguyên tắc sử dụng AI

- Sử dụng AI để hỗ trợ phân tích, học tập, giải đáp thắc mắc, triển khai và kiểm tra chương trình.
- Đối chiếu nội dung AI đưa ra với kiến thức đã học, yêu cầu đề bài và kết quả chạy thực tế.
- Lựa chọn giải pháp phù hợp với phạm vi bài tập, không bổ sung chức năng không cần thiết.
- Các thành viên cần đọc hiểu phần mã mình sử dụng và có khả năng giải thích khi báo cáo.
- Việc commit, gửi Pull Request và tích hợp mã nguồn thực hiện theo quy trình quản lý của nhóm.

Kho mã nguồn: https://github.com/257140210001-creator/NH-M-4
