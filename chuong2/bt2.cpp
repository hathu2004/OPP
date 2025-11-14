// Xây dựng lớp Date. Dữ liệu thành phần bao gồm ngày, tháng, năm. Các hàm thành phần bao gồm: 

// - hàm tạo, 

// - hàm nhập dữ liệu, 

// - hàm normalize() để chuẩn hóa dữ liệu nằm trong khoảng quy định của ngày (1 <= ngày <=daysIn(tháng)), tháng (1 <= tháng <= 12), năm (năm >= 1), 

// - hàm daysIn(int) trả về số ngày trong tháng, 

// - hàm advance(int y, int m, int d) để tăng ngày hiện lên các năm y, tháng m, ngày d của đối tượng đang tồn tại, 

// - toán từ trừ tính số ngày giữa 2 mốc thời gian,

// - hàm reset(int y, int m, int d) để đặt lại ngày cho một đối tượng đang tồn tại và một hàm print() để hiển thị dữ liệu.

#include <iostream>
using namespace std;

class Date {
private:
    int day, month, year;

public:
    // ----------- HÀM KIỂM TRA NĂM NHUẬN -----------
    bool isLeap(int y) const {
        return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
    }

    // ----------- SỐ NGÀY CỦA MỘT THÁNG -----------
    int daysIn(int m, int y) const {
        switch (m) {
            case 1: case 3: case 5: case 7: case 8: case 10: case 12:
                return 30 + 1; // 31
            case 4: case 6: case 9: case 11:
                return 30;
            case 2:
                return isLeap(y) ? 29 : 28;
            default:
                return 0;
        }
    }

    // ----------- HÀM TẠO -----------
    Date() : day(1), month(1), year(1) {}

    Date(int d, int m, int y) : day(d), month(m), year(y) {
        normalize();
    }

    // ----------- HÀM NHẬP -----------
    void input() {
        cout << "Nhap ngay: ";
        cin >> day;
        cout << "Nhap thang: ";
        cin >> month;
        cout << "Nhap nam: ";
        cin >> year;
        normalize();
    }

    // ----------- CHUẨN HÓA DỮ LIỆU -----------
    void normalize() {
        if (year < 1) year = 1;

        // Chuẩn hóa tháng
        if (month < 1) month = 1;
        if (month > 12) {
            year += (month - 1) / 12;
            month = (month - 1) % 12 + 1;
        }

        // Chuẩn hóa ngày
        while (day > daysIn(month, year)) {
            day -= daysIn(month, year);
            month++;
            if (month > 12) {
                month = 1;
                year++;
            }
        }

        while (day < 1) {
            month--;
            if (month < 1) {
                month = 12;
                year--;
                if (year < 1) year = 1;
            }
            day += daysIn(month, year);
        }
    }

    // ----------- TĂNG NGÀY THÁNG NĂM -----------
    void advance(int y, int m, int d) {
        year += y;
        month += m;
        day += d;
        normalize();
    }

    // ----------- ĐẶT LẠI NGÀY THÁNG NĂM -----------
    void reset(int y, int m, int d) {
        year = y;
        month = m;
        day = d;
        normalize();
    }

    // ----------- CHUYỂN DATE → SỐ NGÀY ----------- 
    long long toDays() const {
        long long total = 0;

        // Cộng ngày của các năm trước
        for (int y = 1; y < year; y++) {
            total += isLeap(y) ? 366 : 365;
        }

        // Cộng ngày của các tháng trước
        for (int m = 1; m < month; m++) {
            total += daysIn(m, year);
        }

        // Cộng ngày hiện tại
        total += day;

        return total;
    }

    // ----------- TOÁN TỬ TRỪ -----------
    long long operator - (const Date& other) const {
        return llabs(toDays() - other.toDays());
    }

    // ----------- IN NGÀY THÁNG NĂM -----------
    void print() const {
        cout << day << "/" << month << "/" << year << endl;
    }
};



// ===================== MAIN KIỂM TRA =====================
int main() {
    Date d1(35, 15, 2023);  // Test normalize
    cout << "Ngay d1 sau normalize: ";
    d1.print();

    Date d2;
    d2.input();
    cout << "Ngay d2 vua nhap: ";
    d2.print();

    cout << "\nKhoang cach giua d1 va d2 (ngay): "
         << (d1 - d2) << endl;

    d1.advance(1, 13, 40);
    cout << "d1 sau advance: ";
    d1.print();

    d2.reset(1, 1, 2000);
    cout << "d2 sau reset: ";
    d2.print();

    return 0;
}
