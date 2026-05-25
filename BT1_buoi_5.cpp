#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fcntl.h> 
#include <io.h>    

using namespace std;

// --- LỚP CƠ SỞ ---
class cNhanVien {
protected:
    wstring sHoTen; // Sử dụng wstring cho tiếng Việt
    int iNgay, iThang, iNam;
public:
    virtual void Nhap() {
        wcin.ignore();
        wcout << L"   Nhập họ tên: "; getline(wcin, sHoTen);
        wcout << L"   Nhập ngày tháng năm sinh (d m y): "; wcin >> iNgay >> iThang >> iNam;
    }
    virtual void Xuat() {
        wcout << L"Họ tên: " << left << setw(20) << sHoTen << L" | NS: " << iNgay << L"/" << iThang << L"/" << iNam;
    }
    virtual double TinhLuong() = 0; 
    
    int GetNamSinh() { return iNam; }
    wstring GetHoTen() { return sHoTen; }
    virtual ~cNhanVien() {}
};

// --- NHÂN VIÊN VĂN PHÒNG ---
class cVanPhong : public cNhanVien {
private:
    int iSoNgayLamViec;
public:
    void Nhap() override {
        cNhanVien::Nhap();
        wcout << L"   Nhập số ngày làm việc: "; wcin >> iSoNgayLamViec;
    }
    void Xuat() override {
        cNhanVien::Xuat();
        wcout << L" | Loại: Văn Phòng | Lương: " << fixed << setprecision(0) << TinhLuong() << L" VND" << endl;
    }
    double TinhLuong() override {
        return iSoNgayLamViec * 100000.0;
    }
};

// --- NHÂN VIÊN SẢN XUẤT ---
class cSanXuat : public cNhanVien {
private:
    double dLuongCanBan;
    int iSoSanPham;
public:
    void Nhap() override {
        cNhanVien::Nhap();
        wcout << L"   Nhập lương căn bản: "; wcin >> dLuongCanBan;
        wcout << L"   Nhập số sản phẩm: "; wcin >> iSoSanPham;
    }
    void Xuat() override {
        cNhanVien::Xuat();
        wcout << L" | Loại: Sản Xuất  | Lương: " << fixed << setprecision(0) << TinhLuong() << L" VND" << endl;
    }
    double TinhLuong() override {
        return dLuongCanBan + (iSoSanPham * 5000.0);
    }
};

int main() {
    // THIẾT LẬP HIỂN THỊ TIẾNG VIỆT
    _setmode(_fileno(stdin), _O_WTEXT);
    _setmode(_fileno(stdout), _O_WTEXT);

    int n, loai;
    vector<cNhanVien*> dsNV;

    wcout << L"Nhập số lượng nhân viên: "; wcin >> n;
    for (int i = 0; i < n; i++) {
        wcout << L"\nChọn loại nhân viên (1: Văn phòng, 2: Sản xuất): "; wcin >> loai;
        cNhanVien* nv = (loai == 1) ? (cNhanVien*)new cVanPhong() : (cNhanVien*)new cSanXuat();
        nv->Nhap();
        dsNV.push_back(nv);
    }

    wcout << L"\n--- DANH SÁCH NHÂN VIÊN ---" << endl;
    double tongLuong = 0;
    for (auto nv : dsNV) {
        nv->Xuat();
        tongLuong += nv->TinhLuong();
    }
    wcout << L"\n==> Tổng lương công ty phải trả: " << (long long)tongLuong << L" VND" << endl;

    // Tìm NV Sản xuất lương thấp nhất
    cNhanVien* nvSXMin = nullptr;
    for (auto nv : dsNV) {
        if (dynamic_cast<cSanXuat*>(nv)) {
            if (nvSXMin == nullptr || nv->TinhLuong() < nvSXMin->TinhLuong())
                nvSXMin = nv;
        }
    }
    if (nvSXMin) wcout << L"NV Sản xuất lương thấp nhất: " << nvSXMin->GetHoTen() << endl;

    // Tìm NV Văn phòng tuổi cao nhất
    cNhanVien* nvVPMaxTuoi = nullptr;
    for (auto nv : dsNV) {
        if (dynamic_cast<cVanPhong*>(nv)) {
            if (nvVPMaxTuoi == nullptr || nv->GetNamSinh() < nvVPMaxTuoi->GetNamSinh())
                nvVPMaxTuoi = nv;
        }
    }
    if (nvVPMaxTuoi) wcout << L"NV Văn phòng tuổi cao nhất: " << nvVPMaxTuoi->GetHoTen() << endl;

    for (auto nv : dsNV) delete nv;
    system("pause");
    return 0;
}