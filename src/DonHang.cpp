#include "DonHang.h"
#include "CachTinhCuoc.h"

namespace {
    // Thời gian giao dự kiến theo dịch vụ, tính bằng phút.
    constexpr int PHUT_THUONG = 60;
    constexpr int PHUT_NHANH = 40;
    constexpr int PHUT_HOA_TOC = 20;
    constexpr int PHUT_CONG_KENH = 90;

    constexpr int PHU_PHI_NHANH = 10000;
    // Hỏa tốc cộng thêm vào cước nhanh, tổng phụ phí là 25.000 đồng.
    constexpr int THEM_HOA_TOC = 15000;
    constexpr int PHU_PHI_CONG_KENH = 30000;
}

KhachHang::KhachHang(const std::string& ten, const std::string& so)
    : hoTen(ten), dienThoai(so) {}

DonHang::DonHang(const ThongTinDon& duLieu) : thongTin(duLieu) {}

DonThuong::DonThuong(const ThongTinDon& duLieu) : DonHang(duLieu) {}

long long DonThuong::tinhCuoc(const CachTinhCuoc& cach) const {
    return cach.tinhCuocCoBan(*this);
}

int DonThuong::thoiGianDuKien() const {
    return PHUT_THUONG;
}

const char* DonThuong::tenDichVu() const { return "Thuong"; }

DonNhanh::DonNhanh(const ThongTinDon& duLieu) : DonThuong(duLieu) {}

long long DonNhanh::tinhCuoc(const CachTinhCuoc& cach) const {
    return DonThuong::tinhCuoc(cach) + PHU_PHI_NHANH;
}

int DonNhanh::thoiGianDuKien() const {
    return PHUT_NHANH;
}

const char* DonNhanh::tenDichVu() const { return "Nhanh"; }

DonHoaToc::DonHoaToc(const ThongTinDon& duLieu) : DonNhanh(duLieu) {}

long long DonHoaToc::tinhCuoc(const CachTinhCuoc& cach) const {
    return DonNhanh::tinhCuoc(cach) + THEM_HOA_TOC;
}

int DonHoaToc::thoiGianDuKien() const {
    return PHUT_HOA_TOC;
}

const char* DonHoaToc::tenDichVu() const { return "Hoa toc"; }

DonCongKenh::DonCongKenh(const ThongTinDon& duLieu) : DonHang(duLieu) {}

long long DonCongKenh::tinhCuoc(const CachTinhCuoc& cach) const {
    return cach.tinhCuocCoBan(*this) + PHU_PHI_CONG_KENH;
}

int DonCongKenh::thoiGianDuKien() const {
    return PHUT_CONG_KENH;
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

int DonHang::layMa() const { return thongTin.ma; }
int DonHang::layMaShipper() const { return maShipper; }
TrangThai DonHang::layTrangThai() const { return trangThai; }
double DonHang::layKhoiLuong() const { return thongTin.khoiLuongKg; }
double DonHang::layKhoangCach() const { return thongTin.khoangCachKm; }
bool DonHang::laDonCongKenh() const { return false; }

double DonHang::layTheTich() const {
    return thongTin.daiCm * thongTin.rongCm * thongTin.caoCm;
}

std::string KhachHang::thongTinHienThi() const {
    return hoTen + " (" + dienThoai + ")";
}
