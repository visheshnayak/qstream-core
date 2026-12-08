#include <iostream>

void modify(int *p, int& r) {
    *p = 50;
    r = 100;
}

int main() {
    int a = 10;
    int b = 20;

    modify(&a, b);
    std::cout << a << " " << b << "\n";

    const int* p1;
    int* const p2 = &b;
    const int* const p3 = nullptr;
    std::cout << "p2 " << p2 << " " << *p2 << "\n";

    p1 = &a;
    std::cout << p1 << " " << *p1 << "\n";
 
    const int val = 40;
    p1 = &val;
    std::cout << p1 << " " << *p1 << "\n";

    return 0;
}
