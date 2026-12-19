#include "QuanLyGiaoHang.h"
#include "NhapLieu.h"
#include <ostream>
#include <iostream>
#include <utility>


QuanLyGiaoHang::QuanLyGiaoHang() : cachTinhCuoc(chonCachTinhCuoc(1)) {
    khoiTaoShipper();
}

// Tạo đơn bằng Factory sau khi nhập đủ dữ liệu.
void QuanLyGiaoHang::taoDon() {
    int loai;
    std::cout << "1. Thuong  2. Nhanh  3. Hoa toc  4. Cong kenh\n";
    if (!docSoNguyen("Loai don: ", 1, 4, loai)) {
        return;
    }

    std::string tenGui, soGui, tenNhan, soNhan;
    if (!docChuoi("Ten nguoi gui: ", tenGui)
        || !docChuoi("Dien thoai nguoi gui: ", soGui)
        || !docChuoi("Ten nguoi nhan: ", tenNhan)
        || !docChuoi("Dien thoai nguoi nhan: ", soNhan)) {
        return;
    }

    double khoiLuong, dai, rong, cao, khoangCach;
    if (!docSoThuc("Khoi luong (kg): ", 0.01, 1000, khoiLuong)
        || !docSoThuc("Dai (cm): ", 0.01, 250, dai)
        || !docSoThuc("Rong (cm): ", 0.01, 250, rong)
        || !docSoThuc("Cao (cm): ", 0.01, 250, cao)
        || !docSoThuc("Khoang cach (km): ", 0.01, 1000, khoangCach)) {
        return;
    }

    // Mã đơn tăng từ 1. Chương trình không có chức năng xóa đơn.
    int ma = static_cast<int>(danhSachDon.size()) + 1;
    ThongTinDon duLieu{ma, KhachHang(tenGui, soGui), KhachHang(tenNhan, soNhan),
                       khoiLuong, dai, rong, cao, khoangCach};
    auto don = DonHangFactory::taoDon(loai, duLieu);
    if (!don) {
        std::cout << "Loi: khong tao duoc don.\n";
        return;
    }
    std::cout << "Dich vu: " << don->tenDichVu()
              << " | Du kien: " << don->thoiGianDuKien() << " phut\n";
    danhSachDon.push_back(std::move(don));
    std::cout << "Da tao don " << ma << ".\n";
}

