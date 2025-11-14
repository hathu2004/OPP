// Xây dựng lớp thời gian Time. Dữ liệu thành phần bao gồm giờ, phút giây.
//  Các hàm thành phần bao gồm: hàm tạo, hàm truy cập dữ liệu, hàm normalize() 
//  để chuẩn hóa dữ liệu nằm trong khoảng quy định của giờ (0 £ giờ < 24) , phút (0 £ phút <60), giây (0 £ giây <60), 
//  hàm advance(int h, int m, int s) để tăng thời gian hiện hành của đối tượng đang tồn tại, hàm reset(int h, int m, int s) 
//  để chỉnh lại thời gian hiện hành của một đối tượng đang tồn tại và một hàm print() để hiển thị dữ liệu.

#include <iostream>
#include <iomanip>
using namespace std;

class Time {
private:
    int hour;
    int minute;
    int second;

public:
    // Hàm tạo mặc định
    Time() : hour(0), minute(0), second(0) {}

    // Hàm tạo có tham số
    Time(int h, int m, int s) : hour(h), minute(m), second(s) {
        normalize();
    }

    // Các hàm truy cập
    int getHour() const { return hour; }
    int getMinute() const { return minute; }
    int getSecond() const { return second; }

    // Hàm chuẩn hóa thời gian
    void normalize() {
        // Chuẩn hóa giây
        if (second >= 60 || second < 0) {
            minute += second / 60;
            second = second % 60;
            if (second < 0) {
                second += 60;
                minute--;
            }
        }

        // Chuẩn hóa phút
        if (minute >= 60 || minute < 0) {
            hour += minute / 60;
            minute = minute % 60;
            if (minute < 0) {
                minute += 60;
                hour--;
            }
        }

        // Chuẩn hóa giờ
        if (hour >= 24 || hour < 0) {
            hour = hour % 24;
            if (hour < 0) hour += 24;
        }
    }

    // Tăng thời gian thêm h, m, s
    void advance(int h, int m, int s) {
        hour += h;
        minute += m;
        second += s;
        normalize();
    }

    // Reset lại thời gian
    void reset(int h, int m, int s) {
        hour = h;
        minute = m;
        second = s;
        normalize();
    }

    // In thời gian
    void print() const {
        cout << setw(2) << setfill('0') << hour << ":"
             << setw(2) << setfill('0') << minute << ":"
             << setw(2) << setfill('0') << second << endl;
    }
};

// ===========================
// Chương trình kiểm tra lớp Time
// ===========================
int main() {
    Time t1(25, 120, 90);   // Tự normalize
    cout << "Thoi gian ban dau t1: ";
    t1.print();

    t1.advance(1, 45, 75);   // Tăng thời gian
    cout << "Sau advance(1, 45, 75): ";
    t1.print();

    t1.reset(10, 59, 80);   // Reset
    cout << "Sau reset(10, 59, 80): ";
    t1.print();

    return 0;
}
