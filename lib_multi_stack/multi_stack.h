// Copyright 2026 Kutyaev Egor
#ifndef LIB_MULTI_STACK_MULTI_STACK_H_
#define LIB_MULTI_STACK_MULTI_STACK_H_

#include <cstddef>
#include <vector>

// Several stacks that share one array. Every stack owns a segment
// [_begin, _end) of the array and grows to the right inside it:
//   L = _begin, R = _end - 1, T = _begin + _size - 1.
// When a stack has no room left, repack() redistributes the free cells.
template <class T>
class MultiStack {
  std::vector<T> _data;
  std::vector<size_t> _begin;
  std::vector<size_t> _end;
  std::vector<size_t> _size;

  void check_index(size_t stack) const;
  void check_not_empty(size_t stack) const;

  // Makes room for at least one more element in the full stack `stack`.
  // Free cells are shared like this:
  //  1. one cell is reserved for `stack`;
  //  2. the rest is divided proportionally to the current stack sizes;
  //  3. cells left after rounding go to empty segments first (so that
  //     they get a cell), then to `stack`.
  // Stacks keep their order, only their segments move.
  void repack(size_t stack);

 public:
  // total_size cells are shared between stack_count stacks;
  // at the start every stack gets (almost) the same segment
  MultiStack(size_t stack_count, size_t total_size);

  size_t stack_count() const noexcept;
  bool is_empty(size_t stack) const;
  size_t size(size_t stack) const;
  // How many elements the stack can hold before the next repack
  size_t capacity(size_t stack) const;

  void push(size_t stack, const T& val);
  T pop(size_t stack);
  T& top(size_t stack);
  const T& top(size_t stack) const;
};

// The methods are defined in multi_stack.cpp, where the class is
// instantiated for the types listed at the end of that file

#endif  // LIB_MULTI_STACK_MULTI_STACK_H_
