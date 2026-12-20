#include "CachTinhCuoc.h"
#include "DonHang.h"
#include "QuanLyGiaoHang.h"
#include "NhapLieu.h"
#include <cmath>
#include <iostream>

long long CuocTheoCanNang::tinhCuocCoBan(const DonHang& don) const {
    return std::llround(don.layKhoiLuong() * 6000);
}

const char* CuocTheoCanNang::ten() const {
    return "Theo can nang";
}

long long CuocTheoKhoangCach::tinhCuocCoBan(const DonHang& don) const {
    return std::llround(don.layKhoangCach() * 4000);
}

const char* CuocTheoKhoangCach::ten() const {
    return "Theo khoang cach";
}

long long CuocTheoTheTichQuyDoi::tinhCuocCoBan(const DonHang& don) const {
    double khoiLuongQuyDoi = don.layTheTich() / 5000.0;
    double khoiLuongTinhCuoc = don.layKhoiLuong();
    if (khoiLuongQuyDoi > khoiLuongTinhCuoc) {
        khoiLuongTinhCuoc = khoiLuongQuyDoi;
    }
    return std::llround(khoiLuongTinhCuoc * 6000);
}

const char* CuocTheoTheTichQuyDoi::ten() const {
    return "Theo khoi luong quy doi";
}

std::unique_ptr<CachTinhCuoc> chonCachTinhCuoc(int luaChon) {
    switch (luaChon) {
        case 1: return std::make_unique<CuocTheoCanNang>();
        case 2: return std::make_unique<CuocTheoKhoangCach>();
        case 3: return std::make_unique<CuocTheoTheTichQuyDoi>();
        default: return nullptr;
    }
}

// Đổi đối tượng Strategy; đơn đã bắt đầu giao giữ cước cũ.
void QuanLyGiaoHang::doiCachTinhCuoc() {
    std::cout << "Cach tinh hien tai: " << cachTinhCuoc->ten() << '\n';
    std::cout << "Chi ap dung cho don Moi. Don dang giao va da giao giu cuoc da chot.\n";
    int luaChon;
    std::cout << "1. Can nang  2. Khoang cach  3. Khoi luong quy doi\n";
    if (!docSoNguyen("Cach tinh cuoc: ", 1, 3, luaChon)) {
        return;
    }
    cachTinhCuoc = chonCachTinhCuoc(luaChon);
    std::cout << "Da chon: " << cachTinhCuoc->ten() << ".\n";
}
