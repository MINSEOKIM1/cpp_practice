#include <iostream>
#include <utility>
#include <cstddef>

#define DEFAULT_CAPACITY 20

/*
First attempt...

I'm gonna make MyVector class "without allocator version" and see what happen...
*/
template <typename T>
class MyVector 
{
private:
    T* _array;

    T* _end;
    
    std::size_t _size;
    std::size_t _capacity;

    /*
    reallocation,
    */
    void reallocate(std::size_t);

    /*
    memory 할당이 되어 있긴 하냐
    */
    bool is_allocated();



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
    std::size_t capacity() const;
};

void vector_test();

template <typename T>
void MyVector<T>::reallocate(std::size_t new_capacity) {
    T* new_array = static_cast<T*>(::operator new(sizeof(T) * new_capacity));

    // 할당이 되어 있었다면
    if (_capacity != 0) {
        for (std::size_t i = 0; i<_size; i++) {
            // 모든 애들 move (move 구현되어 있음을 가정)
            new (new_array + i) T(std::move(_array[i]));
        }
    }

    for (std::size_t i = 0; i<_size; i++) {
        // 모든 애들 move (move 구현되어 있음을 가정)
        _array[i].~T();
    }       

    ::operator delete (_array);

    _array = new_array;
    _end = _array + _size;
    _capacity = new_capacity;
}

template <typename T>
bool MyVector<T>::is_allocated() {
    return _capacity != 0;
}

template <typename T>
MyVector<T>::MyVector() {
    _array = nullptr;
    _end = nullptr;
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
    _end = new_array + _size;
    _capacity = other._capacity;
}

template <typename T>
MyVector<T>::MyVector(MyVector<T>&& other) {
    // 그냥 other 의 array 포인터 가져오기
    _array = other._array;
    _end = other._end;
    other._array = nullptr;
    other._end = nullptr;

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
    _end = _array + _size;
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
    _end = other._end;
    _capacity = other._capacity;

    other._array = nullptr;
    other._end = nullptr;
    other._size = 0;
    other._capacity = 0;

    return *this;
}

template <typename T>
void MyVector<T>::swap(MyVector<T>& other) {
    T* tmp = other._array;
    std::size_t tmp_size = other._size;
    std::size_t tmp_capacity = other._capacity;
    T* tmp_end = other._end;

    other._array = _array;
    other._size = _size;
    other._capacity = _capacity;
    other._end = _end;

    _array = tmp;
    _size = tmp_size;
    _capacity = tmp_capacity;
    _end = tmp_end;
}


template <typename T>
void MyVector<T>::clear() {
    // 원래 array 삭제
    for (std::size_t i = 0; i<_size; i++) {
        _array[i].~T();
    }

    _size = 0;
    _end = _array;
}

template <typename T>
void MyVector<T>::assign(std::size_t count, const T& value) {
    // 필요 메모리가 더 필요하면 (count > _capacity) 추가로 할당해주기
        
    // 기존에 있는 것들 없애기 ~T
    // count 만큼 value 복사 생성해주기


    if (count > _capacity) {
        reallocate(count < _capacity * 2 ? _capacity * 2 : count * 2);
    }

    for (std::size_t i = 0; i<_size; i++) {
        _array[i].~T();
    }

    for (std::size_t i = 0; i<count; i++) {
        new (_array + i) T(value);
    }

    _size = count;
    _end = _array + count;
}

template <typename T>
void MyVector<T>::reserve(std::size_t value) {
    // value 가 _capacity 보다 큰지 확인
    // 크다면 새로운 메모리 추가로 할당해주기
    // 기존 _array 에 있던 애들 move 해주기
    // 기존 _array wldnjwnrl

    if (value <= _capacity) return;

    reallocate(value * 2);
}

template <typename T>
void MyVector<T>::shrink_to_fit() {
    // 일단 _end pointer 부터 + (_capacity - _size) 까지 다 메모리 free 해주면?
    // 그리고 _capacity 를 _size 로 설정

    reallocate(_size);
}

