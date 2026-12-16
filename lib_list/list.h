// Copyright 2026 Kutyaev Egor
#ifndef LIB_LIST_LIST_H_
#define LIB_LIST_LIST_H_

#include <cstddef>
#include <stdexcept>

template <typename T>
struct ListNode {
  T data_;
  ListNode<T>* _next;
};

template <typename T>
class List {
 private:
  ListNode<T>* _head;
  ListNode<T>* _tail;
  size_t _size;

  void check_not_empty() const {
    if (is_empty()) {
      throw std::out_of_range{"ERROR: List is empty"};
    }
  }

 public:
  template <class Type>
  class Iterator {
    ListNode<T>* p_cur;
    friend class List<T>;

   public:
    explicit Iterator(ListNode<T>* ptr = nullptr) { p_cur = ptr; }
    Iterator(const Iterator& other) { p_cur = other.p_cur; }

    Type& operator*() const { return p_cur->data_; }

    Iterator& operator=(const Iterator& other) {
      p_cur = other.p_cur;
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

  List() : _head(nullptr), _tail(nullptr), _size(0) {}

  // Delegation: if push_back throws, the destructor frees the nodes
  List(const List& other) : List() {
    for (const T& val : other) {
      push_back(val);
    }
  }

  List& operator=(const List& other) {
    if (this != &other) {
      List tmp(other);
      ListNode<T>* head = _head;
      ListNode<T>* tail = _tail;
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

  ~List() { clear(); }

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

  void push_front(const T& val) {
    _head = new ListNode<T>{val, _head};
    if (_tail == nullptr) {
      _tail = _head;
    }
    ++_size;
  }

  void push_back(const T& val) {
    ListNode<T>* node = new ListNode<T>{val, nullptr};
    if (_tail == nullptr) {
      _head = node;
    } else {
      _tail->_next = node;
    }
    _tail = node;
    ++_size;
  }

  void pop_front() {
    check_not_empty();
    ListNode<T>* node = _head;
    _head = node->_next;
    if (_head == nullptr) {
      _tail = nullptr;
    }
    delete node;
    --_size;
  }

  // O(n): a singly linked list has to find the previous node
  void pop_back() {
    check_not_empty();
    if (_head == _tail) {
      pop_front();
      return;
    }
    ListNode<T>* prev = _head;
    while (prev->_next != _tail) {
      prev = prev->_next;
    }
    delete _tail;
    _tail = prev;
    _tail->_next = nullptr;
    --_size;
  }

  iterator insert_after(iterator pos, const T& val) {
    if (pos.p_cur == nullptr) {
      throw std::out_of_range{"ERROR: Can't insert after end()"};
    }
    ListNode<T>* node = new ListNode<T>{val, pos.p_cur->_next};
    pos.p_cur->_next = node;
    if (pos.p_cur == _tail) {
      _tail = node;
    }
    ++_size;
    return iterator(node);
  }

  // Returns the element that follows the erased one
  iterator erase_after(iterator pos) {
    if (pos.p_cur == nullptr || pos.p_cur->_next == nullptr) {
      throw std::out_of_range{"ERROR: Nothing to erase"};
    }
    ListNode<T>* node = pos.p_cur->_next;
    pos.p_cur->_next = node->_next;
    if (node == _tail) {
      _tail = pos.p_cur;
    }
    delete node;
    --_size;
    return iterator(pos.p_cur->_next);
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
      ListNode<T>* node = _head;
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

#endif  // LIB_LIST_LIST_H_
