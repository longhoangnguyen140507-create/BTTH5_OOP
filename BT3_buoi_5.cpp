#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fcntl.h>
#include <io.h>

using namespace std;

class cSinhVien {
protected:
    wstring mssv, hoTen, diaChi;
    int tongTinChi;
    double diemTB;
public:
    virtual void Nhap() {
        wcout << L"   Mã số SV: "; wcin >> mssv;
        wcin.ignore();
        wcout << L"   Họ tên: "; getline(wcin, hoTen);
        wcout << L"   Địa chỉ: "; getline(wcin, diaChi);
        wcout << L"   Tổng số tín chỉ: "; wcin >> tongTinChi;
        wcout << L"   Điểm trung bình: "; wcin >> diemTB;
    }
    virtual void Xuat() {
        wcout << L"MSSV: " << setw(10) << left << mssv 
              << L" | Họ tên: " << setw(20) << hoTen 
              << L" | ĐTB: " << diemTB;
    }
    virtual bool CheckTotNghiep() = 0;
    virtual int GetLoai() = 0;
    double GetDiemTB() { return diemTB; }
    virtual ~cSinhVien() {}
};

class cSVCaoDang : public cSinhVien {
    double diemThiTN;
public:
    void Nhap() override { cSinhVien::Nhap(); wcout << L"   Điểm thi tốt nghiệp: "; wcin >> diemThiTN; }
    void Xuat() override { cSinhVien::Xuat(); wcout << L" | Hệ: Cao đẳng | Điểm TN: " << diemThiTN; }
    bool CheckTotNghiep() override { return (tongTinChi >= 120 && diemTB >= 5 && diemThiTN >= 5); }
    int GetLoai() override { return 1; }
};

class cSVDaiHoc : public cSinhVien {
    wstring tenLuanVan;
    double diemLuanVan;
public:
    void Nhap() override { 
        cSinhVien::Nhap(); wcin.ignore();
        wcout << L"   Tên luận văn: "; getline(wcin, tenLuanVan);
        wcout << L"   Điểm luận văn: "; wcin >> diemLuanVan;
    }
    void Xuat() override { cSinhVien::Xuat(); wcout << L" | Hệ: Đại học  | Điểm LV: " << diemLuanVan; }
    bool CheckTotNghiep() override { return (tongTinChi >= 170 && diemTB >= 5 && diemLuanVan >= 5); }
    int GetLoai() override { return 2; }
};

int main() {
    _setmode(_fileno(stdin), _O_WTEXT);
    _setmode(_fileno(stdout), _O_WTEXT);

    int n, loai;
    vector<cSinhVien*> ds;
    wcout << L"Nhập số lượng sinh viên: "; wcin >> n;

    for (int i = 0; i < n; i++) {
        wcout << L"\nChọn hệ (1: Cao đẳng, 2: Đại học): "; wcin >> loai;
        cSinhVien* sv = (loai == 1) ? (cSinhVien*)new cSVCaoDang() : (cSinhVien*)new cSVDaiHoc();
        sv->Nhap();
        ds.push_back(sv);
    }

    wcout << L"\n--- DANH SÁCH SINH VIÊN ĐỦ ĐIỀU KIỆN TỐT NGHIỆP ---" << endl;
    for (auto sv : ds) if (sv->CheckTotNghiep()) { sv->Xuat(); wcout << endl; }

    cSinhVien *maxDH = nullptr, *maxCD = nullptr;
    int fCD = 0, fDH = 0;
    for (auto sv : ds) {
        if (sv->GetLoai() == 2) {
            if (!maxDH || sv->GetDiemTB() > maxDH->GetDiemTB()) maxDH = sv;
            if (!sv->CheckTotNghiep()) fDH++;
        } else {
            if (!maxCD || sv->GetDiemTB() > maxCD->GetDiemTB()) maxCD = sv;
            if (!sv->CheckTotNghiep()) fCD++;
        }
    }

    if (maxDH) { wcout << L"\nSV Đại học ĐTB cao nhất: "; maxDH->Xuat(); wcout << endl; }
    if (maxCD) { wcout << L"\nSV Cao đẳng ĐTB cao nhất: "; maxCD->Xuat(); wcout << endl; }
    wcout << L"\nSố SV Cao đẳng rớt: " << fCD << L" | Số SV Đại học rớt: " << fDH << endl;

    for (auto sv : ds) delete sv;
    system("pause");
    return 0;
}