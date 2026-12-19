#include "QuanLyGiaoHang.h"
#include "NhapLieu.h"
#include <ostream>
#include <iostream>
#include <limits>
#include <utility>

KhachHang::KhachHang(const std::string& ten, const std::string& so)
    : hoTen(ten), dienThoai(so) {}

DonHang::DonHang(const ThongTinDon& duLieu) : thongTin(duLieu) {}

DonThuong::DonThuong(const ThongTinDon& duLieu) : DonHang(duLieu) {}

long long DonThuong::tinhCuoc(const CachTinhCuoc& cach) const {
    return cach.tinhCuocCoBan(*this);
}

int DonThuong::thoiGianDuKien() const {
    return 60;
}

const char* DonThuong::tenDichVu() const { return "Thuong"; }

DonNhanh::DonNhanh(const ThongTinDon& duLieu) : DonThuong(duLieu) {}

long long DonNhanh::tinhCuoc(const CachTinhCuoc& cach) const {
    return DonThuong::tinhCuoc(cach) + 10000;
}

int DonNhanh::thoiGianDuKien() const {
    return 40;
}

const char* DonNhanh::tenDichVu() const { return "Nhanh"; }

DonHoaToc::DonHoaToc(const ThongTinDon& duLieu) : DonNhanh(duLieu) {}

long long DonHoaToc::tinhCuoc(const CachTinhCuoc& cach) const {
    return DonNhanh::tinhCuoc(cach) + 15000;
}

int DonHoaToc::thoiGianDuKien() const {
    return 20;
}

const char* DonHoaToc::tenDichVu() const { return "Hoa toc"; }

DonCongKenh::DonCongKenh(const ThongTinDon& duLieu) : DonHang(duLieu) {}

long long DonCongKenh::tinhCuoc(const CachTinhCuoc& cach) const {
    return cach.tinhCuocCoBan(*this) + 30000;
}

int DonCongKenh::thoiGianDuKien() const {
    return 90;
}

const char* DonCongKenh::tenDichVu() const { return "Cong kenh"; }
bool DonCongKenh::laDonCongKenh() const { return true; }

// Chọn lớp cụ thể khi tạo. Các thao tác sau đó gọi hàm ảo qua DonHang.
std::unique_ptr<DonHang> DonHangFactory::taoDon(int loai, const ThongTinDon& duLieu) {
    switch (loai) {
        case 1: return std::make_unique<DonThuong>(duLieu);
        case 2: return std::make_unique<DonNhanh>(duLieu);
        case 3: return std::make_unique<DonHoaToc>(duLieu);
        case 4: return std::make_unique<DonCongKenh>(duLieu);
        default: return nullptr;
    }
}

// NGUYỄN THỊ NGỌC HÀ – Tạo đơn bằng Factory sau khi nhập đủ dữ liệu.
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

    if (danhSachDon.size() >= static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        std::cout << "Loi: da het ma don.\n";
        return;
    }
    // Mã đơn tăng từ 1. Chương trình không có chức năng xóa đơn.
    int ma = static_cast<int>(danhSachDon.size()) + 1;
    ThongTinDon duLieu{ma, KhachHang(tenGui, soGui), KhachHang(tenNhan, soNhan),
                       khoiLuong, dai, rong, cao, khoangCach};
    auto don = DonHangFactory::taoDon(loai, duLieu);
    danhSachDon.push_back(std::move(don));
    std::cout << "Da tao don " << ma << ".\n";
}

int DonHang::layMa() const { return thongTin.ma; }
int DonHang::layMaShipper() const { return maShipper; }
TrangThai DonHang::layTrangThai() const { return trangThai; }
double DonHang::layKhoiLuong() const { return thongTin.khoiLuongKg; }
double DonHang::layKhoangCach() const { return thongTin.khoangCachKm; }
bool DonHang::laDonCongKenh() const { return false; }

double DonHang::layTheTich() const {
    return thongTin.daiCm * thongTin.rongCm * thongTin.caoCm;
}

long long DonHang::cuocHienThi(const CachTinhCuoc& cach) const {
    if (trangThai == TrangThai::Moi) {
        return tinhCuoc(cach);
    }
    return cuocChot;
}

const char* tenTrangThai(TrangThai trangThai) {
    switch (trangThai) {
        case TrangThai::Moi: return "Moi";
        case TrangThai::DangGiao: return "DangGiao";
        case TrangThai::DaGiao: return "DaGiao";
        case TrangThai::Huy: return "Huy";
    }
    return "Khong xac dinh";
}

void DonHang::in(std::ostream& ra, const CachTinhCuoc& cach) const {
    ra << "Don " << layMa() << " | " << tenDichVu()
       << " | Trang thai: " << tenTrangThai(trangThai) << '\n'
       << "Nguoi gui: " << thongTin.nguoiGui << '\n'
       << "Nguoi nhan: " << thongTin.nguoiNhan << '\n'
       << "Khoi luong: " << layKhoiLuong() << " kg | Kich thuoc: "
       << thongTin.daiCm << " x " << thongTin.rongCm << " x "
       << thongTin.caoCm << " cm | Quang duong: " << layKhoangCach() << " km\n";
    if (maShipper == 0) {
        ra << "Shipper: chua phan cong\n";
    } else {
        ra << "Ma shipper: " << maShipper << '\n';
    }
    ra << "Cuoc: " << cuocHienThi(cach) << " VND\n";
    if (trangThai == TrangThai::Moi || trangThai == TrangThai::DangGiao) {
        ra << "Thoi gian du kien: " << thoiGianDuKien() << " phut\n";
    }
}

std::ostream& operator<<(std::ostream& ra, const KhachHang& khach) {
    ra << khach.hoTen << " (" << khach.dienThoai << ")";
    return ra;
}