template <typename T>
T* MyVector<T>::erase(T* pos) {
    // 현재 _array 가지고 있냐? (실제 메모리 할당되어 있는지)
    // 일단 pos validation 부터 하고 (_array <=  pos <= _array + _size)
    // pos.~T 해야지 ㅇㅇ pos 이 후에 있는 애들을 당겨오기 (O(n) 시간)
    // _end 업데이트
    // _size 업데이트


    if (!is_allocated()) return nullptr;

    // pos validation
    if (pos < _array || pos >= _array + _size) return nullptr;

    pos->~T();

    for (T* ptr = pos + 1; ptr < _array + _size; ptr++) {
        *(ptr - 1) = *ptr;
    }

    _end = _end - 1;
    _size = _size - 1;

    return pos;
}

template <typename T>
T* MyVector<T>::erase(T* first, T* last) {
    // 현재 _array 가지고 있냐? (실제 메모리 할당되어 있는지)
    // 일단 pos validation 부터 하고 (_array <  pos < _array + _capacity)
    // [first ~ last) ~T 해도 되지 ㅇㅇ 이 후 [last, _end) 까지 당겨오기
    // _end 업데이트
    // _size 업데이트

    if (!is_allocated()) return nullptr;

    // pos validation
    if (first < _array || first >= _array + _size) return nullptr;
    if (last < _array || last >= _array + _size) return nullptr;

    for (T* ptr = first; ptr < last; ptr++) {
        ptr->~T();
    }

    std::size_t offset = (last - first);
    for (T* ptr = last; ptr < _array + _size; ptr++) {
        *(ptr - offset) = *ptr;
    }

    _end = _end - offset;
    _size = _size - offset;

    return first;
} 

template <typename T>
void MyVector<T>::push_back(const T& value) {
    // 현재 capacity 가 0 이라면... (최초 메모리 할당)
        // *** 최초 할당 *** 
        // capacity 를 DEFAULT_CAPACITY 만큼 메모리 할당
        // 그리고 _end 도 설정해주고 _array 와 같은 곳이지
    
    // 만약 _size == _capacity 라면...
        // *** 새로운 할당 ***
        // 메모리 재할당 (현재 _capacity * 2 만큼 새로이 할당해줘)
        // 그리고 _array 에 있는 애들 전부 move 해줘 새로운 곳으로
        // 그리고 현재 _array 메모리 해제 해주고
        // _array 를 새로운 메모리로 설정

    // 그 이 후, _end 에 푸시 T(value) 복사 생성 해주기
    // _size 업데이트, _end 업데이트

    if (!is_allocated()) 
        reallocate(DEFAULT_CAPACITY);

    if (_size == _capacity)
        reallocate(_capacity * 2);
    
    new (_end) T(value);
    _end = _end + 1;
    _size = _size + 1; 
}

template <typename T>
void MyVector<T>::push_back(T&& value) {
    // 현재 capacity 가 0 이라면... (최초 메모리 할당)
        // *** 최초 할당 *** 
        // capacity 를 DEFAULT_CAPACITY 만큼 메모리 할당
        // 그리고 _end 도 설정해주고 _array 와 같은 곳이지
    
    // 만약 _size == _capacity 라면...
        // *** 새로운 할당 ***
        // 메모리 재할당 (현재 _capacity * 2 만큼 새로이 할당해줘)
        // 그리고 _array 에 있는 애들 전부 move 해줘 새로운 곳으로
        // 그리고 현재 _array 메모리 해제 해주고
        // _array 를 새로운 메모리로 설정

    // 그 이 후, _end 에 푸시 T(std::move(value)) 이동 생성 해주기
    // _size 업데이트, _end 업데이트

    if (!is_allocated()) 
        reallocate(DEFAULT_CAPACITY);

    if (_size == _capacity)
        reallocate(_capacity * 2);
    
    new (_end) T(std::move(value));
    _end = _end + 1;
    _size = _size + 1; 
}

