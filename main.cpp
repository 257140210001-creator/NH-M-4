// LÊ NGUYỄN HOÀI AN (nhóm trưởng) – Menu, nhập liệu và tích hợp.
// Hiển thị menu và điều phối các chức năng của chương trình.
#include "QuanLyGiaoHang.h"
#include "NhapLieu.h"
#include <iostream>

void inMenu() {
    std::cout << "\n===== NHOM 4 - GIAO HANG CHANG CUOI =====\n"
              << "1. Tao don\n"
              << "2. Chon cach tinh cuoc\n"
              << "3. Phan cong shipper\n"
              << "4. Cap nhat trang thai\n"
              << "5. Tra cuu don\n"
              << "6. Thong ke\n"
              << "0. Thoat\n";
}

int main() {
    QuanLyGiaoHang quanLy;
    while (true) {
        inMenu();
        int luaChon;
        if (!docSoNguyen("Lua chon: ", 0, 6, luaChon)) {
            if (!std::cin) {
                break;
            }
            continue;
        }

        switch (luaChon) {
            case 1: quanLy.taoDon(); break;
            case 2: quanLy.doiCachTinhCuoc(); break;
            case 3: quanLy.phanCongShipper(); break;
            case 4: quanLy.capNhatTrangThai(); break;
            case 5: quanLy.traCuuDon(); break;
            case 6: quanLy.thongKe(); break;
            case 0:
                std::cout << "Da thoat chuong trinh.\n";
                return 0;
        }
    }
    return 0;
}

