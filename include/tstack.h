//Стек на сыром дин массиве
#ifndef STACK_QUEUE_TSTACK_H
#define STACK_QUEUE_TSTACK_H
#include <cstddef>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

template <typename T>
class TStack
{
public:
  static constexpr std::size_t DEFAULT_CAPACITY = 16;

  static constexpr std::size_t max_size() noexcept
  {
    return std::numeric_limits<std::size_t>::max() / sizeof(T);
  }

  explicit TStack(std::size_t initialCapacity = DEFAULT_CAPACITY)
    : data_(nullptr), capacity_(0), size_(0)
  {
    if (initialCapacity > max_size())
      throw std::length_error("Stack capacity is too large");

    if (initialCapacity != 0)
      data_ = new T[initialCapacity];

    capacity_ = initialCapacity;
  }

  TStack(const TStack& other)
    : data_(nullptr), capacity_(0), size_(0)
  {
    if (other.size_ == 0)
      return;

    std::unique_ptr<T[]> buffer(new T[other.size_]);
    for (std::size_t i = 0; i < other.size_; ++i)
      buffer[i] = other.data_[i];

    data_ = buffer.release();
    capacity_ = other.size_;
    size_ = other.size_;
  }

  TStack(TStack&& other) noexcept
    : data_(other.data_), capacity_(other.capacity_), size_(other.size_)
  {
    other.data_ = nullptr;
    other.capacity_ = 0;
    other.size_ = 0;
  }

  ~TStack()
  {
    delete[] data_;
  }

  TStack& operator=(const TStack& other)
  {
    if (this != &other)
    {
      TStack copy(other);
      swap(copy);
    }
    return *this;
  }

  TStack& operator=(TStack&& other) noexcept
  {
    if (this != &other)
    {
      TStack moved(std::move(other));
      swap(moved);
    }
    return *this;
  }

  void push(const T& value)
  {
    ensureCapacity(size_ + 1);
    data_[size_] = value;
    ++size_;
  }

  void push(T&& value)
  {
    ensureCapacity(size_ + 1);
    data_[size_] = std::move(value);
    ++size_;
  }

  T pop()
  {
    ensureNotEmpty();

    T value = std::move(data_[size_ - 1]);
    --size_;
    return value;
  }

  T& top()
  {
    ensureNotEmpty();
    return data_[size_ - 1];
  }

  const T& top() const
  {
    ensureNotEmpty();
    return data_[size_ - 1];
  }

  void clear() noexcept
  {
    size_ = 0;
  }

  bool empty() const noexcept { return size_ == 0; }
  bool isEmpty() const noexcept { return empty(); }
  std::size_t size() const noexcept { return size_; }
  std::size_t capacity() const noexcept { return capacity_; }

  void swap(TStack& other) noexcept
  {
    std::swap(data_, other.data_);
    std::swap(capacity_, other.capacity_);
    std::swap(size_, other.size_);
  }

  friend void swap(TStack& lhs, TStack& rhs) noexcept
  {
    lhs.swap(rhs);
  }

private:
  T* data_;
  std::size_t capacity_;
  std::size_t size_;

  void ensureNotEmpty() const
  {
    if (size_ == 0)
      throw std::underflow_error("Stack is empty");
  }

  void ensureCapacity(std::size_t required)
  {
    if (required <= capacity_)
      return;

    if (required > max_size())
      throw std::length_error("Stack capacity is too large");

    std::size_t newCapacity = capacity_ == 0 ? DEFAULT_CAPACITY : capacity_;
    if (newCapacity > max_size())
      newCapacity = max_size();

    while (newCapacity < required)
    {
      if (newCapacity > max_size() / 2)
      {
        newCapacity = required;
        break;
      }
      newCapacity *= 2;
    }
    std::unique_ptr<T[]> buffer(new T[newCapacity]);
    for (std::size_t i = 0; i < size_; ++i)
      buffer[i] = data_[i];

    T* oldData = data_;
    data_ = buffer.release();
    capacity_ = newCapacity;
    delete[] oldData;
  }
};

#endif
