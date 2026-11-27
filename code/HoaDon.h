#include <iostream>
#include <string>

using namespace std;

class HoaDon {
private:
    string maHoaDon;
    int maPhong, maNguoiThue;
    Date ngayLap;
    int thangThanhToan;
    int namThanhToan;
    double tienPhong;
    double tienDien;
    double tienNuoc;
    double tongTien;

public:
    HoaDon()
        : maHoaDon(""), maPhong(0), maNguoiThue(0), ngayLap(Date()),
          thangThanhToan(1), namThanhToan(2000),
          tienPhong(0.0), tienDien(0.0), tienNuoc(0.0), tongTien(0.0) {}

    HoaDon(const string& maHoaDon, int maPhong, int maNguoiThue, const Date& ngayLap,
           int thangThanhToan, int namThanhToan,
           double tienPhong, double tienDien, double tienNuoc = 0.0)
        : maHoaDon(maHoaDon), maPhong(maPhong), maNguoiThue(maNguoiThue), ngayLap(ngayLap),
          thangThanhToan(thangThanhToan), namThanhToan(namThanhToan),
          tienPhong(tienPhong), tienDien(tienDien), tienNuoc(tienNuoc) {
        if (maHoaDon.empty()) throw LoiDoiSo("Ma hoa don khong duoc de trong!");
        if (thangThanhToan < 1 || thangThanhToan > 12) throw LoiDoiSo("Thang thanh toan phai tu 1 den 12!");
        if (namThanhToan < 1900 || namThanhToan > 2100) throw LoiDoiSo("Nam thanh toan phai tu 1900 den 2100!");
        if (tienPhong < 0) throw LoiDoiSo("Tien phong khong duoc am!");
        if (tienDien < 0) throw LoiDoiSo("Tien dien khong duoc am!");
        if (tienNuoc < 0) throw LoiDoiSo("Tien nuoc khong duoc am!");
        this->tongTien = tienPhong + tienDien + tienNuoc;
        if (this->tongTien <= 0) throw LoiDoiSo("Tong tien hoa don phai lon hon 0 VND!");
    }

    string getMaHoaDon() const { return maHoaDon; }
    int getMaPhong() const { return maPhong; }
    int getMaNguoiThue() const { return maNguoiThue; }
    Date getNgayLap() const { return ngayLap; }
    int getThangThanhToan() const { return thangThanhToan; }
    int getNamThanhToan() const { return namThanhToan; }
    double getTienPhong() const { return tienPhong; }
    double getTienDien() const { return tienDien; }
    double getTienNuoc() const { return tienNuoc; }
    double getTongTien() const { return tongTien; }

    string getKyThanhToan() const {
        string s = "";
        if (thangThanhToan < 10) s += "0";
        s += to_string(thangThanhToan) + "/" + to_string(namThanhToan);
        return s;
    }

    void setChiTiet(double phong, double dien, double nuoc) {
        if (phong < 0 || dien < 0 || nuoc < 0) throw LoiDoiSo("Cac khoan tien khong duoc am!");
        this->tienPhong = phong;
        this->tienDien = dien;
        this->tienNuoc = nuoc;
        this->tongTien = phong + dien + nuoc;
        if (this->tongTien <= 0) throw LoiDoiSo("Tong tien hoa don phai lon hon 0 VND!");
    }

    void xuat(ostream& os = cout) const {
        os << "Hoa don [Ma: " << maHoaDon
           << " | Phong: " << maPhong
           << " | Ma NT: " << maNguoiThue
           << " | Ky: " << getKyThanhToan()
           << " | Ngay lap: " << ngayLap
           << " | Phong: " << (long long)tienPhong
           << " | Dien: " << (long long)tienDien
           << " | Nuoc: " << (long long)tienNuoc
           << " | Tong: " << (long long)tongTien << " VND]";
    }

    string toFileString() const {
        //// MA_HD|MA_PHONG|MA_NT|NGAY_LAP|THANG_TT|NAM_TT|TIEN_PHONG|TIEN_DIEN|TIEN_NUOC
        return maHoaDon + "|" + to_string(maPhong) + "|" + to_string(maNguoiThue) + "|" +
               ngayLap.toString() + "|" + to_string(thangThanhToan) + "|" + to_string(namThanhToan) + "|" +
               to_string((long long)tienPhong) + "|" + to_string((long long)tienDien) + "|" + to_string((long long)tienNuoc);
    }

    friend ostream& operator<<(ostream& os, const HoaDon& hd) {
        hd.xuat(os);
        return os;
    }
};
