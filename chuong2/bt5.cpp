// Viết chương trình thực hiện các yêu cầu sau đây:

//     Nhập dữ liệu cho các hóa đơn (dùng danh sách liên kết đơn), các thông tin của hóa đơn bao gồm: số hóa đơn, tên hàng, tiền bán.
//     Chương trình có sử dụng toán tử new và delete.
//     In ra danh sách hóa đơn có sắp xếp theo thứ tự giảm dần của tiền bán.
//     Cho biết tổng số hóa đơn và tổng số tiền bán.
#include <iostream>
#include <string>
using namespace std;

// ======================= KHAI BÁO NODE =========================
struct HoaDon {
    int soHD;
    string tenHang;
    double tienBan;
    HoaDon* next;
};

// ======================= HÀM THÊM CUỐI =========================
void addLast(HoaDon*& head, int soHD, string tenHang, double tienBan) {
    HoaDon* p = new HoaDon;
    p->soHD = soHD;
    p->tenHang = tenHang;
    p->tienBan = tienBan;
    p->next = nullptr;

    if (head == nullptr) {
        head = p;
        return;
    }

    HoaDon* temp = head;
    while (temp->next != nullptr)
        temp = temp->next;
    temp->next = p;
}

// ======================= HÀM IN DANH SÁCH =======================
void printList(HoaDon* head) {
    cout << "\nDanh sach hoa don:\n";
    while (head != nullptr) {
        cout << "So HD: " << head->soHD
             << " | Ten hang: " << head->tenHang
             << " | Tien ban: " << head->tienBan << endl;
        head = head->next;
    }
}

// ======================= HÀM SẮP XẾP GIẢM DẦN ==================
void sortDesc(HoaDon*& head) {
    for (HoaDon* i = head; i != nullptr && i->next != nullptr; i = i->next) {
        for (HoaDon* j = i->next; j != nullptr; j = j->next) {
            if (i->tienBan < j->tienBan) {
                // đổi dữ liệu
                swap(i->soHD, j->soHD);
                swap(i->tenHang, j->tenHang);
                swap(i->tienBan, j->tienBan);
            }
        }
    }
}

// ======================= HÀM ĐẾM & TỔNG TIỀN ====================
void thongKe(HoaDon* head, int& count, double& total) {
    count = 0;
    total = 0;
    while (head != nullptr) {
        count++;
        total += head->tienBan;
        head = head->next;
    }
}

// ======================= HÀM GIẢI PHÓNG BỘ NHỚ =================
void freeList(HoaDon*& head) {
    while (head != nullptr) {
        HoaDon* temp = head;
        head = head->next;
        delete temp;
    }
}

// ======================= HÀM MAIN ===============================
int main() {
    HoaDon* head = nullptr;
    int n;

    cout << "Nhap so luong hoa don: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        int soHD;
        string tenHang;
        double tienBan;

        cout << "\nNhap so hoa don: ";
        cin >> soHD;
        cin.ignore();

        cout << "Nhap ten hang: ";
        getline(cin, tenHang);

        cout << "Nhap tien ban: ";
        cin >> tienBan;

        addLast(head, soHD, tenHang, tienBan);
    }

    // Sắp xếp
    sortDesc(head);

    // In danh sách
    printList(head);

    // Thống kê
    int count;
    double total;
    thongKe(head, count, total);

    cout << "\nTong so hoa don: " << count;
    cout << "\nTong tien ban: " << total << endl;

    // Giải phóng bộ nhớ
    freeList(head);

    return 0;
}
