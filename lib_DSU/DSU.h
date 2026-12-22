// Copyright 2026 Kutyaev Egor
#ifndef LIB_DSU_DSU_H_
#define LIB_DSU_DSU_H_

#include <cstddef>
#include <stdexcept>

class DSU {
  size_t _size;
  unsigned int* _parent;
  unsigned int* _rank;

  void check(unsigned int elem) const {
    if (elem >= _size) {
      throw std::out_of_range{"ERROR: DSU element is out of range"};
    }
  }

 public:
  explicit DSU(size_t size)
      : _size(size),
        _parent(new unsigned int[size]),
        _rank(new unsigned int[size]()) {
    for (size_t i = 0; i < size; ++i) {
      _parent[i] = static_cast<unsigned int>(i);
    }
  }
  DSU(const DSU&) = delete;

  ~DSU() {
    delete[] _parent;
    delete[] _rank;
  }

  void join(unsigned int elem1, unsigned int elem2) {
    elem1 = find(elem1);
    elem2 = find(elem2);
    if (elem1 == elem2) {
      return;
    }
    if (_rank[elem1] < _rank[elem2]) {
      _parent[elem1] = elem2;
    } else {
      _parent[elem2] = elem1;
      if (_rank[elem1] == _rank[elem2]) {
        ++_rank[elem1];
      }
    }
  }

  unsigned int find(unsigned int elem) {
    check(elem);
    if (_parent[elem] == elem) {
      return elem;
    }
    return _parent[elem] = find(_parent[elem]);
  }
};

#endif  // LIB_DSU_DSU_H_
