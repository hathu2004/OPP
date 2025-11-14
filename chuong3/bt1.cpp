// Viết chương trình dẫn xuất từ lớp stack từ bài tập 6 - Chương 2 để đổi một số nguyên dương sang hệ đếm bất kỳ.
#include <iostream>
using namespace std;

class Stack {
protected:
    int *arr;
    int top;
    int capacity;

public:
    Stack(int cap = 100) {
        capacity = cap;
        arr = new int[capacity];
        top = -1;
    }

    ~Stack() {
        delete[] arr;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == capacity - 1;
    }

    void push(int x) {
        if (isFull()) {
            cout << "Stack day, khong push duoc!\n";
            return;
        }
        arr[++top] = x;
    }

    int pop() {
        if (isEmpty()) {
            cout << "Stack rong, khong pop duoc!\n";
            return -1;
        }
        return arr[top--];
    }

    void print() {
        if (isEmpty()) {
            cout << "Stack rong!\n";
            return;
        }
        for (int i = 0; i <= top; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
};

///==============================================
///     LỚP DẪN XUẤT DÙNG ĐỂ CHUYỂN HỆ CƠ SỐ
///==============================================
class ConvertStack : public Stack {
public:
    ConvertStack(int cap = 100) : Stack(cap) {}

    // Hàm chuyển đổi số n sang base bất kỳ (2, 8, 16,...)
    void convert(int n, int base) {
        while (n > 0) {
            push(n % base);
            n /= base;
        }
    }

    // In ra kết quả theo đúng thứ tự
    void printResult(int base) {
        cout << "Ket qua he co so " << base << ": ";
        while (!isEmpty()) {
            int x = pop();
            if (x < 10)
                cout << x;
            else
                cout << char('A' + (x - 10));   // Hex: 10 -> A, 11 -> B ...
        }
        cout << endl;
    }
};

///==============================================
///                 HÀM MAIN
///==============================================
int main() {
    int n, base;
    cout << "Nhap so nguyen duong: ";
    cin >> n;
    cout << "Nhap he co so muon doi (2-16): ";
    cin >> base;

    if (n <= 0 || base < 2 || base > 16) {
        cout << "Gia tri khong hop le!\n";
        return 0;
    }

    ConvertStack cs;

    cs.convert(n, base);
    cs.printResult(base);

    return 0;
}
