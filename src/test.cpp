#include <iostream>
#include "vector.h"

using namespace std;

class Test {
public:
    int* array = nullptr;
    int n;
    Test(Test&& t) : n(t.n) {
        t.array = nullptr; t.n = 0;

        cout << "MOVE DONE!" << endl;
    }

    Test() {
        cout << "CONSTUCTING..." << endl;
        array = new int[5];
        n = 0;
    }

    Test(int size) {
        array = new int[size];
        n = 0;
    }

    Test(const Test& t) : array(new int[t.n]), n(t.n) {
        for(int i = 0; i<n; i++) {
            array[i] = t.array[i]; // copy example
        }

        cout << "COPY DONE!" << endl;
    }

    ~Test() {
        delete[] array;
    }
};
int main() {
    vector_test();
}