template <typename T>
T* MyVector<T>::insert(T* pos, const T& value) {
    // _array 있긴하냐?
    // pos validation 부터 하고 (_array < pos < _array + _capacity)

    // 만약 _size == _capacity 라면...
        // *** 새로운 할당 ***
        // 메모리 재할당 (현재 _capacity * 2 만큼 새로이 할당해줘)
        // 그리고 _array 에 있는 애들 전부 move 해줘 새로운 곳으로
        // 그리고 현재 _array 메모리 해제 해주고
        // _array 를 새로운 메모리로 설정

    // [pos, end) 한 칸 뒤로 전부 다 옮기기 
    // pos 에 value 복사 생성
    // _size 업데이트, _end 업데이트

    if (!is_allocated()) return nullptr;
    if (pos < _array || pos > _end) return nullptr;

    std::size_t pos_t = pos - _array;
    if (_size == _capacity) {
        reallocate(_capacity * 2);
    }

    pos = _array + pos_t;

    for (T* ptr = _end - 1; ptr >= pos; ptr--) {
        *(ptr + 1) = *ptr;
    }

    new (pos) T(value);

    _size = _size + 1;
    _end = _end + 1;

    return pos;
}

template <typename T>
T* MyVector<T>::insert(T* pos, T&& value) {
    // _array 있긴하냐?
    // pos validation 부터 하고 (_array < pos < _array + _capacity)

    // 만약 _size == _capacity 라면...
        // *** 새로운 할당 ***
        // 메모리 재할당 (현재 _capacity * 2 만큼 새로이 할당해줘)
        // 그리고 _array 에 있는 애들 전부 move 해줘 새로운 곳으로
        // 그리고 현재 _array 메모리 해제 해주고
        // _array 를 새로운 메모리로 설정

    // [pos, end) 한 칸 뒤로 전부 다 옮기기 
    // pos 에 std::move(value) 이동 생성
    // _size 업데이트, _end 업데이트
    if (!is_allocated()) return nullptr;
    if (pos < _array || pos > _end) return nullptr;

    std::size_t pos_t = pos - _array;
    if (_size == _capacity) {
        reallocate(_capacity * 2);
    }

    pos = _array + pos_t;
    for (T* ptr = _end - 1; ptr >= pos; ptr--) {
        *(ptr + 1) = *ptr;
    }

    new (pos) T(std::move(value));

    _size = _size + 1;
    _end = _end + 1;

    return pos;
}

template <typename T>
T* MyVector<T>::insert(T* pos, std::size_t count, const T& value) {
    // _array 있긴하냐?
    // pos validation 부터 하고 (_array < pos < _array + _capacity)

    // 만약 _size + count > _capacity 라면...
        // *** 새로운 할당 ***
        // 메모리 재할당 (현재 (_size + count) * 2 만큼 새로이 할당해줘)
        // 그리고 _array 에 있는 애들 전부 move 해줘 새로운 곳으로
        // 그리고 현재 _array 메모리 해제 해주고
        // _array 를 새로운 메모리로 설정

    // [pos, end) 한 칸 뒤로 전부 다 옮기기 
    // pos 에 value 복사 생성
    // _size 업데이트, _end 업데이트
    if (!is_allocated()) throw std::out_of_range("MyVector<T>::resize");
    if (pos < _array || pos > _end) throw std::out_of_range("MyVector<T>::resize");

    std::size_t pos_t = pos - _array;

    if (_size + count > _capacity) reallocate((_size + count) * 2);
    pos = _array + pos_t;
    _end = _end + count;
    for (T* ptr = _end - count; ptr >= pos; ptr--) {
        *(ptr + count) = *ptr;
    }

    for (std::size_t i = 0; i < count; i++) {
        new (pos + i) T(value);
    }
    
    _size = _size + count;

    return pos;
}

