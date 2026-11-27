#include <iostream>
#include <string>
#include <iomanip>
#include <windows.h>
#include <conio.h>

using namespace std;

enum MauConsole {
    MAU_DEN             = 0,
    MAU_XANH_DUONG      = 1,
    MAU_XANH_LA         = 2,
    MAU_XANH_NGOC       = 3,
    MAU_DO              = 4,
    MAU_TIM             = 5,
    MAU_VANG_CAM        = 6,
    MAU_XAM_SANG        = 7,
    MAU_XAM_TOI         = 8,
    MAU_XANH_DUONG_SANG = 9,
    MAU_XANH_LA_SANG    = 10,
    MAU_XANH_NGOC_SANG  = 11,
    MAU_DO_SANG         = 12,
    MAU_TIM_SANG        = 13,
    MAU_VANG_SANG       = 14,
    MAU_TRANG_SANG      = 15
};

void gotoXY(int x, int y) {
    COORD coord;
    coord.X = (SHORT)x;
    coord.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

int whereY() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        return csbi.dwCursorPosition.Y;
    }
    return 0;
}

void anConTro(bool an) {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 25;
    info.bVisible = !an;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

void datMau(int mauChu, int mauNen = 0) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)((mauNen << 4) | mauChu));
}

void khoiPhucMau() {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), MAU_XAM_SANG);
}

void caiDatConsole() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    SetConsoleTitleA("HE THONG QUAN LY PHONG TRO - DH BACH KHOA DA NANG");

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(hOut, &csbi)) {
        COORD newSize;
        newSize.X = (csbi.dwSize.X < 150) ? 150 : csbi.dwSize.X;
        newSize.Y = (csbi.dwSize.Y < 50) ? 1000 : csbi.dwSize.Y;
        SetConsoleScreenBufferSize(hOut, newSize);
    }
}

void dungManHinh(const string& msg = "Nhan phim bat ky de tiep tuc...") {
    while (_kbhit()) _getch();
    cout << "\n";
    datMau(MAU_VANG_SANG, 0);
    cout << "  ➔  " << msg;
    khoiPhucMau();
    _getch();
    cout << "\n";
}

int demKyTuHienThi(const string& s) {
    int dem = 0;
    for (size_t i = 0; i < s.length(); ++i) {
        unsigned char c = (unsigned char)s[i];
        if ((c & 0xC0) != 0x80) {
            dem++;
        }
    }
    return dem;
}

void inCanhTrai(const string& s, int doRong) {
    cout << s;
    int thucTe = demKyTuHienThi(s);
    for (int i = 0; i < doRong - thucTe; ++i) cout << " ";
}

void inCanhPhai(const string& s, int doRong) {
    int thucTe = demKyTuHienThi(s);
    for (int i = 0; i < doRong - thucTe; ++i) cout << " ";
    cout << s;
}

void inCanGiua(const string& text, int doRong, int mauChu = MAU_TRANG_SANG, int mauNen = 0) {
    int len = demKyTuHienThi(text);
    int leftPad = (doRong - len) / 2;
    if (leftPad < 0) leftPad = 0;
    int rightPad = doRong - len - leftPad;
    if (rightPad < 0) rightPad = 0;

    datMau(mauChu, mauNen);
    for (int i = 0; i < leftPad; ++i) cout << " ";
    cout << text;
    for (int i = 0; i < rightPad; ++i) cout << " ";
    khoiPhucMau();
}

void veKhung(int x, int y, int rong, int cao, int mauVien = MAU_XANH_NGOC_SANG, bool vienDoi = true) {
    datMau(mauVien, 0);
    const char* cTL = vienDoi ? "╔" : "┌";
    const char* cTR = vienDoi ? "╗" : "┐";
    const char* cBL = vienDoi ? "╚" : "└";
    const char* cBR = vienDoi ? "╝" : "┘";
    const char* cH  = vienDoi ? "═" : "─";
    const char* cV  = vienDoi ? "║" : "│";

    gotoXY(x, y);
    cout << cTL;
    for (int i = 0; i < rong - 2; ++i) cout << cH;
    cout << cTR;

    for (int i = 1; i < cao - 1; ++i) {
        gotoXY(x, y + i);
        cout << cV;
        gotoXY(x + rong - 1, y + i);
        cout << cV;
    }

    gotoXY(x, y + cao - 1);
    cout << cBL;
    for (int i = 0; i < rong - 2; ++i) cout << cH;
    cout << cBR;

    khoiPhucMau();
}

void veHopThoai(int x, int y, int rong, int cao, const string& tieuDe,
                       int mauVien = MAU_XANH_NGOC_SANG, int mauTieuDe = MAU_VANG_SANG) {
    veKhung(x, y, rong, cao, mauVien, true);
    if (!tieuDe.empty()) {
        string titleStr = " [ " + tieuDe + " ] ";
        int pos = x + (rong - (int)titleStr.length()) / 2;
        if (pos < x + 2) pos = x + 2;
        gotoXY(pos, y);
        datMau(mauTieuDe, 0);
        cout << titleStr;
        khoiPhucMau();
    }
}

