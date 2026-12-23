#include <iostream>
#include <set>
using namespace std;

int main() {
    const int an = 5, bn = 4;
    int a[an], b[bn];
    long long prodA = 1, prodB = 1;

    for (int i = 0; i < an; i++) {
        cin >> a[i];
        prodA = prodA * a[i];
    }
    for (int i = 0; i < bn; i++) {
        cin >> b[i];
        prodB = prodB * b[i];
    }

    if (prodA <= prodB) {
        for (int i = 0; i < an; i++) {
            cout << a[i] << " ";
        }
        cout << endl;
        for (int i = 0; i < bn; i++) {
            cout << b[i] << " ";
        }
    }
    else {
        for (int i = 0; i < bn; i++) {
            cout << b[i] << " ";
        }
        cout << endl;
        for (int i = 0; i < an; i++) {
            cout << a[i] << " ";
        }
    }

    return 0;
}

//int main() {
//    set<int> A, B, C;
//    int n, x;
//
//    cin >> n;
//    for (int i = 0; i < n; i++) {
//        cin >> x;
//        A.insert(x);
//    }
//
//    cin >> n;
//    for (int i = 0; i < n; i++) {
//        cin >> x;
//        B.insert(x);
//    }
//
//    for (int x : A) {
//        if (B.count(x) == 1 && x % 3 == 0) {
//            C.insert(x);
//        }
//    }
//
//    if (C.empty()) {
//        cout << "empty set";
//    } else {
//        for (int x : C) {
//            cout << x << " ";
//        }
//    }
//
//    return 0;
//}