template <typename T>
void MyVector<T>::resize(std::size_t count) {
    // count 가 같으면 아무 것도 안 함

    // count < _size : 그러면 그 뒤에 전부 삭제 해버리기 (~T)
        
    // count > _size : 
        // count > _capacity 라면
            // *** 새로운 할당 ***
            // 메모리 재할당 (현재 count * 2 만큼 새로이 할당해줘)
            // 그리고 _array 에 있는 애들 전부 move 해줘 새로운 곳으로
            // 그리고 현재 _array 메모리 해제 해주고
            // _array 를 새로운 메모리로 설정

        // 기본적인 end 뒤에 T() 카피들 추가

    // _size, _end 업데이트

    if (count == _size) return;
    else if (count < _size) {
        for (std::size_t i = count; i < _size; i++) {
            _array[i].~T();
        }
    }
    else if (count > _size) {
        if (count > _capacity) reallocate(count * 2);
        for (std::size_t i = _size; i < count; i++) {
            new (_array + i) T();
        }    
    }
    _size = count;
    return;
}

template <typename T>
void MyVector<T>::resize(std::size_t count, const T& value) {
    // count 가 같으면 아무 것도 안 함

    // count < _size : 그러면 그 뒤에 전부 삭제 해버리기 (~T)
        
    // count > _size : 
        // count > _capacity 라면
            // *** 새로운 할당 ***
            // 메모리 재할당 (현재 count * 2 만큼 새로이 할당해줘)
            // 그리고 _array 에 있는 애들 전부 move 해줘 새로운 곳으로
            // 그리고 현재 _array 메모리 해제 해주고
            // _array 를 새로운 메모리로 설정

        // 기본적인 end 뒤에 value 복사 생성 싹 다 해버려

    // _size, _end 업데이트

    if (count == _size) return;
    else if (count < _size) {
        for (std::size_t i = count; i < _size; i++) {
            _array[i].~T();
        }
    }
    else if (count > _size) {
        if (count > _capacity) reallocate(count * 2);
        for (std::size_t i = _size; i < count; i++) {
            new (_array + i) T(value);
        }    
    }
    _size = count;
    _end = _array + _size;
    return;
}

template <typename T>
void MyVector<T>::pop_back() {
    // 만약 empty 라면... 
        // 원래는 UB 인데 저는 그냥 아무 것도 안하겠습니다.
    
    // _end - 1 에 있는 애 삭제
    // _size 업데이트, _end 업데이트

    if (empty()) return;
    (_end - 1)->~T();

    _size = _size - 1;
    _end = _end - 1;
}

template <typename T>
const T& MyVector<T>::at(std::size_t pos) const {
    // pos validation 이 후 가져와 _array 에서
    if (pos < 0 || pos >= _size) return NULL;
    return _array[pos];
}

template <typename T>
const T& MyVector<T>::operator[](std::size_t pos) const {
    // pos validation 이 후 가져와 _array 에서
    if (pos < 0 || pos >= _size) throw std::out_of_range("MyVector::operator[] : invalid pos");
    return _array[pos];
}

template <typename T>
const T& MyVector<T>::front() const {
    // 제일 처음 (_array에 있는 애 가져와)
    if (empty()) return throw std::out_of_range("MyVector::operator[] : invalid pos");;
    return _array[0];
}

template <typename T>
const T& MyVector<T>::back() const {
    // _end - 1 에 있는애 줘
    if (empty()) return NULL;
    return _array[_size - 1];
}

template <typename T>
const T* MyVector<T>::data() const {
    // _array 넘겨
    return _array;
}

template <typename T>
const T* MyVector<T>::begin() const {
    // _array 넘기기
    return _array;
}

template <typename T>
const T* MyVector<T>::end() const {
    // _end
    return _end;
}

template <typename T>
bool MyVector<T>::empty() const {
    // 비어 있는지 확인
    return _size == 0;
}

template <typename T>
std::size_t MyVector<T>::size() const {
    // _size
    return _size;
}

template <typename T>
std::size_t MyVector<T>::capacity() const {
    // _capacity
    return _capacity;
}