//Очередь на цикл буфере фикс ёмкости
#ifndef STACK_QUEUE_TQUEUE_H
#define STACK_QUEUE_TQUEUE_H
#include <cstddef>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

template <typename T>
class TQueue
{
public:
  static constexpr std::size_t DEFAULT_CAPACITY = 16;

  static constexpr std::size_t max_size() noexcept
  {
    return std::numeric_limits<std::size_t>::max() / sizeof(T);
  }

  explicit TQueue(std::size_t capacity = DEFAULT_CAPACITY)
    : data_(nullptr), capacity_(0), head_(0), tail_(0), size_(0)
  {
    if (capacity == 0)
      throw std::invalid_argument("Queue capacity must be positive");
    if (capacity > max_size())
      throw std::length_error("Queue capacity is too large");

    data_ = new T[capacity];
    capacity_ = capacity;
  }

  TQueue(const TQueue& other)
    : data_(nullptr), capacity_(0), head_(0), tail_(0), size_(0)
  {
    if (other.capacity_ == 0)
      return;

    std::unique_ptr<T[]> buffer(new T[other.capacity_]);
    std::size_t source = other.head_;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      buffer[i] = other.data_[source];
      source = nextIndex(source, other.capacity_);
    }

    data_ = buffer.release();
    capacity_ = other.capacity_;
    size_ = other.size_;
    tail_ = size_ == capacity_ ? 0 : size_;
  }

  TQueue(TQueue&& other) noexcept
    : data_(other.data_), capacity_(other.capacity_), head_(other.head_),
      tail_(other.tail_), size_(other.size_)
  {
    other.data_ = nullptr;
    other.capacity_ = 0;
    other.head_ = 0;
    other.tail_ = 0;
    other.size_ = 0;
  }

  ~TQueue()
  {
    delete[] data_;
  }

  TQueue& operator=(const TQueue& other)
  {
    if (this != &other)
    {
      TQueue copy(other);
      swap(copy);
    }
    return *this;
  }

  TQueue& operator=(TQueue&& other) noexcept
  {
    if (this != &other)
    {
      TQueue moved(std::move(other));
      swap(moved);
    }
    return *this;
  }

  void enqueue(const T& value)
  {
    ensureNotFull();
    data_[tail_] = value;
    tail_ = nextIndex(tail_, capacity_);
    ++size_;
  }

  void enqueue(T&& value)
  {
    ensureNotFull();
    data_[tail_] = std::move(value);
    tail_ = nextIndex(tail_, capacity_);
    ++size_;
  }

  T dequeue()
  {
    ensureNotEmpty();

    T value = std::move(data_[head_]);
    head_ = nextIndex(head_, capacity_);
    --size_;
    return value;
  }

  T& front()
  {
    ensureNotEmpty();
    return data_[head_];
  }

  const T& front() const
  {
    ensureNotEmpty();
    return data_[head_];
  }

  T& back()
  {
    ensureNotEmpty();
    return data_[lastIndex()];
  }

  const T& back() const
  {
    ensureNotEmpty();
    return data_[lastIndex()];
  }

  void clear() noexcept
  {
    head_ = 0;
    tail_ = 0;
    size_ = 0;
  }

  bool empty() const noexcept { return size_ == 0; }
  bool full() const noexcept { return size_ == capacity_; }
  bool isEmpty() const noexcept { return empty(); }
  bool isFull() const noexcept { return full(); }
  std::size_t size() const noexcept { return size_; }
  std::size_t capacity() const noexcept { return capacity_; }

  void swap(TQueue& other) noexcept
  {
    std::swap(data_, other.data_);
    std::swap(capacity_, other.capacity_);
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(size_, other.size_);
  }

  friend void swap(TQueue& lhs, TQueue& rhs) noexcept
  {
    lhs.swap(rhs);
  }

private:
  T* data_;
  std::size_t capacity_;
  std::size_t head_;
  std::size_t tail_;
  std::size_t size_;

  static std::size_t nextIndex(std::size_t index, std::size_t capacity) noexcept
  {
    return index + 1 == capacity ? 0 : index + 1;
  }

  std::size_t lastIndex() const noexcept
  {
    return tail_ == 0 ? capacity_ - 1 : tail_ - 1;
  }

  void ensureNotEmpty() const
  {
    if (size_ == 0)
      throw std::underflow_error("Queue is empty");
  }

  void ensureNotFull() const
  {
    if (full())
      throw std::overflow_error("Queue is full");
  }
};

#endif
