#pragma once

#include <cstddef>

#include "vector.h"
#include "unordered_map.h"
#include "character.h"

class AliveContainer {
public:
    using size_type = std::size_t;

    AliveContainer() = default;

    bool add(Character* c) {
        if (!c) return false;
        if (_index.contains(c)) return false;

        _alive.push_back(c);
        const size_type idx = _alive.size() - 1;
        _index.insert({c, idx});
        return true;
    }

    bool remove(Character* c) {
        if (!c) return false;
        if (!_index.contains(c)) return false;

        const size_type idx = _index[c];
        const size_type last_idx = _alive.size() - 1;

        Character** data = mutable_data();
        if (idx != last_idx) {
            Character* last = data[last_idx];
            data[idx] = last;
            _index[last] = idx;
        }

        _alive.pop_back();
        _index.erase(c);
        return true;
    }

    bool contains(Character* c) const {
        return c && _index.contains(c);
    }

    const MyVector<Character*>& alive() const {
        return _alive;
    }

    size_type size() const {
        return _alive.size();
    }

    bool empty() const {
        return _alive.empty();
    }

private:
    Character** mutable_data() {
        return const_cast<Character**>(_alive.data());
    }

    MyVector<Character*> _alive;
    MyUM<Character*, std::size_t> _index;
};
