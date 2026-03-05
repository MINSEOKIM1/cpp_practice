#include <cstddef>
#include <functional>
#include <utility>
#include <stdexcept>

constexpr std::size_t DEFAULT_BUCKET_COUNT = 1893;

template <typename T>
class LinkedListNode {
private:
    T _value{};
    LinkedListNode* _next{nullptr};

public:
    LinkedListNode() = default;

    explicit LinkedListNode(const T& value, LinkedListNode* next = nullptr)
        : _value(value), _next(next) {}

    explicit LinkedListNode(T&& value, LinkedListNode* next = nullptr)
        : _value(std::move(value)), _next(next) {}

    T& value() {
        return _value;
    }

    const T& value() const {
        return _value;
    }

    LinkedListNode* next() {
        return _next;
    }

    const LinkedListNode* next() const {
        return _next;
    }

    void set_next(LinkedListNode* next) {
        _next = next;
    }
};

// 일단 iterator 없는 버전으로
template <typename Key, typename T>
class MyUM {
private:
    using Node = LinkedListNode<std::pair<const Key, T>>;

    Node** _buckets{nullptr};
    std::size_t _size{0};
    std::size_t _bucket_count{0};

    static Node* clone_list(const Node* head);
    static void destroy_list(Node* head);

public:
    using size_type = std::size_t;
    using key_type = Key;
    using mapped_type = T;
    using value_type = std::pair<const Key, T>;
    using Hash = std::hash<Key>;
    using KeyEqual = std::equal_to<Key>;
    using iterator = Node*;
    using const_iterator = const Node*;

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

    bool insert(const value_type&);
    bool insert(value_type&&);

    size_type erase(const Key&);

    void swap(MyUM&);

    const T& at(const Key&) const;
    T& operator[](const Key&);
    T& operator[](Key&&);

    bool contains(const Key&) const;

    size_type bucket_count() const;
    float load_factor() const;
};

template <typename Key, typename T>
MyUM<Key, T>::MyUM() {
    _bucket_count = DEFAULT_BUCKET_COUNT;
    _buckets = new Node*[_bucket_count]{};
    _size = 0;
}

template <typename Key, typename T>
MyUM<Key, T>::~MyUM() {
    clear();
    delete[] _buckets;
    _buckets = nullptr;
    _bucket_count = 0;
}

template <typename Key, typename T>
MyUM<Key, T>::MyUM(const MyUM& other)
    : _buckets(nullptr), _size(other._size), _bucket_count(other._bucket_count) {
    _buckets = new Node*[_bucket_count]{};
    for (size_type i = 0; i < _bucket_count; ++i) {
        _buckets[i] = clone_list(other._buckets[i]);
    }
}

template <typename Key, typename T>
MyUM<Key, T>::MyUM(MyUM&& other)
    : _buckets(other._buckets), _size(other._size), _bucket_count(other._bucket_count) {
    other._buckets = nullptr;
    other._size = 0;
    other._bucket_count = 0;
}

template <typename Key, typename T>
MyUM<Key, T>& MyUM<Key, T>::operator=(const MyUM& other) {
    if (this == &other) return *this;
    MyUM tmp(other);
    swap(tmp);
    return *this;
}

template <typename Key, typename T>
MyUM<Key, T>& MyUM<Key, T>::operator=(MyUM&& other) {
    if (this == &other) return *this;
    clear();
    delete[] _buckets;

    _buckets = other._buckets;
    _size = other._size;
    _bucket_count = other._bucket_count;

    other._buckets = nullptr;
    other._size = 0;
    other._bucket_count = 0;
    return *this;
}

template <typename Key, typename T>
bool MyUM<Key, T>::empty() const {
    return _size == 0;
}

template <typename Key, typename T>
typename MyUM<Key, T>::size_type MyUM<Key, T>::size() const {
    return _size;
}

template <typename Key, typename T>
void MyUM<Key, T>::clear() {
    if (!_buckets) {
        _size = 0;
        return;
    }
    for (size_type i = 0; i < _bucket_count; ++i) {
        destroy_list(_buckets[i]);
        _buckets[i] = nullptr;
    }
    _size = 0;
}

