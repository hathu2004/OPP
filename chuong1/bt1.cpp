// Viết chương trình C++ thực hiện các yêu cầu sau đây:
// - Nhập dữ liệu cho các sinh viên (dùng cấu trúc danh sách liên kết đơn), các thông tin của sinh viên bao gồm: mã sinh viên, họ tên, lớp, điểm trung bình.
// - Chương trình có sử dụng toán tử new và delete.
// - In ra danh sách sinh viên có sắp xếp vị thứ theo điểm trung bình.

#include <iostream>
#include <string>
using namespace std;

// Cấu trúc sinh viên
struct SinhVien {
    string maSV;
    string hoTen;
    string lop;
    float diemTB;
};

// Node của danh sách liên kết đơn
struct Node {
    SinhVien data;
    Node* next;
};

// Hàm tạo node mới
Node* createNode(const SinhVien& sv) {
    Node* p = new Node;    // dùng new
    p->data = sv;
    p->next = nullptr;
    return p;
}

// Thêm node vào cuối danh sách
void addLast(Node*& head, const SinhVien& sv) {
    Node* p = createNode(sv);
    if (head == nullptr) {
        head = p;
        return;
    }
    Node* tmp = head;
    while (tmp->next != nullptr)
        tmp = tmp->next;
    tmp->next = p;
}

// Nhập thông tin sinh viên
SinhVien nhapSV() {
    SinhVien sv;
    cout << "Nhap ma SV: ";
    cin >> sv.maSV;

    cin.ignore();
    cout << "Nhap ho ten: ";
    getline(cin, sv.hoTen);

    cout << "Nhap lop: ";
    cin >> sv.lop;

    cout << "Nhap diem TB: ";
    cin >> sv.diemTB;

    return sv;
}

// Sắp xếp danh sách theo điểm trung bình (tăng dần)
void sortByDiemTB(Node*& head) {
    for (Node* p = head; p != nullptr; p = p->next) {
        for (Node* q = p->next; q != nullptr; q = q->next) {
            if (p->data.diemTB > q->data.diemTB) {
                swap(p->data, q->data);
            }
        }
    }
}

// In danh sách sinh viên
void printList(Node* head) {
    cout << "\n===== DANH SACH SINH VIEN =====\n";
    for (Node* p = head; p != nullptr; p = p->next) {
        cout << "Ma SV: " << p->data.maSV << "\n";
        cout << "Ho ten: " << p->data.hoTen << "\n";
        cout << "Lop: " << p->data.lop << "\n";
        cout << "Diem TB: " << p->data.diemTB << "\n";
        cout << "----------------------\n";
    }
}

// Giải phóng bộ nhớ
void freeList(Node*& head) {
    while (head != nullptr) {
        Node* tmp = head;
        head = head->next;
        delete tmp;     // dùng delete
    }
}

int main() {
    Node* head = nullptr;
    int n;

    cout << "Nhap so luong sinh vien: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "\nNhap sinh vien thu " << i + 1 << ":\n";
        SinhVien sv = nhapSV();
        addLast(head, sv);
    }

    // Sắp xếp theo điểm TB
    sortByDiemTB(head);

    // In danh sách
    printList(head);

    // Giải phóng bộ nhớ
    freeList(head);

    return 0;
}
