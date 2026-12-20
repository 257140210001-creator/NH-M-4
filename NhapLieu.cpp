#include "NhapLieu.h"
#include <cmath>
#include <iostream>
#include <sstream>

bool docSoNguyen(const char* loiNhac, int min, int max, int& giaTri) {
    std::cout << loiNhac;
    std::string dong;
    if (!std::getline(std::cin, dong)) {
        return false;
    }
    std::istringstream duLieu(dong);
    int so;
    char kyTuDu;
    if (!(duLieu >> so)) {
        std::cout << "Loi: can nhap mot so hop le.\n";
        return false;
    }
    if (duLieu >> kyTuDu) {
        std::cout << "Loi: co ky tu thua sau so.\n";
        return false;
    }
    if (so < min || so > max) {
        std::cout << "Loi: nhap so nguyen tu " << min << " den " << max << ".\n";
        return false;
    }
    giaTri = so;
    return true;
}

bool docSoThuc(const char* loiNhac, double min, double max, double& giaTri) {
    std::cout << loiNhac;
    std::string dong;
    if (!std::getline(std::cin, dong)) {
        return false;
    }
    std::istringstream duLieu(dong);
    double so;
    char kyTuDu;
    if (!(duLieu >> so)) {
        std::cout << "Loi: can nhap mot so hop le.\n";
        return false;
    }
    if (duLieu >> kyTuDu) {
        std::cout << "Loi: co ky tu thua sau so.\n";
        return false;
    }
    if (!std::isfinite(so) || so < min || so > max) {
        std::cout << "Loi: nhap so tu " << min << " den " << max << ".\n";
        return false;
    }
    giaTri = so;
    return true;
}

bool docChuoi(const char* loiNhac, std::string& giaTri) {
    std::cout << loiNhac;
    std::string dong;
    if (!std::getline(std::cin, dong)) {
        return false;
    }
    const std::string khoangTrang = " \t\r\v\f";
    std::size_t dau = dong.find_first_not_of(khoangTrang);
    if (dau == std::string::npos) {
        std::cout << "Loi: khong duoc bo trong.\n";
        return false;
    }
    std::size_t cuoi = dong.find_last_not_of(khoangTrang);
    giaTri = dong.substr(dau, cuoi - dau + 1);
    return true;
}
