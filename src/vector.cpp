#include "vector.h"

void vector_test() {
    // ctor test
    MyVector<int> a, b, c;
    b = c;
    MyVector<int> d = c;
    MyVector<int> e = std::move(c);
    b = std::move(b);
}