template <typename Key, typename T>
void MyUM<Key, T>::swap(MyUM& other) {
    std::swap(_buckets, other._buckets);
    std::swap(_size, other._size);
    std::swap(_bucket_count, other._bucket_count);
}

template <typename Key, typename T>
typename MyUM<Key, T>::size_type MyUM<Key, T>::bucket_count() const {
    return _bucket_count;
}

template <typename Key, typename T>
float MyUM<Key, T>::load_factor() const {
    if (_bucket_count == 0) return 0.0f;
    return static_cast<float>(_size) / static_cast<float>(_bucket_count);
}

template <typename Key, typename T>
typename MyUM<Key, T>::Node* MyUM<Key, T>::clone_list(const Node* head) {
    if (!head) return nullptr;
    Node* new_head = new Node(head->value());
    Node* tail = new_head;
    head = head->next();
    while (head) {
        Node* node = new Node(head->value());
        tail->set_next(node);
        tail = node;
        head = head->next();
    }
    return new_head;
}

template <typename Key, typename T>
void MyUM<Key, T>::destroy_list(Node* head) {
    while (head) {
        Node* next = head->next();
        delete head;
        head = next;
    }
}

template <typename Key, typename T>
bool MyUM<Key, T>::insert(const value_type& value) {
    // bucket 이 있냐?
    // bucket 인덱스 계산
    if (!_buckets) {
        _bucket_count = DEFAULT_BUCKET_COUNT;
        _buckets = new Node*[_bucket_count]{};
        _size = 0;
    }

    if (_bucket_count == 0) return false;
    size_type index = Hash{}(value.first) % _bucket_count;

    Node* bucket = _buckets[index];

    if (bucket) {
        Node* node = bucket;

        while (node) {
            if (KeyEqual{}(node->value().first, value.first)) {
                return false;
            }
            node = node->next();
        }

        Node* new_node = new Node(value);
        new_node->set_next(bucket);
        _buckets[index] = new_node;
        _size = _size + 1;

        return true;
    } else {
        Node* new_node = new Node(value);
        _buckets[index] = new_node;
        _size = _size + 1;

        return true;
    }

    // 해당 버킷에 포인터 있음?
        // 있으면 순회하고 KeyEqual{}(node->value().first, value.first()) 조건 확인 후 같으면 덮어씌우기
        // 만약에 해당 버킷에 존재하지 않는다면?
            // 새 노드 생성 후 push-front
    // 없으면 해당 인덱스에 bucket 리스트 만들고 (포인터) 첫 번째 노드로 삽입

    // 사이즈 갱신
    // 일단 true 반환 
}

template <typename Key, typename T>
bool MyUM<Key, T>::insert(value_type&& value) {
    // bucket 이 있냐?
    // bucket 인덱스 계산
    if (!_buckets) {
        _bucket_count = DEFAULT_BUCKET_COUNT;
        _buckets = new Node*[_bucket_count]{};
        _size = 0;
    }

    if (_bucket_count == 0) return false;
    size_type index = Hash{}(value.first) % _bucket_count;

    Node* bucket = _buckets[index];

    if (bucket) {
        Node* node = bucket;

        while (node) {
            if (KeyEqual{}(node->value().first, value.first)) {
                return false;
            }
            node = node->next();
        }

        Node* new_node = new Node(std::move(value));
        new_node->set_next(bucket);
        _buckets[index] = new_node;
        _size = _size + 1;

        return true;
    } else {
        Node* new_node = new Node(std::move(value));
        _buckets[index] = new_node;
        _size = _size + 1;

        return true;
    }

    // 해당 버킷에 포인터 있음?
        // 있으면 순회하고 KeyEqual{}(node->value().first, value.first()) 조건 확인 후 같으면 덮어씌우기
        // 만약에 해당 버킷에 존재하지 않는다면?
            // 새 노드 생성 후 push-front
    // 없으면 해당 인덱스에 bucket 리스트 만들고 (포인터) 첫 번째 노드로 삽입

    // 사이즈 갱신
    // 일단 true 반환 
}

