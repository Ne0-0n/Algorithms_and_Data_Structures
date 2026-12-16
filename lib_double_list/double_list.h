// Copyright 2026 Kutyaev Egor
#pragma once

#include <cstddef>
#include <stdexcept>

template <typename T>
struct Node {
  T data_;
  Node<T>* _next;
  Node<T>* _prev;
};

template <typename T>
class DoubleList {
 private:
  Node<T>* _head;
  Node<T>* _tail;
  size_t _size;

  void check_not_empty() const {
    if (is_empty()) {
      throw std::out_of_range{"ERROR: DoubleList is empty"};
    }
  }

 public:
  template <class Type>
  class Iterator {
    Node<T>* p_cur;
    friend class DoubleList<T>;

   public:
    explicit Iterator(Node<T>* ptr = nullptr) { p_cur = ptr; }
    Iterator(const Iterator& other) { p_cur = other.p_cur; }

    Type& operator*() const { return p_cur->data_; }

    Iterator& operator=(const Iterator& other) {
      if (*this != other) {
        p_cur = other.p_cur;
      }
      return *this;
    }

    bool operator!=(const Iterator& other) const {
      return p_cur != other.p_cur;
    }

    bool operator==(const Iterator& other) const {
      return p_cur == other.p_cur;
    }

    Iterator& operator++() {
      p_cur = p_cur->_next;
      return *this;
    }

    Iterator operator++(int) {
      Iterator tmp = *this;
      p_cur = p_cur->_next;
      return tmp;
    }

    // Only forward; stops at end() if n is too big
    Iterator& operator+=(size_t n) {
      while (n > 0 && p_cur != nullptr) {
        p_cur = p_cur->_next;
        --n;
      }
      return *this;
    }

    Iterator operator+(size_t n) const {
      Iterator tmp = *this;
      tmp += n;
      return tmp;
    }
  };

  typedef Iterator<T> iterator;
  typedef Iterator<const T> const_iterator;

  DoubleList() : _head(nullptr), _tail(nullptr), _size(0) {}

  // Delegation: if push_back throws, the destructor frees the nodes
  DoubleList(const DoubleList& other) : DoubleList() {
    for (const T& val : other) {
      push_back(val);
    }
  }

  DoubleList& operator=(const DoubleList& other) {
    if (this != &other) {
      DoubleList tmp(other);
      Node<T>* head = _head;
      Node<T>* tail = _tail;
      size_t size = _size;
      _head = tmp._head;
      _tail = tmp._tail;
      _size = tmp._size;
      tmp._head = head;
      tmp._tail = tail;
      tmp._size = size;
    }
    return *this;
  }

  ~DoubleList() { clear(); }

  bool is_empty() const noexcept { return _size == 0; }
  size_t size() const noexcept { return _size; }

  T& front() {
    check_not_empty();
    return _head->data_;
  }

  T& back() {
    check_not_empty();
    return _tail->data_;
  }

  void push_front(const T& val) { insert(begin(), val); }
  void push_back(const T& val) { insert(end(), val); }

  void pop_front() {
    check_not_empty();
    erase(begin());
  }

  void pop_back() {
    check_not_empty();
    erase(iterator(_tail));
  }

  // Inserts before pos; insert(end(), val) appends
  iterator insert(iterator pos, const T& val) {
    Node<T>* next = pos.p_cur;
    Node<T>* prev = next != nullptr ? next->_prev : _tail;
    Node<T>* node = new Node<T>{val, next, prev};
    if (prev != nullptr) {
      prev->_next = node;
    } else {
      _head = node;
    }
    if (next != nullptr) {
      next->_prev = node;
    } else {
      _tail = node;
    }
    ++_size;
    return iterator(node);
  }

  // Returns the element that follows the erased one
  iterator erase(iterator pos) {
    Node<T>* node = pos.p_cur;
    if (node == nullptr) {
      throw std::out_of_range{"ERROR: Can't erase end()"};
    }
    Node<T>* next = node->_next;
    Node<T>* prev = node->_prev;
    if (prev != nullptr) {
      prev->_next = next;
    } else {
      _head = next;
    }
    if (next != nullptr) {
      next->_prev = prev;
    } else {
      _tail = prev;
    }
    delete node;
    --_size;
    return iterator(next);
  }

  iterator find(const T& val) {
    iterator it = begin();
    while (it != end() && !(*it == val)) {
      ++it;
    }
    return it;
  }

  void clear() noexcept {
    while (_head != nullptr) {
      Node<T>* node = _head;
      _head = node->_next;
      delete node;
    }
    _tail = nullptr;
    _size = 0;
  }

  iterator begin() noexcept { return iterator(_head); }
  iterator end() noexcept { return iterator(nullptr); }

  const_iterator begin() const noexcept { return const_iterator(_head); }
  const_iterator end() const noexcept { return const_iterator(nullptr); }
};
