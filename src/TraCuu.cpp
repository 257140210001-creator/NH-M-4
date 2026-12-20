#include "QuanLyGiaoHang.h"
#include "NhapLieu.h"
#include <ostream>
#include <iostream>
#include <limits>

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
       << "Nguoi gui: " << thongTin.nguoiGui.thongTinHienThi() << '\n'
       << "Nguoi nhan: " << thongTin.nguoiNhan.thongTinHienThi() << '\n'
       << "Khoi luong: " << layKhoiLuong() << " kg | Kich thuoc: "
       << thongTin.daiCm << " x " << thongTin.rongCm << " x "
       << thongTin.caoCm << " cm | Quang duong: " << layKhoangCach() << " km\n";
    if (maShipper == 0) {
        ra << "Shipper: chua phan cong\n";
    } else {
        ra << "Ma shipper: " << maShipper << '\n';
    }
    if (trangThai == TrangThai::Moi) {
        ra << "Cuoc tam tinh (" << cach.ten() << "): ";
    } else if (trangThai == TrangThai::Huy) {
        ra << "Cuoc don huy: ";
    } else {
        ra << "Cuoc da chot: ";
    }
    ra << cuocHienThi(cach) << " VND\n";
    if (trangThai == TrangThai::Moi || trangThai == TrangThai::DangGiao) {
        ra << "Thoi gian du kien: " << thoiGianDuKien() << " phut\n";
    }
}

// Tra cứu tuyến tính theo mã, dùng chung cho các chức năng.
DonHang* QuanLyGiaoHang::timDon(int ma) const {
    for (const auto& don : danhSachDon) {
        if (don->layMa() == ma) {
            return don.get();
        }
    }
    return nullptr;
}

DonHang* QuanLyGiaoHang::nhapMaVaTimDon() const {
    if (danhSachDon.empty()) {
        std::cout << "Chua co don hang.\n";
        return nullptr;
    }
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

void QuanLyGiaoHang::traCuuDon() const {
    const DonHang* don = nhapMaVaTimDon();
    if (don != nullptr) {
        don->in(std::cout, *cachTinhCuoc);
    }
}

void QuanLyGiaoHang::inThongKeDichVu() const {
    std::cout << "\nTHEO DICH VU\n";
    std::cout << "Doanh thu chi tinh tren cac don da giao.\n";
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
