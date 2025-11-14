// Xây dựng lớp Stack cho ngăn xếp kiểu int. 
// Các hàm thành phần bao gồm: Hàm tạo mặc định, hàm hủy, hàm isEmpty() kiểm tra stack có rỗng không, 
//  hàm isFull() kiểm tra stack có đầy không, hàm push(), pop(), hàm in nội dung ngăn xếp. 
//  Sử dụng một mảng để thực hiện.

#include <iostream>
using namespace std;

class Stack {
private:
    int *arr;       // mảng lưu dữ liệu
    int top;        // chỉ số phần tử trên cùng
    int capacity;   // kích thước stack

public:
    // Hàm tạo mặc định
    Stack(int cap = 100) {
        capacity = cap;
        arr = new int[capacity];
        top = -1; // stack rỗng
    }

    // Hàm hủy
    ~Stack() {
        delete[] arr;
    }

    // Kiểm tra rỗng
    bool isEmpty() {
        return top == -1;
    }

    // Kiểm tra đầy
    bool isFull() {
        return top == capacity - 1;
    }

    // Thêm phần tử vào stack
    void push(int x) {
        if (isFull()) {
            cout << "Stack day, khong push duoc!\n";
            return;
        }
        arr[++top] = x;
    }

    // Lấy phần tử khỏi stack
    int pop() {
        if (isEmpty()) {
            cout << "Stack rong, khong pop duoc!\n";
            return -1; 
        }
        return arr[top--];
    }

    // In nội dung stack
    void print() {
        if (isEmpty()) {
            cout << "Stack rong!\n";
            return;
        }
        cout << "Noi dung Stack: ";
        for (int i = 0; i <= top; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};

// Ví dụ sử dụng
int main() {
    Stack st(5);

    st.push(10);
    st.push(20);
    st.push(30);

    st.print();

    cout << "Pop: " << st.pop() << endl;

    st.print();

    return 0;
}
