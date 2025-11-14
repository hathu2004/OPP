// Viết chương trình thực hiện các yêu cầu sau đây:
// - Nhập dữ liệu cho các sinh viên (dùng mảng động), các thông tin của sinh viên bao gồm: mã sinh viên, họ tên, lớp, điểm trung bình.
// - Chương trình có sử dụng toán tử new và delete.
// - In ra danh sách sinh viên có sắp xếp vị thứ theo điểm trung bình.
// - In ra những sinh viên có điểm trung bình cao nhất.

#include <iostream>
#include <string>
using namespace std;

struct SinhVien {
    string maSV;
    string hoTen;
    string lop;
    float diemTB;
};

// Nhập 1 sinh viên
void nhapSinhVien(SinhVien &sv) {
    cout << "Nhap ma SV: ";
    cin >> sv.maSV;

    cin.ignore();
    cout << "Nhap ho ten: ";
    getline(cin, sv.hoTen);

    cout << "Nhap lop: ";
    cin >> sv.lop;

    cout << "Nhap diem trung binh: ";
    cin >> sv.diemTB;
}

// In 1 sinh viên
void inSinhVien(const SinhVien &sv) {
    cout << "Ma SV: " << sv.maSV << "\n";
    cout << "Ho ten: " << sv.hoTen << "\n";
    cout << "Lop: " << sv.lop << "\n";
    cout << "Diem TB: " << sv.diemTB << "\n";
    cout << "-----------------------\n";
}

// Sắp xếp tăng dần theo điểm TB
void sortByDiemTB(SinhVien* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i].diemTB > arr[j].diemTB) {
                swap(arr[i], arr[j]);
            }
        }
    }
}

// Tìm điểm trung bình cao nhất
float findMaxDiem(const SinhVien* arr, int n) {
    float maxD = arr[0].diemTB;
    for (int i = 1; i < n; i++) {
        if (arr[i].diemTB > maxD) {
            maxD = arr[i].diemTB;
        }
    }
    return maxD;
}

int main() {
    int n;
    cout << "Nhap so luong sinh vien: ";
    cin >> n;

    // Tạo mảng động
    SinhVien* arr = new SinhVien[n];

    // Nhập dữ liệu
    cout << "\n=== NHAP DANH SACH SINH VIEN ===\n";
    for (int i = 0; i < n; i++) {
        cout << "\nSinh vien thu " << i + 1 << ":\n";
        nhapSinhVien(arr[i]);
    }

    // Sắp xếp theo điểm TB
    sortByDiemTB(arr, n);

    // In danh sách
    cout << "\n=== DANH SACH SAU KHI SAP XEP ===\n";
    for (int i = 0; i < n; i++) {
        inSinhVien(arr[i]);
    }

    // Tìm sinh viên có điểm TB cao nhất
    float maxDiem = findMaxDiem(arr, n);

    cout << "\n=== SINH VIEN CO DIEM TRUNG BINH CAO NHAT ===\n";
    for (int i = 0; i < n; i++) {
        if (arr[i].diemTB == maxDiem) {
            inSinhVien(arr[i]);
        }
    }

    // Giải phóng bộ nhớ
    delete[] arr;

    return 0;
}
