#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fcntl.h>
#include <io.h>

using namespace std;

class cNhanVien {
protected:
    wstring maNV, hoTen, email;
    int tuoi, sdt;
    double luongCoBan;
public:
    virtual void Nhap() {
        wcin.ignore();
        wcout << L"   Mã NV: "; getline(wcin, maNV);
        wcout << L"   Họ tên: "; getline(wcin, hoTen);
        wcout << L"   Tuổi: "; wcin >> tuoi;
        wcout << L"   SĐT: "; wcin >> sdt; wcin.ignore();
        wcout << L"   Email: "; getline(wcin, email);
        wcout << L"   Lương cơ bản: "; wcin >> luongCoBan;
    }
    virtual void Xuat() {
        wcout << L"ID: " << setw(8) << left << maNV << L" | Tên: " << setw(15) << hoTen 
              << L" | Lương: " << fixed << setprecision(0) << TinhLuong();
    }
    virtual double TinhLuong() = 0;
    virtual int GetLoai() = 0;
    virtual ~cNhanVien() {}
};

class cLapTrinhVien : public cNhanVien {
    int soGioOvertime;
public:
    void Nhap() override { cNhanVien::Nhap(); wcout << L"   Số giờ OT: "; wcin >> soGioOvertime; }
    void Xuat() override { cNhanVien::Xuat(); wcout << L" | Loại: LTV | OT: " << soGioOvertime; }
    double TinhLuong() override { return luongCoBan + (soGioOvertime * 200000.0); }
    int GetLoai() override { return 1; }
};

class cKiemChungVien : public cNhanVien {
    int soLoiPhatHien;
public:
    void Nhap() override { cNhanVien::Nhap(); wcout << L"   Số lỗi: "; wcin >> soLoiPhatHien; }
    void Xuat() override { cNhanVien::Xuat(); wcout << L" | Loại: KCV | Lỗi: " << soLoiPhatHien; }
    double TinhLuong() override { return luongCoBan + (soLoiPhatHien * 50000.0); }
    int GetLoai() override { return 2; }
};

int main() {
    _setmode(_fileno(stdin), _O_WTEXT);
    _setmode(_fileno(stdout), _O_WTEXT);

    int n, chon;
    vector<cNhanVien*> ds;
    wcout << L"Nhập số lượng nhân viên: "; wcin >> n;

    double tong = 0;
    for (int i = 0; i < n; i++) {
        wcout << L"\nNhân viên " << i + 1 << L" (1: LTV, 2: KCV): "; wcin >> chon;
        cNhanVien* nv = (chon == 1) ? (cNhanVien*)new cLapTrinhVien() : (cNhanVien*)new cKiemChungVien();
        nv->Nhap();
        ds.push_back(nv);
        tong += nv->TinhLuong();
    }

    double luongTB = tong / n;
    wcout << L"\n--- DS NHÂN VIÊN LƯƠNG < TRUNG BÌNH (" << luongTB << L") ---" << endl;
    for (auto nv : ds) if (nv->TinhLuong() < luongTB) { nv->Xuat(); wcout << endl; }

    for (auto nv : ds) delete nv;
    system("pause");
    return 0;
}