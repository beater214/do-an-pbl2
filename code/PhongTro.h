#include <iostream>
#include <string>

using namespace std;

class PhongTro {
protected:
    int maPhong;
    string tenPhong;
    string tinhTrang;
    double dienTich;
    double giaThue;

public:
    static double chuyenDienTichSangSo(const string& s) {
        try {
            double val = stod(s);
            return val > 0 ? val : 20.0;
        } catch (...) {
            return 20.0;
        }
    }

    PhongTro()
        : maPhong(0), tenPhong(""), tinhTrang(""), dienTich(0.0), giaThue(0.0) {}
    PhongTro(int maPhong, const string& tenPhong, const string& tinhTrang, double dienTich, double giaThue)
        : maPhong(maPhong), tenPhong(tenPhong), tinhTrang(tinhTrang), dienTich(dienTich), giaThue(giaThue) {
        if (maPhong <= 0) throw LoiDoiSo("Ma phong phai la so nguyen duong (> 0)!");
        if (tenPhong.empty()) throw LoiDoiSo("Ten phong khong duoc de trong!");
        if (dienTich <= 0) throw LoiDoiSo("Dien tich phai la con so lon hon 0 m2!");
        if (giaThue <= 0) throw LoiDoiSo("Gia thue phai lon hon 0 VND!");
    }
    PhongTro(int maPhong, const string& tenPhong, const string& tinhTrang, const string& sDienTich, double giaThue)
        : maPhong(maPhong), tenPhong(tenPhong), tinhTrang(tinhTrang), dienTich(chuyenDienTichSangSo(sDienTich)), giaThue(giaThue) {
        if (maPhong <= 0) throw LoiDoiSo("Ma phong phai la so nguyen duong (> 0)!");
        if (tenPhong.empty()) throw LoiDoiSo("Ten phong khong duoc de trong!");
        if (dienTich <= 0) throw LoiDoiSo("Dien tich phai la con so lon hon 0 m2!");
        if (giaThue <= 0) throw LoiDoiSo("Gia thue phai lon hon 0 VND!");
    }
    virtual ~PhongTro() {}

    int getMaPhong() const { return maPhong; }
    string getTenPhong() const { return tenPhong; }
    string getTinhTrang() const { return tinhTrang; }
    double getDienTich() const { return dienTich; }
    string getDienTichStr() const {
        if ((long long)(dienTich * 10) % 10 == 0) {
            return to_string((long long)dienTich) + "m2";
        } else {
            char buf[32];
            snprintf(buf, sizeof(buf), "%.1fm2", dienTich);
            return string(buf);
        }
    }
    double getGiaThue() const { return giaThue; }

    void setTinhTrang(const string& tinhTrangMoi) { this->tinhTrang = tinhTrangMoi; }

    virtual double tinhGiaThue() const = 0;
    virtual void xuat(ostream& os = cout) const = 0;
    virtual string toFileString() const = 0;

    friend ostream& operator<<(ostream& os, const PhongTro& pt) {
        pt.xuat(os);
        return os;
    }
};

class PhongTroThuong : public PhongTro {
private:
    bool coGac;
public:
    PhongTroThuong() : PhongTro(), coGac(false) {}
    PhongTroThuong(int maPhong, const string& tenPhong, const string& tinhTrang, double dienTich, double giaThue, bool coGac = false)
        : PhongTro(maPhong, tenPhong, tinhTrang, dienTich, giaThue), coGac(coGac) {}
    PhongTroThuong(int maPhong, const string& tenPhong, const string& tinhTrang, const string& dienTich, double giaThue, bool coGac = false)
        : PhongTro(maPhong, tenPhong, tinhTrang, dienTich, giaThue), coGac(coGac) {}

    bool getCoGac() const { return coGac; }

    double tinhGiaThue() const override { return giaThue; }

    void xuat(ostream& os = cout) const override {
        os << "Phong Thuong [Ma: " << maPhong << " | Ten: " << tenPhong
           << " | Tinh trang: " << tinhTrang << " | Dien tich: " << getDienTichStr()
           << " | Gia goc: " << (long long)giaThue
           << " | Gac lung: " << (coGac ? "Co" : "Khong")
           << " | Tong gia: " << (long long)tinhGiaThue() << "]";
    }

    string toFileString() const override {
        return "THUONG|" + to_string(maPhong) + "|" + tenPhong + "|" + tinhTrang + "|" +
               getDienTichStr() + "|" + to_string((long long)giaThue) + "|" + (coGac ? "1" : "0");
    }
};

class PhongTroVip : public PhongTro {
private:
    double phiDichVu;
public:
    PhongTroVip() : PhongTro(), phiDichVu(0.0) {}
    PhongTroVip(int maPhong, const string& tenPhong, const string& tinhTrang, double dienTich, double giaThue, double phiDichVu = 0.0)
        : PhongTro(maPhong, tenPhong, tinhTrang, dienTich, giaThue), phiDichVu(phiDichVu) {}
    PhongTroVip(int maPhong, const string& tenPhong, const string& tinhTrang, const string& dienTich, double giaThue, double phiDichVu = 0.0)
        : PhongTro(maPhong, tenPhong, tinhTrang, dienTich, giaThue), phiDichVu(phiDichVu) {}

    double tinhGiaThue() const override { return giaThue + phiDichVu; }

    void xuat(ostream& os = cout) const override {
        os << "Phong VIP [Ma: " << maPhong << " | Ten: " << tenPhong
           << " | Tinh trang: " << tinhTrang << " | Dien tich: " << getDienTichStr()
           << " | Gia goc: " << (long long)giaThue
           << " | Phi DV: " << (long long)phiDichVu
           << " | Tong gia: " << (long long)tinhGiaThue() << "]";
    }

    string toFileString() const override {
        //// VIP|maPhong|tenPhong|tinhTrang|dienTich|giaThue|phiDichVu
        return "VIP|" + to_string(maPhong) + "|" + tenPhong + "|" + tinhTrang + "|" +
               getDienTichStr() + "|" + to_string((long long)giaThue) + "|" + to_string((long long)phiDichVu);
    }
};