template <typename Key, typename T>
typename MyUM<Key, T>::size_type MyUM<Key, T>::erase(const Key& key) {
    // bucket 이 있냐?
    // bucket 인덱스 계산
    if (!_buckets) return 0;

    if (_bucket_count == 0) return 0;
    size_type index = Hash{}(key) % _bucket_count;

    Node* bucket = _buckets[index];

    if (bucket) {
        Node* node = bucket;
        Node* prev = bucket;

        while (node) {
            if (KeyEqual{}(node->value().first, key)) {
                if (prev == bucket) {
                    _buckets[index] = node->next();
                } else {
                    prev->set_next(node->next());
                }

                _size = _size - 1;
                delete node;
                return 1;
            }
            prev = node;
            node = node->next();
        }

        return 0;
    } else {
        return 0;
    }

    // 해당 버킷에 포인터 있음?
        // 있으면 순회하고 KeyEqual{}(node->value().first, value.first()) 조건 확인 후 같으면 노드 지우기
        // 만약에 해당 버킷에 존재하지 않는다면?
            // return 0;
    // 없으면 return 0;

    // 사이즈 갱신
    // return 1;
}

template <typename Key, typename T>
const T& MyUM<Key, T>::at(const Key& key) const {
    // bucket 이 있냐?
    // bucket 인덱스 계산
    if (!_buckets) throw std::out_of_range("MyUM::at");

    if (_bucket_count == 0) throw std::out_of_range("MyUM::at");
    size_type index = Hash{}(key) % _bucket_count;

    const Node* bucket = _buckets[index];

    if (bucket) {
        const Node* node = bucket;

        while (node) {
            if (KeyEqual{}(node->value().first, key)) {
                return node->value().second;
            }
            node = node->next();
        }

        throw std::out_of_range("MyUM::at");
    } else {
        throw std::out_of_range("MyUM::at");
    }

    // 해당 버킷에 포인터 있음?
        // 있으면 순회하고 KeyEqual{}(node->value().first, value.first()) 조건 확인 후 같으면 return;
        // 만약에 해당 버킷에 존재하지 않는다면?
            // 원래는 exception 인데 흠;
    // 원래는 exception 인데 흠;
}

template <typename Key, typename T>
T& MyUM<Key, T>::operator[](const Key& key) {
    if (!_buckets) {
        _bucket_count = DEFAULT_BUCKET_COUNT;
        _buckets = new Node*[_bucket_count]{};
        _size = 0;
    }

    size_type index = Hash{}(key) % _bucket_count;
    Node* node = _buckets[index];

    while (node) {
        if (KeyEqual{}(node->value().first, key)) {
            return node->value().second;
        }
        node = node->next();
    }

    Node* new_node = new Node(value_type(key, T{}));
    new_node->set_next(_buckets[index]);
    _buckets[index] = new_node;
    _size = _size + 1;

    return new_node->value().second;
}

template <typename Key, typename T>
T& MyUM<Key, T>::operator[](Key&& key) {
    if (!_buckets) {
        _bucket_count = DEFAULT_BUCKET_COUNT;
        _buckets = new Node*[_bucket_count]{};
        _size = 0;
    }

    size_type index = Hash{}(key) % _bucket_count;
    Node* node = _buckets[index];

    while (node) {
        if (KeyEqual{}(node->value().first, key)) {
            return node->value().second;
        }
        node = node->next();
    }

    Node* new_node = new Node(value_type(std::move(key), T{}));
    new_node->set_next(_buckets[index]);
    _buckets[index] = new_node;
    _size = _size + 1;

    return new_node->value().second;
}

template <typename Key, typename T>
bool MyUM<Key, T>::contains(const Key& key) const {
    // bucket 이 있냐?
    // bucket 인덱스 계산
    if (!_buckets) return false;

    if (_bucket_count == 0) return false;
    size_type index = Hash{}(key) % _bucket_count;

    Node* bucket = _buckets[index];

    if (bucket) {
        Node* node = bucket;

        while (node) {
            if (KeyEqual{}(node->value().first, key)) {
                return true;
            }
            node = node->next();
        }

        return false;
    } else {
        return false;
    }

    // 해당 버킷에 포인터 있음?
        // 있으면 순회하고 KeyEqual{}(node->value().first, value.first()) 조건 확인 후 같으면 return true;
        // 만약에 해당 버킷에 존재하지 않는다면?
            // return false;
    // return false;
}
