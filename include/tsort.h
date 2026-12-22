//Самое вкусное: сортировка стека с использованием только двух стеков.
#ifndef STACK_QUEUE_TSORT_H
#define STACK_QUEUE_TSORT_H
#include <functional>
#include <utility>
#include "tstack.h"

template <typename T, typename Compare = std::less<T>>
TStack<T> sortStack(TStack<T> input, Compare compare = Compare())
{
  TStack<T> result(input.size());

  while (!input.empty())
  {
    T value = input.pop();
    while (!result.empty() && compare(result.top(), value))
      input.push(result.pop());

    result.push(std::move(value));
  }

  return result;
}

#endif
