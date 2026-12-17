#pragma once
#include <memory>

// ĐỖ HIỀN LINH – Strategy để đổi cách tính cước trong lúc chạy.
class DonHang;

class CachTinhCuoc {
public:
    virtual ~CachTinhCuoc() = default;
    virtual long long tinhCuocCoBan(const DonHang& don) const = 0;
    virtual const char* ten() const = 0;
};

class CuocTheoCanNang : public CachTinhCuoc {
public:
    long long tinhCuocCoBan(const DonHang& don) const override;
    const char* ten() const override;
};

class CuocTheoKhoangCach : public CachTinhCuoc {
public:
    long long tinhCuocCoBan(const DonHang& don) const override;
    const char* ten() const override;
};

class CuocTheoTheTichQuyDoi : public CachTinhCuoc {
public:
    long long tinhCuocCoBan(const DonHang& don) const override;
    const char* ten() const override;
};

std::unique_ptr<CachTinhCuoc> chonCachTinhCuoc(int luaChon);
