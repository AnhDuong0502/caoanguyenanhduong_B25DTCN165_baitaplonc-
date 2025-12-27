#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class QuanLyDoiTuong {
public:
    virtual void hienThiDanhSach() const = 0;
    virtual void themMoiDoiTuong() = 0;
    virtual void xoaDoiTuong() = 0;
    virtual void capNhatDoiTuong() = 0;
    virtual ~QuanLyDoiTuong() = default; 
};
class LopHoc {
private:
    string maLopKyThu;
    string tenLopDocDao;
    string chuyenNganhSang;
    string phanLoaiMon; 
public:
    LopHoc() = default;
    LopHoc(string ma, string ten, string cn, string pl)
        : maLopKyThu(move(ma)), tenLopDocDao(move(ten)),
          chuyenNganhSang(move(cn)), phanLoaiMon(move(pl)) {}
    const string& layMaLop() const { return maLopKyThu; }
    void hienThiThongTin() const {
        cout << "Ma lop: " << maLopKyThu
             << " | Ten lop: " << tenLopDocDao
             << " | Chuyen nganh: " << chuyenNganhSang
             << " | Phan loai: " << phanLoaiMon << endl;
    }

    void capNhatThongTin() {
        cout << "Ten lop moi: "; getline(cin, tenLopDocDao);
        cout << "Chuyen nganh moi: "; getline(cin, chuyenNganhSang);
        cout << "Phan loai moi (CNTT/Ngoai ngu): "; getline(cin, phanLoaiMon);
    }

    friend class QuanLyLopHoc; 
};

class QuanLyLopHoc : public QuanLyDoiTuong {
private:
    static vector<LopHoc> danhSachLopBiMat;

public:
    void hienThiDanhSach() const override {
        if (danhSachLopBiMat.empty()) {
            cout << "=> Danh sach lop hoc trong veo!\n";
            return;
        }
        cout << "\n--- DANH SACH LOP HOC ---\n";
        for (const auto& lop : danhSachLopBiMat) {
            lop.hienThiThongTin();
        }
    }

    void themMoiDoiTuong() override {
        string ma, ten, cn, pl;
        cin.ignore();
        cout << "Nhap ma lop ky thu: "; getline(cin, ma);
        cout << "Nhap ten lop doc dao: "; getline(cin, ten);
        cout << "Nhap chuyen nganh sang: "; getline(cin, cn);
        do {
            cout << "Phan loai (CNTT/Ngoai ngu): "; getline(cin, pl);
            if (pl != "CNTT" && pl != "Ngoai ngu") {
                cout << "Chi duoc nhap CNTT hoac Ngoai ngu!\n";
            }
        } while (pl != "CNTT" && pl != "Ngoai ngu");

        danhSachLopBiMat.emplace_back(ma, ten, cn, pl);
        cout << "Them lop thanh cong!\n";
    }

    void xoaDoiTuong() override {
        string ma;
        cin.ignore();
        cout << "Nhap ma lop can xoa: "; getline(cin, ma);

        auto it = find_if(danhSachLopBiMat.begin(), danhSachLopBiMat.end(),
            [&ma](const LopHoc& l) { return l.layMaLop() == ma; });

        if (it != danhSachLopBiMat.end()) {
            danhSachLopBiMat.erase(it);
            cout << "Xoa lop thanh cong!\n";
        } else {
            cout << "Khong tim thay ma lop nay!\n";
        }
    }

    void capNhatDoiTuong() override {
        string ma;
        cin.ignore();
        cout << "Nhap ma lop can cap nhat: "; getline(cin, ma);

        auto it = find_if(danhSachLopBiMat.begin(), danhSachLopBiMat.end(),
            [&ma](const LopHoc& l) { return l.layMaLop() == ma; });

        if (it != danhSachLopBiMat.end()) {
            it->capNhatThongTin();
            cout << "Cap nhat lop thanh cong!\n";
        } else {
            cout << "Khong tim thay ma lop nay!\n";
        }
    }
};

vector<LopHoc> QuanLyLopHoc::danhSachLopBiMat;
class SinhVien {
private:
    string maSvBiAn;
    string tenSvKyQuac;
    string ngaySinhBiMat;
    string emailDocLa;
    string sdtThanMat;

public:
    SinhVien() = default;
    SinhVien(string ma, string ten, string ns, string em, string sdt)
        : maSvBiAn(move(ma)), tenSvKyQuac(move(ten)), ngaySinhBiMat(move(ns)),
          emailDocLa(move(em)), sdtThanMat(move(sdt)) {}

    const string& layMaSv() const { return maSvBiAn; }

