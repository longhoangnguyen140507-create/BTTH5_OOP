#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fcntl.h>
#include <io.h>

using namespace std;

class cGiaoDich {
protected:
    wstring maGD;
    int ngay, thang, nam;
    double donGia, dienTich;
public:
    virtual void Nhap() {
        wcout << L"   Mã giao dịch: "; wcin >> maGD;
        wcout << L"   Ngày giao dịch (d m y): "; wcin >> ngay >> thang >> nam;
        wcout << L"   Đơn giá: "; wcin >> donGia;
        wcout << L"   Diện tích: "; wcin >> dienTich;
    }
    virtual void Xuat() {
        wcout << L"Mã: " << setw(10) << maGD << L" | Ngày: " << ngay << L"/" << thang << L"/" << nam 
              << L" | DT: " << dienTich << L"m2 | Tiền: " << (long long)ThanhTien();
    }
    virtual double ThanhTien() = 0;
    virtual int GetLoai() = 0; // 1: Đất, 2: Nhà, 3: Căn hộ
    int GetThang() { return thang; }
    int GetNam() { return nam; }
};

// --- Giao dịch Đất ---
class cDat : public cGiaoDich {
    wstring loaiDat;
public:
    void Nhap() override {
        cGiaoDich::Nhap();
        wcout << L"   Loại đất (A/B/C): "; wcin >> loaiDat;
    }
    double ThanhTien() override {
        if (loaiDat == L"A") return dienTich * donGia * 1.5;
        return dienTich * donGia;
    }
    int GetLoai() override { return 1; }
};

// --- Giao dịch Nhà Phố ---
class cNhaPho : public cGiaoDich {
    wstring loaiNha, diaChi;
public:
    void Nhap() override {
        cGiaoDich::Nhap();
        wcin.ignore();
        wcout << L"   Loại nhà (cao cấp/thường): "; getline(wcin, loaiNha);
        wcout << L"   Địa chỉ: "; getline(wcin, diaChi);
    }
    double ThanhTien() override {
        if (loaiNha == L"thường") return dienTich * donGia * 0.9;
        return dienTich * donGia;
    }
    int GetLoai() override { return 2; }
};

// --- Giao dịch Căn hộ ---
class cCanHo : public cGiaoDich {
    int tang;
public:
    void Nhap() override {
        cGiaoDich::Nhap();
        wcout << L"   Vị trí tầng: "; wcin >> tang;
    }
    double ThanhTien() override {
        if (tang == 1) return dienTich * donGia * 2.0;
        if (tang >= 15) return dienTich * donGia * 1.2;
        return dienTich * donGia;
    }
    int GetLoai() override { return 3; }
};

int main() {
    _setmode(_fileno(stdin), _O_WTEXT);
    _setmode(_fileno(stdout), _O_WTEXT);

    int n, chon;
    vector<cGiaoDich*> ds;
    wcout << L"Nhập số lượng giao dịch: "; wcin >> n;

    for (int i = 0; i < n; i++) {
        wcout << L"\nLoại (1: Đất, 2: Nhà phố, 3: Căn hộ): "; wcin >> chon;
        cGiaoDich* gd;
        if (chon == 1) gd = new cDat();
        else if (chon == 2) gd = new cNhaPho();
        else gd = new cCanHo();
        gd->Nhap();
        ds.push_back(gd);
    }

    // Yêu cầu: Tính tổng số lượng từng loại
    int c1 = 0, c2 = 0, c3 = 0;
    double tongCH = 0;
    cGiaoDich* nhaPhoMax = nullptr;

    wcout << L"\n--- DANH SÁCH GIAO DỊCH THÁNG 12/2024 ---" << endl;
    for (auto gd : ds) {
        if (gd->GetLoai() == 1) c1++;
        if (gd->GetLoai() == 2) {
            c2++;
            if (!nhaPhoMax || gd->ThanhTien() > nhaPhoMax->ThanhTien()) nhaPhoMax = gd;
        }
        if (gd->GetLoai() == 3) {
            c3++;
            tongCH += gd->ThanhTien();
        }
        
        // Xuất danh sách tháng 12/2024
        if (gd->GetThang() == 12 && gd->GetNam() == 2024) {
            gd->Xuat(); wcout << endl;
        }
    }

    wcout << L"\nSố lượng: Đất (" << c1 << L"), Nhà phố (" << c2 << L"), Căn hộ (" << c3 << L")";
    if (c3 > 0) wcout << L"\nTrung bình tiền Căn hộ: " << (long long)(tongCH / c3);
    if (nhaPhoMax) wcout << L"\nNhà phố giá cao nhất: " << nhaPhoMax->ThanhTien();

    for (auto gd : ds) delete gd;
    system("pause");
    return 0;
}