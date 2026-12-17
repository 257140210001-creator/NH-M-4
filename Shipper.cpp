#include "Shipper.h"
#include "DonHang.h"
#include "QuanLyGiaoHang.h"
#include "NhapLieu.h"
#include <iostream>
#include <limits>

Shipper::Shipper(int maShipper, const std::string& ten)
    : ma(maShipper), hoTen(ten) {}

int Shipper::layMa() const { return ma; }
const std::string& Shipper::layTen() const { return hoTen; }

ShipperXeMay::ShipperXeMay(int maShipper, const std::string& ten)
    : Shipper(maShipper, ten) {}

bool ShipperXeMay::coTheNhan(const DonHang& don) const {
    return !don.laDonCongKenh() && don.layKhoiLuong() <= 15;
}

const char* ShipperXeMay::loaiXe() const { return "Xe may"; }

ShipperXeTai::ShipperXeTai(int maShipper, const std::string& ten)
    : ShipperXeMay(maShipper, ten) {}

bool ShipperXeTai::coTheNhan(const DonHang&) const {
    // Trong mô phỏng, xe tải nhận mọi đơn đã qua kiểm tra dữ liệu.
    return true;
}

const char* ShipperXeTai::loaiXe() const { return "Xe tai"; }

void QuanLyGiaoHang::khoiTaoShipper() {
    // Dữ liệu mẫu để biểu diễn cả hai loại shipper từ menu đề bài.
    danhSachShipper.push_back(std::make_unique<ShipperXeMay>(1, "Minh"));
    danhSachShipper.push_back(std::make_unique<ShipperXeTai>(2, "Lan"));
    danhSachShipper.push_back(std::make_unique<ShipperXeMay>(3, "Huy"));
}

bool DonHang::ganShipper(int ma) {
    if (trangThai != TrangThai::Moi || ma <= 0) {
        return false;
    }
    maShipper = ma;
    return true;
}

bool DonHang::chuyenTrangThai(TrangThai moi, const CachTinhCuoc& cach) {
    if (trangThai == TrangThai::Moi && moi == TrangThai::DangGiao
        && maShipper != 0) {
        cuocChot = tinhCuoc(cach);
    } else if (moi == TrangThai::Huy
               && (trangThai == TrangThai::Moi || trangThai == TrangThai::DangGiao)) {
        cuocChot = 0;
    } else if (!(trangThai == TrangThai::DangGiao && moi == TrangThai::DaGiao)) {
        return false;
    }

    trangThai = moi;
    return true;
}

DonHang* QuanLyGiaoHang::timDon(int ma) const {
    for (const auto& don : danhSachDon) {
        if (don->layMa() == ma) {
            return don.get();
        }
    }
    return nullptr;
}

const Shipper* QuanLyGiaoHang::timShipper(int ma) const {
    for (const auto& shipper : danhSachShipper) {
        if (shipper->layMa() == ma) {
            return shipper.get();
        }
    }
    return nullptr;
}

DonHang* QuanLyGiaoHang::nhapMaVaTimDon() const {
    int maDon;
    if (!docSoNguyen("Ma don: ", 1, std::numeric_limits<int>::max(), maDon)) {
        return nullptr;
    }
    DonHang* don = timDon(maDon);
    if (don == nullptr) {
        std::cout << "Loi: khong tim thay don.\n";
    }
    return don;
}

void QuanLyGiaoHang::phanCongShipper() {
    DonHang* don = nhapMaVaTimDon();
    if (don == nullptr) {
        return;
    }
    if (don->layTrangThai() != TrangThai::Moi) {
        std::cout << "Loi: chi phan cong don Moi.\n";
        return;
    }

    for (const auto& shipper : danhSachShipper) {
        std::cout << shipper->layMa() << ". " << shipper->layTen()
                  << " (" << shipper->loaiXe() << ")\n";
    }
    int ma;
    if (!docSoNguyen("Ma shipper: ", 1, std::numeric_limits<int>::max(), ma)) {
        return;
    }
    const Shipper* shipper = timShipper(ma);
    if (shipper == nullptr) {
        std::cout << "Loi: khong tim thay shipper.\n";
        return;
    }
    if (!shipper->coTheNhan(*don)) {
        std::cout << "Loi: shipper khong phu hop voi don nay.\n";
        return;
    }
    if (don->ganShipper(ma)) {
        std::cout << "Da phan cong shipper " << shipper->layTen() << ".\n";
    }
}

void QuanLyGiaoHang::capNhatTrangThai() {
    DonHang* don = nhapMaVaTimDon();
    if (don == nullptr) {
        return;
    }
    int luaChon;
    std::cout << "1. Moi  2. DangGiao  3. DaGiao  4. Huy\n";
    if (!docSoNguyen("Trang thai moi: ", 1, 4, luaChon)) {
        return;
    }
    TrangThai trangThaiMoi = static_cast<TrangThai>(luaChon);
    if (!don->chuyenTrangThai(trangThaiMoi, *cachTinhCuoc)) {
        std::cout << "Loi: chuyen trang thai khong hop le. "
                  << "Don Moi can co shipper truoc khi bat dau giao.\n";
        return;
    }
    std::cout << "Da cap nhat trang thai.\n";
}

void QuanLyGiaoHang::traCuuDon() const {
    const DonHang* don = nhapMaVaTimDon();
    if (don != nullptr) {
        don->in(std::cout, *cachTinhCuoc);
    }
}

void QuanLyGiaoHang::inThongKeShipper() const {
    std::cout << "\nTHEO SHIPPER (THU NHAP TU DON DA GIAO)\n";
    for (const auto& shipper : danhSachShipper) {
        int soDonDaGiao = 0;
        for (const auto& don : danhSachDon) {
            if (don->layMaShipper() == shipper->layMa()
                && don->layTrangThai() == TrangThai::DaGiao) {
                ++soDonDaGiao;
            }
        }
        // Mỗi đơn đã giao mang lại 10.000 đồng cho shipper.
        long long thuNhap = soDonDaGiao * 10000LL;
        std::cout << shipper->layTen() << " (" << shipper->loaiXe() << "): "
                  << soDonDaGiao << " don da giao, " << thuNhap << " VND\n";
    }
}

void QuanLyGiaoHang::inThongKeDichVu() const {
    std::cout << "\nTHEO DICH VU\n";
    const std::string cacDichVu[] = {"Thuong", "Nhanh", "Hoa toc", "Cong kenh"};
    for (const auto& dichVu : cacDichVu) {
        int tongSoDon = 0;
        int soDonDaGiao = 0;
        long long doanhThu = 0;
        for (const auto& don : danhSachDon) {
            if (dichVu == don->tenDichVu()) {
                ++tongSoDon;
                if (don->layTrangThai() == TrangThai::DaGiao) {
                    ++soDonDaGiao;
                    doanhThu += don->cuocHienThi(*cachTinhCuoc);
                }
            }
        }
        std::cout << dichVu << ": " << tongSoDon << " don, "
                  << soDonDaGiao << " don da giao, " << doanhThu << " VND\n";
    }
}

void QuanLyGiaoHang::thongKe() const {
    inThongKeShipper();
    inThongKeDichVu();
}
