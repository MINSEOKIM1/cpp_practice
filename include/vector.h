#include <iostream>
#include <cstddef>


/*
First attempt...

I'm gonna make MyVector class "without allocator version" and see what happen...
*/
template <typename T>
class MyVector 
{
private:
    T* _array;
    
    std::size_t _size;
    std::size_t _capacity;

public:
    MyVector();
    ~MyVector();
    MyVector(const MyVector&);

    /*
    Copy assignment operator. 
    Replaces the contents with a copy of the contents of other.
    */
    MyVector& operator=(const MyVector&);
    
    /*
    Move assignment operator. 
    Replaces the contents with those of other using move semantics 
    (i.e. the data in other is moved from other into this container). 

    other is in a valid but unspecified state afterwards.
    */
    MyVector& operator=(MyVector&&);

    MyVector(MyVector&&);

    /*
    Exchanges the contents and capacity of the container with 
    those of other. Does not invoke any move, copy, or swap 
    operations on individual elements.

    All iterators and references remain valid. 
    The end() iterator is invalidated.
    */
    void swap(MyVector&);


    /*
    Erases all elements from the container. 
    After this call, size() returns zero.

    Invalidates any references, pointers, 
    and iterators referring to contained elements. 
    
    Any past-the-end iterators are also invalidated.

    capacity value dosen't change after clear
    */
    void clear();


    /*
    Replaces the contents with count copies of value value.
    */
    void assign(std::size_t, const T&);

    /*
    Increase the capacity of the vector 
    (the total number of elements that the vector can hold without requiring reallocation) 
    to a value that's greater or equal to new_cap.
    
    If new_cap is greater than the current capacity(), 
    new storage is allocated, otherwise the function does nothing.
    */
    void reserve(std::size_t);

    /*
    Requests the removal of unused capacity.

    It is a non-binding request to reduce capacity() to size(). 
    It depends on the implementation whether the request is fulfilled.

    If reallocation occurs, all iterators (including the end() iterator) 
    and all references to the elements are invalidated. 
    
    If no reallocation occurs, no iterators or references are invalidated.
    */
    void shrink_to_fit();

    /*
    Erases the specified elements from the container.

    1) Removes the element at pos.
    2) Removes the elements in the range [first, last).
    Iterators (including the end() iterator) and 
    references to the elements at or after the point of the erase are invalidated.

    The iterator pos must be valid and dereferenceable. 
    Thus the end() iterator (which is valid, but is not dereferenceable) 
    cannot be used as a value for pos.

    The iterator first does not need to be dereferenceable 
    if first == last: erasing an empty range is a no-op.
    */

    T* erase(T*);
    T* erase(T*, T*);

    /*
    Appends a copy of value to the end of the container.

    If after the operation the new size() is greater than old capacity() 
    a reallocation takes place, in which case all iterators (including the end() iterator) 
    and all references to the elements are invalidated. 
    
    Otherwise only the end() iterator is invalidated.
    */
    void push_back(const T&);
    void push_back(T&&);

    /*
    Appends a new element to the end of the container. 
    The element is constructed through std::allocator_traits::construct, 
    which typically uses placement new to construct the element in-place 
    at the location provided by the container. 

    << but I don't know if I'm gonna use allocator? or just simple placement new...

    The arguments args... are forwarded to the constructor as std::forward<Args>(args)....

    If after the operation the new size() is greater than old capacity() 
    a reallocation takes place, in which case all iterators (including the end() iterator) 
    and all references to the elements are invalidated. 
    
    Otherwise only the end() iterator is invalidated.
    */
    template<class... Args>
    void emplace_back(Args&&...);

    /*
    Inserts elements at the specified location in the container.

        1) Inserts a copy of value before pos.
            If any of the following conditions is satisfied, the behavior is undefined:
            T is not CopyInsertable into vector.
            (since C++11)
            T is not CopyAssignable.
        2) Inserts value before pos, possibly using move semantics.
            If any of the following conditions is satisfied, the behavior is undefined:
            T is not MoveInsertable into vector.
            T is not MoveAssignable.
        3) Inserts count copies of the value before pos.
    */
    T* insert(T*, const T&);
    T* insert(T*, T&&);
    T* insert(T*, std::size_t, const T&);

