#pragma once
#include <iosfwd>
#include <memory>
#include <string>

// NGUYỄN THỊ NGỌC HÀ – Dữ liệu khách, đơn hàng, cây kế thừa và Factory.
// VŨ HUYỀN TRANG – Trạng thái, gán mã shipper và quy tắc chuyển trạng thái.
enum class TrangThai { Moi = 1, DangGiao, DaGiao, Huy };

class KhachHang {
private:
    std::string hoTen;
    std::string dienThoai;
public:
    KhachHang(const std::string& ten, const std::string& so);
    friend std::ostream& operator<<(std::ostream& ra, const KhachHang& khach);
};

struct ThongTinDon {
    int ma;
    KhachHang nguoiGui;
    KhachHang nguoiNhan;
    double khoiLuongKg;
    double daiCm;
    double rongCm;
    double caoCm;
    double khoangCachKm;
};

class CachTinhCuoc;

class DonHang {
private:
    ThongTinDon thongTin;
    TrangThai trangThai = TrangThai::Moi;
    int maShipper = 0;
    long long cuocChot = 0;

protected:
    explicit DonHang(const ThongTinDon& duLieu);

public:
    virtual ~DonHang() = default;
    virtual long long tinhCuoc(const CachTinhCuoc& cach) const = 0;
    virtual int thoiGianDuKien() const = 0;
    virtual const char* tenDichVu() const = 0;
    virtual bool laDonCongKenh() const;

    int layMa() const;
    int layMaShipper() const;
    TrangThai layTrangThai() const;
    double layKhoiLuong() const;
    double layKhoangCach() const;
    double layTheTich() const;
    bool ganShipper(int ma);
    bool chuyenTrangThai(TrangThai moi, const CachTinhCuoc& cach);
    long long cuocHienThi(const CachTinhCuoc& cach) const;
    void in(std::ostream& ra, const CachTinhCuoc& cach) const;
};

class DonThuong : public DonHang {
public:
    explicit DonThuong(const ThongTinDon& duLieu);
    long long tinhCuoc(const CachTinhCuoc& cach) const override;
    int thoiGianDuKien() const override;
    const char* tenDichVu() const override;
};

class DonNhanh : public DonThuong {
public:
    explicit DonNhanh(const ThongTinDon& duLieu);
    long long tinhCuoc(const CachTinhCuoc& cach) const override;
    int thoiGianDuKien() const override;
    const char* tenDichVu() const override;
};

class DonHoaToc : public DonNhanh {
public:
    explicit DonHoaToc(const ThongTinDon& duLieu);
    long long tinhCuoc(const CachTinhCuoc& cach) const override;
    int thoiGianDuKien() const override;
    const char* tenDichVu() const override;
};

class DonCongKenh : public DonHang {
public:
    explicit DonCongKenh(const ThongTinDon& duLieu);
    long long tinhCuoc(const CachTinhCuoc& cach) const override;
    int thoiGianDuKien() const override;
    const char* tenDichVu() const override;
    bool laDonCongKenh() const override;
};

class DonHangFactory {
public:
    static std::unique_ptr<DonHang> taoDon(int loai, const ThongTinDon& duLieu);
};
