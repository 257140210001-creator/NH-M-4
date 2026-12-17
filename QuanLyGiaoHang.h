#pragma once
#include "DonHang.h"
#include "CachTinhCuoc.h"
#include "Shipper.h"
#include <memory>
#include <vector>

class QuanLyGiaoHang {
private:
    std::vector<std::unique_ptr<DonHang>> danhSachDon;
    std::vector<std::unique_ptr<Shipper>> danhSachShipper;
    std::unique_ptr<CachTinhCuoc> cachTinhCuoc;

    void khoiTaoShipper();
    DonHang* timDon(int ma) const;
    const Shipper* timShipper(int ma) const;
    DonHang* nhapMaVaTimDon() const;
    void inThongKeShipper() const;
    void inThongKeDichVu() const;

public:
    QuanLyGiaoHang();
    void taoDon();
    void doiCachTinhCuoc();
    void phanCongShipper();
    void capNhatTrangThai();
    void traCuuDon() const;
    void thongKe() const;
};
