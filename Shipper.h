#pragma once
#include <string>

// VŨ HUYỀN TRANG – Cây kế thừa shipper, xét khả năng nhận đơn bằng hàm ảo.
class DonHang;

class Shipper {
private:
    int ma;
    std::string hoTen;
protected:
    Shipper(int maShipper, const std::string& ten);
public:
    virtual ~Shipper() = default;
    virtual bool coTheNhan(const DonHang& don) const = 0;
    virtual const char* loaiXe() const = 0;
    int layMa() const;
    const std::string& layTen() const;
};

class ShipperXeMay : public Shipper {
public:
    ShipperXeMay(int maShipper, const std::string& ten);
    bool coTheNhan(const DonHang& don) const override;
    const char* loaiXe() const override;
};

class ShipperXeTai : public ShipperXeMay {
public:
    ShipperXeTai(int maShipper, const std::string& ten);
    bool coTheNhan(const DonHang& don) const override;
    const char* loaiXe() const override;
};