void inHopThongBaoThanhCong(const string& msg) {
    string prefix = "✔ [THÀNH CÔNG] ";
    int prefixLen = demKyTuHienThi(prefix);
    int msgLen = demKyTuHienThi(msg);
    int noiDungLen = prefixLen + msgLen;
    int innerWidth = noiDungLen + 4;
    if (innerWidth < 50) innerWidth = 50;

    cout << "\n";
    datMau(MAU_XANH_LA_SANG, 0);
    cout << "  ┌";
    for (int i = 0; i < innerWidth; ++i) cout << "─";
    cout << "┐\n";

    cout << "  │  " << prefix << msg;
    int padRight = innerWidth - 2 - noiDungLen;
    for (int i = 0; i < padRight; ++i) cout << " ";
    cout << "│\n";

    cout << "  └";
    for (int i = 0; i < innerWidth; ++i) cout << "─";
    cout << "┘\n";
    khoiPhucMau();
}

void inHopThongBaoLoi(const string& msg) {
    string prefix = "✖ [THÔNG BÁO LỖI] ";
    int prefixLen = demKyTuHienThi(prefix);
    int msgLen = demKyTuHienThi(msg);
    int noiDungLen = prefixLen + msgLen;
    int innerWidth = noiDungLen + 4;
    if (innerWidth < 50) innerWidth = 50;

    cout << "\n";
    datMau(MAU_DO_SANG, 0);
    cout << "  ┌";
    for (int i = 0; i < innerWidth; ++i) cout << "─";
    cout << "┐\n";

    cout << "  │  " << prefix << msg;
    int padRight = innerWidth - 2 - noiDungLen;
    for (int i = 0; i < padRight; ++i) cout << " ";
    cout << "│\n";

    cout << "  └";
    for (int i = 0; i < innerWidth; ++i) cout << "─";
    cout << "┘\n";
    khoiPhucMau();
}

void inHopThongBaoThongTin(const string& msg) {
    string prefix = "ℹ [THÔNG TIN] ";
    int prefixLen = demKyTuHienThi(prefix);
    int msgLen = demKyTuHienThi(msg);
    int noiDungLen = prefixLen + msgLen;
    int innerWidth = noiDungLen + 4;
    if (innerWidth < 50) innerWidth = 50;

    cout << "\n";
    datMau(MAU_XANH_NGOC_SANG, 0);
    cout << "  ┌";
    for (int i = 0; i < innerWidth; ++i) cout << "─";
    cout << "┐\n";

    cout << "  │  " << prefix << msg;
    int padRight = innerWidth - 2 - noiDungLen;
    for (int i = 0; i < padRight; ++i) cout << " ";
    cout << "│\n";

    cout << "  └";
    for (int i = 0; i < innerWidth; ++i) cout << "─";
    cout << "┘\n";
    khoiPhucMau();
}

void veBannerPBL2(int tongPhong = -1, int tongNT = -1, int tongHD = -1, int tongHoaDon = -1) {
    datMau(MAU_XANH_NGOC_SANG, 0);
    cout << "\n";

    cout << "  ╔";
    for (int i = 0; i < 103; ++i) cout << "═";
    cout << "╗\n";

    cout << "  ║";
    for (int i = 0; i < 103; ++i) cout << " ";
    cout << "║\n";

    cout << "  ║";
    inCanGiua("★   HỆ THỐNG QUẢN LÝ PHÒNG TRỌ VÀ HÓA ĐƠN TIỀN TRỌ   ★", 103, MAU_VANG_SANG, 0);
    datMau(MAU_XANH_NGOC_SANG, 0);
    cout << "║\n";

    cout << "  ║";
    for (int i = 0; i < 103; ++i) cout << " ";
    cout << "║\n";

    cout << "  ║";
    inCanGiua("Đồ Án Cơ Sở Lập Trình (PBL2)", 103, MAU_TRANG_SANG, 0);
    datMau(MAU_XANH_NGOC_SANG, 0);
    cout << "║\n";

    cout << "  ║";
    inCanGiua("KHOA CÔNG NGHỆ THÔNG TIN - ĐẠI HỌC BÁCH KHOA", 103, MAU_XANH_LA_SANG, 0);
    datMau(MAU_XANH_NGOC_SANG, 0);
    cout << "║\n";

    cout << "  ║";
    for (int i = 0; i < 103; ++i) cout << " ";
    cout << "║\n";

    if (tongPhong >= 0 && tongNT >= 0 && tongHD >= 0 && tongHoaDon >= 0) {
        datMau(MAU_XANH_NGOC_SANG, 0);
        cout << "  ╠";
        for (int i = 0; i < 25; ++i) cout << "═";
        cout << "╦";
        for (int i = 0; i < 25; ++i) cout << "═";
        cout << "╦";
        for (int i = 0; i < 25; ++i) cout << "═";
        cout << "╦";
        for (int i = 0; i < 25; ++i) cout << "═";
        cout << "╣\n";

        cout << "  ║";
        inCanGiua("Phòng trọ : " + to_string(tongPhong) + " phòng", 25, MAU_TRANG_SANG, 0);
        datMau(MAU_XANH_NGOC_SANG, 0);
        cout << "║";
        inCanGiua("Người thuê: " + to_string(tongNT) + " người", 25, MAU_TRANG_SANG, 0);
        datMau(MAU_XANH_NGOC_SANG, 0);
        cout << "║";
        inCanGiua("Hợp đồng  : " + to_string(tongHD) + " bản", 25, MAU_TRANG_SANG, 0);
        datMau(MAU_XANH_NGOC_SANG, 0);
        cout << "║";
        inCanGiua("Hóa đơn   : " + to_string(tongHoaDon) + " hóa đơn", 25, MAU_TRANG_SANG, 0);
        datMau(MAU_XANH_NGOC_SANG, 0);
        cout << "║\n";

        cout << "  ╚";
        for (int i = 0; i < 25; ++i) cout << "═";
        cout << "╩";
        for (int i = 0; i < 25; ++i) cout << "═";
        cout << "╩";
        for (int i = 0; i < 25; ++i) cout << "═";
        cout << "╩";
        for (int i = 0; i < 25; ++i) cout << "═";
        cout << "╝\n";
    } else {
        cout << "  ╚";
        for (int i = 0; i < 103; ++i) cout << "═";
        cout << "╝\n";
    }
    khoiPhucMau();
}