    /*
    Inserts a new element into the container directly before pos.

    The element is constructed through std::allocator_traits::construct, 
    which typically uses placement new to construct the element in-place 
    at a location provided by the container. 
    However, if the required location has been occupied by an existing element, 
    the inserted element is constructed at another location at first, 
    and then move assigned into the required location.

    The arguments args... are forwarded to the constructor as std::forward<Args>(args).... args... may directly or indirectly refer to a value in the container.

    If after the operation the new size() is greater than old capacity() 
    a reallocation takes place, in which case all iterators (including the end() iterator) 
    and all references to the elements are invalidated. 
    
    Otherwise, only the iterators and references before the insertion point remain valid.
    */
    template<class... Args>
    T* emplace(T*, Args&&...);


    /*
    Resizes the container to contain count elements:

    If count is equal to the current size, does nothing.
    If the current size is greater than count, the container is reduced to its first count elements.
    If the current size is less than count, then:
        1) Additional copies of T()(until C++11)default-inserted elements(since C++11) are appended.
        2) Additional copies of value are appended.
    */
    void resize(std::size_t);
    void resize(std::size_t, const T&);


    /*
    Removes the last element of the container.

    If empty() is true, the behavior is undefined.
    (until C++26)


    If empty() is true:
        If the implementation is hardened, a contract violation occurs. 
        Moreover, if the contract-violation handler returns under “observe” evaluation semantic, the behavior is undefined.
        If the implementation is not hardened, the behavior is undefined.
    (since C++26)

    Iterators and references to the last element are invalidated. The end() iterator is also invalidated.
    */
    void pop_back();

    
    // Element Access!
    const T& at(std::size_t) const;
    const T& operator[](std::size_t) const;
    const T& front() const;
    const T& back() const;
    const T* data() const;

    // iterators!
    const T* begin() const;
    const T* end() const;
    // const reverse_iterator<iterator> rbegin() const;
    // const reverse_iterator<iterator> rend() const;

    // capacity
    bool empty() const;
    std::size_t size() const;
    std::size_t max_size() const;
    std::size_t capacity() const;
};

void vector_test();

template <typename T>
MyVector<T>::MyVector() {
    _array = nullptr;
    _size = 0; 
    _capacity = 0;
}

template <typename T>
MyVector<T>::~MyVector() {
    if (_capacity > 0) {
        for (std::size_t i = 0; i<_size; i++) _array[i].~T();
        ::operator delete(_array);
        _size = 0;
        _capacity = 0;
    }
}

template <typename T>
MyVector<T>::MyVector(const MyVector<T>& other) {
    // 메모리 할당
    T* new_array = static_cast<T*>(::operator new(sizeof(T) * other._capacity));

    for (std::size_t i = 0; i<other._size; i++) {
        // 각 원소마다 복사 생성자 호출
        new (new_array + i) T(other._array[i]); 
    }

    _array = new_array;
    _size = other._size;
    _capacity = other._capacity;
}

template <typename T>
MyVector<T>::MyVector(MyVector<T>&& other) {
    // 그냥 other 의 array 포인터 가져오기
    _array = other._array;
    other._array = nullptr;

    _size = other._size;
    _capacity = other._capacity;

    other._size = 0;
    other._capacity = 0;
}

template <typename T>
MyVector<T>& MyVector<T>::operator=(const MyVector<T>& other) {
    // 메모리 할당
    T* new_array = static_cast<T*>(::operator new(sizeof(T) * other._capacity));

    // 새로운 array 에 생성자 ㄱㄱ
    for (std::size_t i = 0; i<other._size; i++) {
        new (new_array + i) T(other._array[i]); 
    }

    // 원래 array 삭제
    for (std::size_t i = 0; i<_size; i++) {
        _array[i].~T();
    }

    ::operator delete(_array);

    _array = new_array;
    _size = other._size;
    _capacity = other._capacity;

    return *this;
}

template <typename T>
MyVector<T>& MyVector<T>::operator=(MyVector<T>&& other) {
    // 본인에게 본인
    if (this == &other) return *this;
    
    // 원래 array 삭제
    for (std::size_t i = 0; i<_size; i++) {
        _array[i].~T();
    }

    ::operator delete(_array);

    _array = other._array;
    _size = other._size;
    _capacity = other._capacity;

    other._array = nullptr;
    other._size = 0;
    other._capacity = 0;

    return *this;
}

template <typename T>
void MyVector<T>::swap(MyVector<T>& other) {
    T* tmp = other._array;
    std::size_t tmp_size = other._size;
    std::size_t tmp_capacity = other._capacity;

    other._array = _array;
    other._size = _size;
    other._capacity = _capacity;

    _array = tmp;
    _size = tmp_size;
    _capacity = tmp_capacity;
}
