// Nhân viên trong một cơ quan được lĩnh lương theo các dạng khác nhau. Dạng người lao động hưởng lương từ ngân sách Nhà nước gọi là cán bộ, công chức (dạng biên chế). Dạng người lao động lĩnh lương từ ngân sách của cơ quan gọi là người làm hợp đồng. Như vậy hệ thống có hai đối tượng: biên chế và hợp đồng.

//     Hai loại đối tượng này có đặc tính chung là viên chức làm việc cho cơ quan. Từ đây có thể tạo nên lớp cơ sở để quản lý một viên chức (lớp Nguoi) bao gồm mã số, họ tên, lương.
//     Hai lớp kế thừa từ lớp cơ sở trên:
//         Lớp Bienche gồm các thuộc tính: hệ số lương, tiền phụ cấp chức vụ.
//         Lớp Hopdong gồm các thuộc tính: tiền công lao động, số ngày làm việc trong tháng, hệ số vượt giờ.
//     Hãy thiết kế các lớp trên và viết chương trình minh họa.

#include <iostream>
#include <string>
using namespace std;

//========================================
// Lớp cơ sở Nguoi
//========================================
class Nguoi {
protected:
    string maSo;
    string hoTen;
    double luong; // lương cuối cùng

public:
    Nguoi() : maSo(""), hoTen(""), luong(0) {}
    Nguoi(string ms, string ht) : maSo(ms), hoTen(ht), luong(0) {}

    virtual void nhap() {
        cout << "Nhap ma so: ";
        cin >> maSo;
        cin.ignore(); // bỏ ký tự '\n'
        cout << "Nhap ho ten: ";
        getline(cin, hoTen);
    }

    virtual void xuat() {
        cout << "Ma so: " << maSo << ", Ho ten: " << hoTen
             << ", Luong: " << luong << endl;
    }

    virtual void tinhLuong() = 0; // hàm ảo thuần
};

//========================================
// Lớp Bienche
//========================================
class Bienche : public Nguoi {
private:
    double heSoLuong;
    double phuCapChucVu;

public:
    Bienche() : Nguoi(), heSoLuong(0), phuCapChucVu(0) {}

    void nhap() override {
        Nguoi::nhap();
        cout << "Nhap he so luong: ";
        cin >> heSoLuong;
        cout << "Nhap phu cap chuc vu: ";
        cin >> phuCapChucVu;
    }

    void tinhLuong() override {
        luong = heSoLuong * 1500000 + phuCapChucVu; // ví dụ lương cơ bản 1.500.000
    }

    void xuat() override {
        cout << "[Bien che] ";
        Nguoi::xuat();
    }
};

//========================================
// Lớp Hopdong
//========================================
class Hopdong : public Nguoi {
private:
    double tienCong;
    int soNgayLam;
    double heSoVuotGio;

public:
    Hopdong() : Nguoi(), tienCong(0), soNgayLam(0), heSoVuotGio(0) {}

    void nhap() override {
        Nguoi::nhap();
        cout << "Nhap tien cong 1 ngay: ";
        cin >> tienCong;
        cout << "Nhap so ngay lam viec trong thang: ";
        cin >> soNgayLam;
        cout << "Nhap he so vuot gio: ";
        cin >> heSoVuotGio;
    }

    void tinhLuong() override {
        luong = tienCong * soNgayLam + heSoVuotGio * 200000; // ví dụ 200k cho mỗi đơn vị vượt giờ
    }

    void xuat() override {
        cout << "[Hop dong] ";
        Nguoi::xuat();
    }
};

//========================================
// Hàm main minh họa
//========================================
int main() {
    cout << "Nhap thong tin Bien che:\n";
    Bienche bc;
    bc.nhap();
    bc.tinhLuong();

    cout << "\nNhap thong tin Hop dong:\n";
    Hopdong hd;
    hd.nhap();
    hd.tinhLuong();

    cout << "\n=== Thong tin nhan vien ===\n";
    bc.xuat();
    hd.xuat();

    return 0;
}