struct MucLuaChon {
    int maSo;
    string nhan;
    string moTa;
};

int menuDieuHuongDong(const string& tieuDe,
                             const MucLuaChon* dsMuc,
                             int soLuong,
                             int x = 6,
                             int y = -1,
                             int rong = 84,
                             int macDinh = 0) {
    if (soLuong <= 0) return 0;
    if (macDinh < 0 || macDinh >= soLuong) macDinh = 0;

    anConTro(true);

    if (y < 0) {
        y = whereY() + 1;
    }

    int caoHop = soLuong + 4;
    veHopThoai(x, y, rong, caoHop, tieuDe, MAU_XANH_NGOC_SANG, MAU_VANG_SANG);

    int viTriHienTai = macDinh;

    auto veDong = [&](int index, bool dangChon) {
        gotoXY(x + 2, y + 2 + index);
        if (dangChon) {
            datMau(MAU_TRANG_SANG, MAU_XANH_DUONG);
            cout << " ▶ ";
            cout << left << setw(rong - 10) << dsMuc[index].nhan;
            cout << " ◀ ";
        } else {
            datMau(MAU_TRANG_SANG, MAU_DEN);
            cout << "   ";
            cout << left << setw(rong - 10) << dsMuc[index].nhan;
            cout << "   ";
        }
        khoiPhucMau();
    };

    for (int i = 0; i < soLuong; ++i) {
        veDong(i, (i == viTriHienTai));
    }

    gotoXY(x + 2, y + caoHop - 1);
    datMau(MAU_XAM_SANG, MAU_DEN);
    cout << " [↑/↓: Di chuyển  |  Enter: Chọn  |  0/ESC: Quay lại] ";
    khoiPhucMau();

    while (true) {
        int ch = _getch();

        if (ch == 224 || ch == 0) {
            int ch2 = _getch();
            if (ch2 == 72) {
                int viTriCu = viTriHienTai;
                viTriHienTai = (viTriHienTai - 1 + soLuong) % soLuong;
                veDong(viTriCu, false);
                veDong(viTriHienTai, true);
            } else if (ch2 == 80) {
                int viTriCu = viTriHienTai;
                viTriHienTai = (viTriHienTai + 1) % soLuong;
                veDong(viTriCu, false);
                veDong(viTriHienTai, true);
            } else if (ch2 == 71) {
                int viTriCu = viTriHienTai;
                viTriHienTai = 0;
                veDong(viTriCu, false);
                veDong(viTriHienTai, true);
            } else if (ch2 == 79) {
                int viTriCu = viTriHienTai;
                viTriHienTai = soLuong - 1;
                veDong(viTriCu, false);
                veDong(viTriHienTai, true);
            }
        } else if (ch == 'w' || ch == 'W') {
            int viTriCu = viTriHienTai;
            viTriHienTai = (viTriHienTai - 1 + soLuong) % soLuong;
            veDong(viTriCu, false);
            veDong(viTriHienTai, true);
        } else if (ch == 's' || ch == 'S') {
            int viTriCu = viTriHienTai;
            viTriHienTai = (viTriHienTai + 1) % soLuong;
            veDong(viTriCu, false);
            veDong(viTriHienTai, true);
        } else if (ch == 13) {
            anConTro(false);
            gotoXY(0, y + caoHop + 1);
            return dsMuc[viTriHienTai].maSo;
        } else if (ch == 27) {
            anConTro(false);
            gotoXY(0, y + caoHop + 1);
            return 0;
        } else if (ch >= '0' && ch <= '9') {
            int so = ch - '0';
            for (int i = 0; i < soLuong; ++i) {
                if (dsMuc[i].maSo == so) {
                    anConTro(false);
                    gotoXY(0, y + caoHop + 1);
                    return dsMuc[i].maSo;
                }
            }
        }
    }
}