    void hienThiThongTin() const {
        cout << "Ma SV: " << maSvBiAn
             << " | Ten: " << tenSvKyQuac
             << " | Ngay sinh: " << ngaySinhBiMat
             << " | Email: " << emailDocLa
             << " | SDT: " << sdtThanMat << endl;
    }

    void capNhatThongTin() {
        cout << "Ten moi: "; getline(cin, tenSvKyQuac);
        cout << "Ngay sinh moi: "; getline(cin, ngaySinhBiMat);
        cout << "Email moi: "; getline(cin, emailDocLa);
        cout << "SDT moi: "; getline(cin, sdtThanMat);
    }

    friend class QuanLySinhVien;
};

class QuanLySinhVien : public QuanLyDoiTuong {
private:
    static vector<SinhVien> danhSachSvKyBi;

public:
    void hienThiDanhSach() const override {
        if (danhSachSvKyBi.empty()) {
            cout << "=> Danh sach sinh vien trong veo!\n";
            return;
        }
        cout << "\n--- DANH SACH SINH VIEN ---\n";
        for (const auto& sv : danhSachSvKyBi) {
            sv.hienThiThongTin();
        }
    }

    void themMoiDoiTuong() override {
        string ma, ten, ns, em, sdt;
        cin.ignore();
        cout << "Nhap ma SV bi an: "; getline(cin, ma);
        cout << "Nhap ten SV ky quac: "; getline(cin, ten);
        cout << "Nhap ngay sinh bi mat: "; getline(cin, ns);
        cout << "Nhap email doc la: "; getline(cin, em);
        cout << "Nhap SDT than mat: "; getline(cin, sdt);

        danhSachSvKyBi.emplace_back(ma, ten, ns, em, sdt);
        cout << "Them sinh vien thanh cong!\n";
    }

    void xoaDoiTuong() override {
        string ma;
        cin.ignore();
        cout << "Nhap ma SV can xoa: "; getline(cin, ma);

        auto it = find_if(danhSachSvKyBi.begin(), danhSachSvKyBi.end(),
            [&ma](const SinhVien& sv) { return sv.layMaSv() == ma; });

        if (it != danhSachSvKyBi.end()) {
            danhSachSvKyBi.erase(it);
            cout << "Xoa sinh vien thanh cong!\n";
        } else {
            cout << "Khong tim thay ma SV nay!\n";
        }
    }

    void capNhatDoiTuong() override {
        string ma;
        cin.ignore();
        cout << "Nhap ma SV can cap nhat: "; getline(cin, ma);

        auto it = find_if(danhSachSvKyBi.begin(), danhSachSvKyBi.end(),
            [&ma](const SinhVien& sv) { return sv.layMaSv() == ma; });

        if (it != danhSachSvKyBi.end()) {
            it->capNhatThongTin();
            cout << "Cap nhat sinh vien thanh cong!\n";
        } else {
            cout << "Khong tim thay ma SV nay!\n";
        }
    }
};

vector<SinhVien> QuanLySinhVien::danhSachSvKyBi;
int main() {
    QuanLyDoiTuong* quanLyHienTai = nullptr;
    QuanLyLopHoc qlLop;
    QuanLySinhVien qlSv;

    int chonMenuTong, chonMenuCon;

    do {
        cout << "\n====== MENU TONG - RIKKEI EDU ======\n";
        cout << "1. Quan ly lop hoc\n";
        cout << "2. Quan ly sinh vien\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "Lua chon cua ban: ";
        cin >> chonMenuTong;

        if (chonMenuTong == 1) quanLyHienTai = &qlLop;
        else if (chonMenuTong == 2) quanLyHienTai = &qlSv;
        else if (chonMenuTong == 0) {
            cout << "Tam biet! Hen gap lai!\n";
            break;
        } else {
            cout << "Lua chon khong hop le!\n";
            continue;
        }

        do {
            cout << "\n--- MENU CON ---\n";
            cout << "1. Hien thi danh sach\n";
            cout << "2. Them moi\n";
            cout << "3. Xoa\n";
            cout << "4. Cap nhat\n";
            cout << "0. Quay lai menu tong\n";
            cout << "Lua chon: ";
            cin >> chonMenuCon;

            if (chonMenuCon == 1) quanLyHienTai->hienThiDanhSach();
            else if (chonMenuCon == 2) quanLyHienTai->themMoiDoiTuong();
            else if (chonMenuCon == 3) quanLyHienTai->xoaDoiTuong();
            else if (chonMenuCon == 4) quanLyHienTai->capNhatDoiTuong();
            else if (chonMenuCon == 0) break;
            else cout << "Lua chon khong hop le!\n";

        } while (true);

    } while (true);

    return 0;
}
