#include <iostream>
#include <cstddef>
#include <utility>

template <typename T>
class LinkedListNode {
    T value;
    LinkedListNode* next;
};

template <typename Key, typename T>
class MyUM {
private:
    T* _array;
    Key* _keys;

    LinkedListNode<std::pair<const Key, T>** buckets;

public:
    using iterator = T*;
    using size_type = std::size_t;
    using key_type = Key;
    using mapped_type = T;
    using value_type = std::pair<const Key, T>;
    using Hash = std::hash<Key>;

    MyUM();

    // RO5
    ~MyUM();
    MyUM(const MyUM&);
    MyUM(MyUM&&);
    MyUM& operator=(const MyUM&);
    MyUM& operator=(MyUM&&);

    bool empty() const;
    size_type size() const;

    void clear();
    
    std::pair<iterator, bool> insert(const value_type&);
    std::pair<iterator, bool> insert(value_type&&);

    size_type erase(const Key&);

    void swap(MyUM&);

    const T& at(const Key&) const;
    T& operator[](const Key&);
    T& operator[](Key&&);

    size_type count(const Key&) const;

    bool contains(const Key&) const;

    size_type bucket_count() const;
    float load_factor() const;
};