// Bài 3: Tạo class TaiKhoan
// Thuộc tính: soTK, chuTK, soDu.
// Constructor: khởi tạo số dư mặc định = 0.
// Phương thức: napTien(double soTien), rutTien(double soTien) (kiểm tra số dư đủ mới cho rút).
// Phương thức: hienThi() in thông tin tài khoản.

#include <bits/stdc++.h>
using namespace std;

class TaiKhoan{
private:
    string soTK;
    string chuTK;
    double soDu;
public:
    //constructor
    TaiKhoan(string soTK, string chuTK){
        this->soDu =0;
        this->soTK=soTK;
        this->chuTK=chuTK;
    }
    //method
    void napTien(double soTien){
        soDu+=soTien;
    }
    void rutTien(double soTien){
        if(soDu>=soTien){
            soDu-=soTien;
        }else{
            cout<<"so du khong du"<<endl;
        }
    }
    void hienThi(){
        cout<<"so tai khoan: "<<soTK<<endl;
        cout<<"chu tai khoan: "<<chuTK<<endl;
        cout<<"so du: "<<soDu<<endl;
    }
};

int main(){
    TaiKhoan x("01234", "Mai");
    x.napTien(100);
    x.hienThi();
    x.rutTien(50);
    x.hienThi();
    x.rutTien(70);
    x.hienThi();
    return 0;
}