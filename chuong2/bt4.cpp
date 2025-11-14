// Xây dựng lớp Sinhvien để quản lý họ tên sinh viên, năm sinh, điểm thi 9 môn học của các sinh viên. Cho biết sinh viên nào được làm khóa luận tốt nghiệp, bao nhiêu sinh viên thi tốt nghiệp, bao nhiêu sinh viên thi lại, tên môn thi lại. Tiêu chuẩn để xét như sau:

//     Sinh viên làm khóa luận phải có điểm trung bình từ 7 trở lên, trong đó không có môn nào dưới 5.
//     Sinh viên thi tốt nghiệp khi điểm trung bình nhỏ hơn 7 và điểm các môn không dưới 5.
//     Sinh viên thi lại môn dưới 5.

#include <iostream>
#include <string>
using namespace std;

class SinhVien {
private:
    string hoTen;
    int namSinh;
    float diem[9];

public:
    // ===== Nhập dữ liệu =====
    void nhap() {
        cin.ignore();
        cout << "Nhap ho ten: ";
        getline(cin, hoTen);

        cout << "Nhap nam sinh: ";
        cin >> namSinh;

        cout << "Nhap diem 9 mon:\n";
        for (int i = 0; i < 9; i++) {
            cout << "  Mon " << i + 1 << ": ";
            cin >> diem[i];
        }
    }

    // ===== Tính điểm trung bình =====
    float diemTB() const {
        float sum = 0;
        for (int i = 0; i < 9; i++) sum += diem[i];
        return sum / 9.0;
    }

    // ===== Kiểm tra có môn dưới 5 =====
    bool coMonThiLai() const {
        for (int i = 0; i < 9; i++)
            if (diem[i] < 5)
                return true;
        return false;
    }

    // ===== Liệt kê các môn thi lại =====
    void inMonThiLai() const {
        for (int i = 0; i < 9; i++)
            if (diem[i] < 5)
                cout << "  Mon " << i + 1 << " (diem = " << diem[i] << ")\n";
    }

    // ===== Xét đối tượng =====
    bool duocLamKhoaLuan() const {
        if (diemTB() >= 7)
            return !coMonThiLai();  // không có môn dưới 5
        return false;
    }

    bool thiTotNghiep() const {
        if (diemTB() < 7 && !coMonThiLai())
            return true;
        return false;
    }

    bool thiLai() const {
        return coMonThiLai();
    }

    // ===== In thông tin =====
    void print() const {
        cout << "Ho ten: " << hoTen << "\n";
        cout << "Nam sinh: " << namSinh << "\n";
        cout << "Diem TB: " << diemTB() << "\n";
    }

    string getName() const { return hoTen; }
};


// =================== CHƯƠNG TRÌNH CHÍNH ===================
int main() {
    int n;
    cout << "Nhap so sinh vien: ";
    cin >> n;

    SinhVien* ds = new SinhVien[n];

    cout << "\n=== NHAP DANH SACH SINH VIEN ===\n";
    for (int i = 0; i < n; i++) {
        cout << "\nSinh vien thu " << i + 1 << ":\n";
        ds[i].nhap();
    }

    cout << "\n=== KET QUA XET TOT NGHIEP ===\n";

    int countKhoaLuan = 0, countThiTN = 0, countThiLai = 0;

    for (int i = 0; i < n; i++) {
        cout << "\nSinh vien: " << ds[i].getName() << endl;

        if (ds[i].duocLamKhoaLuan()) {
            cout << "  → Duoc lam khoa luan tot nghiep.\n";
            countKhoaLuan++;
        }
        else if (ds[i].thiTotNghiep()) {
            cout << "  → Thi tot nghiep.\n";
            countThiTN++;
        }
        else if (ds[i].thiLai()) {
            cout << "  → Thi lai cac mon:\n";
            ds[i].inMonThiLai();
            countThiLai++;
        }
    }

    cout << "\n=== THONG KE ===\n";
    cout << "So sinh vien lam khoa luan: " << countKhoaLuan << endl;
    cout << "So sinh vien thi tot nghiep: " << countThiTN << endl;
    cout << "So sinh vien thi lai: " << countThiLai << endl;

    delete[] ds;
    return 0;
}
