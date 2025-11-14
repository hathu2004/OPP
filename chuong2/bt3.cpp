// Thực hiện một lớp String. Mỗi đối tượng của lớp sẽ đại diện một chuỗi ký tự. 
// Những thành phần dữ liệu là chiều dài chuỗi, và chuỗi ký tự.
//  Các hàm thành phần bao gồm: hàm tạo, hàm nhập chuỗi, hàm hiển thị chuỗi, 
//  hàm character(int i) trả về một ký tự trong chuỗi được chỉ định bằng tham số i.

#include <iostream>
#include <cstring>
using namespace std;

class String {
private:
    int length;      // độ dài chuỗi
    char* str;       // mảng ký tự (mảng động)

public:
    // ----------- HÀM TẠO MẶC ĐỊNH -----------
    String() {
        length = 0;
        str = new char[1];
        str[0] = '\0';
    }

    // ----------- HÀM TẠO SAO CHÉP -----------
    String(const String& other) {
        length = other.length;
        str = new char[length + 1];
        strcpy(str, other.str);
    }

    // ----------- HÀM HỦY -----------
    ~String() {
        delete[] str;
    }

    // ----------- HÀM NHẬP CHUỖI -----------
    void input() {
        char temp[1000];
        cout << "Nhap chuoi: ";
        cin.ignore();
        cin.getline(temp, 1000);

        // xóa chuỗi cũ
        delete[] str;

        // cấp phát mới
        length = strlen(temp);
        str = new char[length + 1];
        strcpy(str, temp);
    }

    // ----------- HÀM HIỂN THỊ CHUỖI -----------
    void print() const {
        cout << str << endl;
    }

    // ----------- TRẢ VỀ KÝ TỰ TẠI VỊ TRÍ i -----------
    char character(int i) const {
        if (i < 0 || i >= length) {
            cout << "Vi tri khong hop le!" << endl;
            return '\0';
        }
        return str[i];
    }

    // ----------- LẤY ĐỘ DÀI -----------
    int getLength() const {
        return length;
    }
};



// ====================== MAIN KIỂM TRA ======================
int main() {
    String s;

    cout << "Nhap chuoi:\n";
    s.input();

    cout << "\nChuoi vua nhap: ";
    s.print();

    int pos;
    cout << "\nNhap vi tri ky tu muon lay: ";
    cin >> pos;

    char c = s.character(pos);
    if (c != '\0')
        cout << "Ky tu tai vi tri " << pos << ": " << c << endl;

    return 0;
}
