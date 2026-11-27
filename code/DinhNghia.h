#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

const int GIA_TRI_MIN = -2147483648;
const int GIA_TRI_MAX =  2147483647;

bool laChuSo(char c) {
    return (c >= '0' && c <= '9');
}

bool laKhoangTrang(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

class NgoaiLe {
protected:
    string thongBao;
public:
    NgoaiLe(const string& msg = "") : thongBao(msg) {}
    virtual ~NgoaiLe() {}
    virtual string what() const { return thongBao; }
};

class LoiDoiSo : public NgoaiLe {
public:
    LoiDoiSo(const string& msg) : NgoaiLe(msg) {}
};

class LoiVuotKhoang : public NgoaiLe {
public:
    LoiVuotKhoang(const string& msg) : NgoaiLe(msg) {}
};

class LoiThucThi : public NgoaiLe {
public:
    LoiThucThi(const string& msg) : NgoaiLe(msg) {}
};
