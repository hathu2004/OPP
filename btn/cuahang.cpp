#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// --------------------- LỚP SẢN PHẨM ---------------------
class SanPham {
public:
    int id;
    string ten;
    double gia;

    SanPham(int _id, string _ten, double _gia)
        : id(_id), ten(_ten), gia(_gia) {}
};

// --------------------- LỚP MẶT HÀNG TRONG GIỎ ---------------------
class MatHang {
public:
    SanPham sanPham;
    int soLuong;

    MatHang(SanPham sp, int sl = 1) : sanPham(sp), soLuong(sl) {}
};

// --------------------- LỚP GIỎ HÀNG ---------------------
class GioHang {
private:
    vector<MatHang> dsMatHang;

public:
    void themSanPham(const SanPham& sp, int soLuong = 1) {
        for (auto& mh : dsMatHang) {
            if (mh.sanPham.id == sp.id) {
                mh.soLuong += soLuong;
                cout << "Tang so luong san pham: " << sp.ten << " len " << mh.soLuong << "." << endl;
                return;
            }
        }
        dsMatHang.push_back(MatHang(sp, soLuong));
        cout << "Da them san pham: " << sp.ten << " vao gio hang." << endl;
    }

    void xoaSanPham(int id) {
        for (size_t i = 0; i < dsMatHang.size(); ++i) {
            if (dsMatHang[i].sanPham.id == id) {
                cout << "Da xoa san pham: " << dsMatHang[i].sanPham.ten << " khoi gio hang." << endl;
                dsMatHang.erase(dsMatHang.begin() + i);
                return;
            }
        }
        cout << "Khong tim thay san pham trong gio hang." << endl;
    }

    void hienThi() const {
        if (dsMatHang.empty()) {
            cout << "Gio hang hien dang trong." << endl;
            return;
        }

        cout << "--- Gio hang hien tai ---" << endl;
        cout << left << setw(5) << "ID"
             << setw(25) << "Ten san pham"
             << setw(10) << "So luong"
             << setw(12) << "Don gia"
             << setw(12) << "Thanh tien" << endl;
        cout << string(65, '-') << endl;

        double tongTien = 0;
        for (const auto& mh : dsMatHang) {
            double thanhTien = mh.soLuong * mh.sanPham.gia;
            tongTien += thanhTien;
            cout << left << setw(5) << mh.sanPham.id
                 << setw(25) << mh.sanPham.ten
                 << setw(10) << mh.soLuong
                 << setw(12) << mh.sanPham.gia
                 << setw(12) << thanhTien << endl;
        }
        cout << "Tong tien: " << fixed << setprecision(2) << tongTien << " VND" << endl;
    }

    double tinhTongTien() const {
        double tong = 0;
        for (const auto& mh : dsMatHang)
            tong += mh.sanPham.gia * mh.soLuong;
        return tong;
    }

    void xoaTatCa() { dsMatHang.clear(); }

    bool rong() const { return dsMatHang.empty(); }

    vector<MatHang> layDanhSach() const { return dsMatHang; }
};

// --------------------- LỚP ĐƠN HÀNG ---------------------
class DonHang {
public:
    vector<MatHang> dsMatHang;
    double tongTien;

    DonHang(const vector<MatHang>& mh, double tt)
        : dsMatHang(mh), tongTien(tt) {}

    void hienThi() const {
        cout << "--- Don hang ---" << endl;
        for (const auto& mh : dsMatHang) {
            cout << mh.sanPham.ten << " x" << mh.soLuong
                 << " = " << mh.sanPham.gia * mh.soLuong << " VND" << endl;
        }
        cout << "Tong thanh toan: " << tongTien << " VND" << endl;
    }
};

// --------------------- HÀM MAIN ---------------------
int main() {
    vector<SanPham> danhSachSanPham = {
        {1, "Ban phim co", 750000},
        {2, "Chuot khong day", 350000},
        {3, "Tai nghe Bluetooth", 550000},
        {4, "Man hinh 24 inch", 2900000},
        {5, "USB 32GB", 120000}
    };

    GioHang gioHang;
    vector<DonHang> danhSachDonHang;

    int luaChon;

    do {
        cout << "\n------ MENU ------" << endl;
        cout << "1. Xem danh sach san pham" << endl;
        cout << "2. Them san pham vao gio" << endl;
        cout << "3. Xoa san pham khoi gio" << endl;
        cout << "4. Xem gio hang" << endl;
        cout << "5. Thanh toan" << endl;
        cout << "6. Xem don hang" << endl;
        cout << "0. Thoat" << endl;
        cout << "------------------" << endl;
        cout << "Nhap lua chon: ";
        cin >> luaChon;

        if (luaChon == 1) {
            cout << "--- Danh sach san pham ---" << endl;
            for (const auto& sp : danhSachSanPham)
                cout << left << setw(5) << sp.id
                     << setw(25) << sp.ten
                     << fixed << setprecision(2) << sp.gia << " VND" << endl;

        } else if (luaChon == 2) {
            cout << "Nhap cac ID san pham can them (ket thuc bang 0): ";
            int id;
            while (true) {
                cin >> id;
                if (id == 0) break;
                bool found = false;
                for (const auto& sp : danhSachSanPham) {
                    if (sp.id == id) {
                        gioHang.themSanPham(sp);
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "Khong tim thay san pham co ID " << id << endl;
            }

        } else if (luaChon == 3) {
            cout << "Nhap ID san pham can xoa: ";
            int id; cin >> id;
            gioHang.xoaSanPham(id);

        } else if (luaChon == 4) {
            gioHang.hienThi();

        } else if (luaChon == 5) {
            if (gioHang.rong()) {
                cout << "Gio hang trong, khong the thanh toan." << endl;
            } else {
                double tong = gioHang.tinhTongTien();
                danhSachDonHang.push_back(DonHang(gioHang.layDanhSach(), tong));
                cout << "Thanh toan thanh cong! Tong tien: " << tong << " VND" << endl;
                gioHang.xoaTatCa();
            }

        } else if (luaChon == 6) {
            if (danhSachDonHang.empty()) {
                cout << "Chua co don hang nao." << endl;
            } else {
                for (size_t i = 0; i < danhSachDonHang.size(); ++i) {
                    cout << "\nDon hang #" << i + 1 << endl;
                    danhSachDonHang[i].hienThi();
                }
            }

        } else if (luaChon != 0) {
            cout << "Lua chon khong hop le!" << endl;
        }

    } while (luaChon != 0);

    cout << "Cam on ban da su dung chuong trinh!" << endl;
    return 0;
}
