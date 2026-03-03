#include <iostream>

using namespace std;

template <typename T>
class my_vector 
{
private:
    T* array;
    T* start;
    size_t size;
    size_t capacity;

public:
    my_vector();

    ~my_vector();

    my_vector(const my_vector&);
    my_vector& operator=(const my_vector&);

    my_vector(my_vector&&);
    my_vector& operator=(my_vector&&);

    void swap(my_vector&);
};