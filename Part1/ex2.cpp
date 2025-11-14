// Bài 2: Tạo class Ngay
// Thuộc tính: ngay, thang, nam.
// Constructor: kiểm tra ngày tháng năm hợp lệ (gợi ý: tháng 2 có 28 hoặc 29 ngày; tháng 4, 6, 9, 11 có 30 ngày; còn lại 31 ngày).
// Phương thức: toString() trả về chuỗi dạng dd/mm/yyyy.

#include <bits/stdc++.h>
using namespace std;

class Ngay {
private:
    int ngay;
    int thang;
    int nam;

    // Kiểm tra năm nhuận
    bool laNamNhuan(int y) {
        return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
    }

    // Số ngày tối đa trong tháng
    int soNgayTrongThang(int m, int y) {
        switch (m) {
            case 2: return laNamNhuan(y) ? 29 : 28;
            case 4: case 6: case 9: case 11: return 30;
            default: return 31;
        }
    }

public:
    // Constructor
    Ngay(int d, int m, int y) {
        if (y > 0 && m >= 1 && m <= 12 && d >= 1 && d <= soNgayTrongThang(m, y)) {
            this->ngay = d;
            this->thang = m;
            this->nam = y;
        } else {
            cout << "Ngay khong hop le, tu dong gan mac dinh 01/01/2025\n";
            this->ngay = 1;
            this->thang = 1;
            this->nam = 2025;
        }
    }

    // Method
    string toString() {
        string d = (ngay < 10 ? "0" : "") + to_string(ngay);
        string m = (thang < 10 ? "0" : "") + to_string(thang);
        string y = to_string(nam);
        return d + "/" + m + "/" + y;
    }
};

int main() {
    Ngay x(29, 2, 2025); 
    cout << x.toString() << endl;

    Ngay y(29, 2, 2024);
    cout << y.toString() << endl;

    return 0;
}
