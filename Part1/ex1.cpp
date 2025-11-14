// Bài 1: Tạo class PhanSo
// Thuộc tính: tu (tử), mau (mẫu).
// Constructor: kiểm tra mẫu ≠ 0.
// Phương thức: rutGon() để rút gọn phân số (dùng gcd).
// Getter, Setter (setter mẫu phải ≠ 0).
// Phương thức: hienThi() in ra dạng tu/mau.

#include <bits/stdc++.h>
using namespace std;

class PhanSo {
private:
    int tu;
    int mau;

public:
    // Constructor
    PhanSo(int tu, int mau) {
        this->tu = tu;
        if (mau != 0) {
            this->mau = mau;
        } else {
            cout << "Mau phai khac 0, tu dong gan = 1" << endl;
            this->mau = 1;
        }
    }

    // Getter
    int getTu() {
        return tu;
    }

    int getMau() {
        return mau;
    }

    // Setter
    void setTu(int tu) {
        this->tu = tu;
    }

    void setMau(int mau) {
        if (mau != 0) {
            this->mau = mau;
        } else {
            cout << "Mau phai khac 0" << endl;
        }
    }

    //method
    void rutGon() {
        int gcd = __gcd(tu, mau); 
        tu /= gcd;
        mau /= gcd;
        if (mau < 0) { 
            tu = -tu;
            mau = -mau;
        }
    }

    void hienThi() {
        cout << tu << "/" << mau << endl;
    }
};

int main() {
    int a, b;
    cout << "Nhap tu va mau: ";
    cin >> a >> b;

    PhanSo x(a, b);
    cout << "Phan so ban dau: ";
    x.hienThi();

    x.rutGon();
    cout << "Phan so rut gon: ";
    x.hienThi();

    return 0;
}
