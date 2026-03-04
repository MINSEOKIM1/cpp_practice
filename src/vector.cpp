#include "vector.h"

using namespace std;

void vector_test() {
    // ctor test
    MyVector<int> a, b, c;
    b = c;
    MyVector<int> d = c;
    MyVector<int> e = std::move(c);
    b = std::move(b);
    a.push_back(5);
    a.push_back(2);
    a.push_back(55);

    cout << a[0] << endl;
    cout << a[1] << endl;
    cout << a[2] << endl;
    cout << a.size() << endl;
    cout << a.capacity() << endl;
}