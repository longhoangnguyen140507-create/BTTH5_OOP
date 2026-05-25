#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fcntl.h>
#include <io.h>

using namespace std;

class cDocGia {
protected:
    wstring hoTen, ngayLapThe;
    int soThangHieuLuc;
public:
    virtual void Nhap() {
        wcin.ignore();
        wcout << L"   Họ tên: "; getline(wcin, hoTen);
        wcout << L"   Ngày lập: "; getline(wcin, ngayLapThe);
        wcout << L"   Số tháng hiệu lực: "; wcin >> soThangHieuLuc;
    }
    virtual void Xuat() {
        wcout << L"Tên: " << setw(20) << left << hoTen << L" | Phí: " << fixed << setprecision(0) << TinhLePhi() << L" VND";
    }
    virtual double TinhLePhi() = 0;
    virtual ~cDocGia() {}
};

class cDGTreEm : public cDocGia {
    int namSinh;
public:
    void Nhap() override { cDocGia::Nhap(); wcout << L"   Năm sinh: "; wcin >> namSinh; }
    void Xuat() override { cDocGia::Xuat(); wcout << L" | Loại: Trẻ em"; }
    double TinhLePhi() override { return soThangHieuLuc * 5000.0; }
};

class cDGNguoiLon : public cDocGia {
    wstring soCCCD;
public:
    void Nhap() override { cDocGia::Nhap(); wcin.ignore(); wcout << L"   CCCD: "; getline(wcin, soCCCD); }
    void Xuat() override { cDocGia::Xuat(); wcout << L" | Loại: Người lớn"; }
    double TinhLePhi() override { return soThangHieuLuc * 10000.0; }
};

int main() {
    _setmode(_fileno(stdin), _O_WTEXT);
    _setmode(_fileno(stdout), _O_WTEXT);

    int n, chon;
    vector<cDocGia*> ds;
    wcout << L"Nhập số lượng độc giả: "; wcin >> n;

    double tong = 0;
    for (int i = 0; i < n; i++) {
        wcout << L"\nLoại (1: Trẻ em, 2: Người lớn): "; wcin >> chon;
        cDocGia* dg = (chon == 1) ? (cDocGia*)new cDGTreEm() : (cDocGia*)new cDGNguoiLon();
        dg->Nhap();
        ds.push_back(dg);
        tong += dg->TinhLePhi();
    }

    wcout << L"\n--- KẾT QUẢ ---" << endl;
    for (auto dg : ds) { dg->Xuat(); wcout << endl; }
    wcout << L"Tổng lệ phí: " << fixed << setprecision(0) << tong << L" VND" << endl;

    for (auto dg : ds) delete dg;
    system("pause");
    return 0;
}