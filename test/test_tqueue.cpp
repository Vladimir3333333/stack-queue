#include <gtest/gtest.h>

#include <deque>
#include <stdexcept>
#include <string>
#include <utility>

#include "tqueue.h"

TEST(TQueue, default_constructed_queue_is_empty)
{
  TQueue<int> queue;

  EXPECT_TRUE(queue.empty());
  EXPECT_TRUE(queue.isEmpty());
  EXPECT_FALSE(queue.full());
  EXPECT_FALSE(queue.isFull());
  EXPECT_EQ(size_t(0), queue.size());
  EXPECT_EQ(TQueue<int>::DEFAULT_CAPACITY, queue.capacity());
}

TEST(TQueue, throws_when_capacity_is_zero)
{
  EXPECT_THROW(TQueue<int> queue(0), std::invalid_argument);
}

TEST(TQueue, throws_when_capacity_is_too_large)
{
  EXPECT_THROW(TQueue<int> queue(TQueue<int>::max_size() + 1), std::length_error);
}

TEST(TQueue, enqueue_and_dequeue_follow_fifo_order)
{
  TQueue<int> queue(4);
  queue.enqueue(1);
  queue.enqueue(2);
  queue.enqueue(3);

  EXPECT_EQ(size_t(3), queue.size());
  EXPECT_EQ(1, queue.front());
  EXPECT_EQ(3, queue.back());
  EXPECT_EQ(1, queue.dequeue());
  EXPECT_EQ(2, queue.dequeue());
  EXPECT_EQ(3, queue.dequeue());
  EXPECT_TRUE(queue.empty());
}

TEST(TQueue, front_and_back_return_edges_and_allow_modification)
{
  TQueue<int> queue(3);
  queue.enqueue(1);
  queue.enqueue(2);

  queue.front() += 9;
  queue.back() += 10;
  const TQueue<int>& constQueue = queue;

  EXPECT_EQ(10, constQueue.front());
  EXPECT_EQ(12, constQueue.back());
  EXPECT_EQ(10, queue.dequeue());
  EXPECT_EQ(12, queue.dequeue());
}

TEST(TQueue, becomes_full_after_capacity_enqueues)
{
  TQueue<int> queue(3);
  queue.enqueue(1);
  EXPECT_FALSE(queue.full());
  queue.enqueue(2);
  EXPECT_FALSE(queue.full());
  queue.enqueue(3);

  EXPECT_TRUE(queue.full());
  EXPECT_TRUE(queue.isFull());
  EXPECT_EQ(size_t(3), queue.size());
}

TEST(TQueue, enqueue_to_full_queue_throws_and_keeps_contents)
{
  TQueue<int> queue(2);
  queue.enqueue(1);
  queue.enqueue(2);

  EXPECT_THROW(queue.enqueue(3), std::overflow_error);

  EXPECT_EQ(size_t(2), queue.size());
  EXPECT_TRUE(queue.full());
  EXPECT_EQ(1, queue.front());
  EXPECT_EQ(2, queue.back());
  EXPECT_EQ(1, queue.dequeue());
  EXPECT_EQ(2, queue.dequeue());
}

TEST(TQueue, dequeue_from_empty_queue_throws_underflow_error)
{
  TQueue<int> queue(2);

  EXPECT_THROW(queue.dequeue(), std::underflow_error);
  EXPECT_TRUE(queue.empty());
}

TEST(TQueue, front_and_back_from_empty_queue_throw_underflow_error)
{
  TQueue<int> queue(2);
  const TQueue<int>& constQueue = queue;

  EXPECT_THROW(queue.front(), std::underflow_error);
  EXPECT_THROW(constQueue.front(), std::underflow_error);
  EXPECT_THROW(queue.back(), std::underflow_error);
  EXPECT_THROW(constQueue.back(), std::underflow_error);
}

TEST(TQueue, wrap_around_keeps_fifo_order)
{
  TQueue<int> queue(3);
  queue.enqueue(1);
  queue.enqueue(2);
  queue.enqueue(3);
  EXPECT_EQ(1, queue.dequeue());

  queue.enqueue(4);
  EXPECT_TRUE(queue.full());
  EXPECT_EQ(2, queue.front());
  EXPECT_EQ(4, queue.back());
  EXPECT_EQ(2, queue.dequeue());

  queue.enqueue(5);
  EXPECT_EQ(3, queue.dequeue());
  EXPECT_EQ(4, queue.dequeue());
  EXPECT_EQ(5, queue.dequeue());
  EXPECT_TRUE(queue.empty());
}

TEST(TQueue, repeated_wraps_match_reference_deque)
{
  TQueue<int> queue(5);
  std::deque<int> expected;

  for (int value = 0; value < 100; ++value)
  {
    if (queue.full() || (!queue.empty() && value % 3 == 0))
    {
      ASSERT_FALSE(expected.empty());
      EXPECT_EQ(expected.front(), queue.front());
      EXPECT_EQ(expected.front(), queue.dequeue());
      expected.pop_front();
    }

    queue.enqueue(value);
    expected.push_back(value);

    ASSERT_EQ(expected.size(), queue.size());
    EXPECT_EQ(expected.front(), queue.front());
    EXPECT_EQ(expected.back(), queue.back());
  }

  while (!expected.empty())
  {
    EXPECT_EQ(expected.front(), queue.front());
    EXPECT_EQ(expected.front(), queue.dequeue());
    expected.pop_front();
  }
  EXPECT_TRUE(queue.empty());
}

TEST(TQueue, clear_resets_a_wrapped_queue)
{
  TQueue<int> queue(3);
  queue.enqueue(1);
  queue.enqueue(2);
  queue.enqueue(3);
  EXPECT_EQ(1, queue.dequeue());
  queue.enqueue(4);

  queue.clear();

  EXPECT_TRUE(queue.empty());
  EXPECT_FALSE(queue.full());
  EXPECT_EQ(size_t(0), queue.size());

  queue.enqueue(10);
  queue.enqueue(20);
  queue.enqueue(30);
  EXPECT_TRUE(queue.full());
  EXPECT_EQ(10, queue.dequeue());
  EXPECT_EQ(20, queue.dequeue());
  EXPECT_EQ(30, queue.dequeue());
}

TEST(TQueue, copied_queue_preserves_logical_order_and_owns_its_buffer)
{
  TQueue<int> source(3);
  source.enqueue(1);
  source.enqueue(2);
  source.enqueue(3);
  source.dequeue();
  source.enqueue(4); // Logical order: 2, 3, 4; the buffer is wrapped.

  TQueue<int> copy(source);

  ASSERT_EQ(size_t(3), copy.size());
  EXPECT_TRUE(copy.full());
  EXPECT_EQ(2, copy.front());
  EXPECT_EQ(4, copy.back());

  copy.dequeue();
  copy.enqueue(5);
  EXPECT_EQ(2, source.front());
  EXPECT_EQ(4, source.back());
  EXPECT_EQ(3, copy.front());
  EXPECT_EQ(5, copy.back());

  EXPECT_EQ(2, source.dequeue());
  EXPECT_EQ(3, source.dequeue());
  EXPECT_EQ(4, source.dequeue());
  EXPECT_EQ(3, copy.dequeue());
  EXPECT_EQ(4, copy.dequeue());
  EXPECT_EQ(5, copy.dequeue());
}

TEST(TQueue, copying_empty_queue_preserves_capacity)
{
  TQueue<int> source(4);
  TQueue<int> copy(source);

  EXPECT_TRUE(copy.empty());
  EXPECT_EQ(size_t(4), copy.capacity());
  copy.enqueue(1);
  EXPECT_EQ(1, copy.front());
}

TEST(TQueue, copy_assignment_preserves_wrapped_order_and_is_independent)
{
  TQueue<int> source(4);
  for (int value = 1; value <= 4; ++value)
    source.enqueue(value);
  source.dequeue();
  source.dequeue();
  source.enqueue(5);
  source.enqueue(6); // Logical order: 3, 4, 5, 6.

  TQueue<int> target(2);
  target.enqueue(99);
  target = source;

  ASSERT_EQ(size_t(4), target.size());
  EXPECT_TRUE(target.full());
  EXPECT_EQ(3, target.front());
  EXPECT_EQ(6, target.back());

  target.dequeue();
  target.enqueue(7);
  EXPECT_EQ(3, source.front());
  EXPECT_EQ(6, source.back());
  EXPECT_EQ(4, target.front());
  EXPECT_EQ(7, target.back());
}

TEST(TQueue, self_copy_assignment_keeps_queue_unchanged)
{
  TQueue<int> queue(3);
  queue.enqueue(1);
  queue.enqueue(2);
  queue.enqueue(3);
  queue.dequeue();
  queue.enqueue(4);
  TQueue<int>& alias = queue;

  queue = alias;

  EXPECT_EQ(size_t(3), queue.size());
  EXPECT_EQ(2, queue.dequeue());
  EXPECT_EQ(3, queue.dequeue());
  EXPECT_EQ(4, queue.dequeue());
}

TEST(TQueue, move_constructor_transfers_contents_and_leaves_source_empty)
{
  TQueue<int> source(3);
  source.enqueue(1);
  source.enqueue(2);
  source.enqueue(3);
  source.dequeue();
  source.enqueue(4);

  TQueue<int> target(std::move(source));

  EXPECT_EQ(size_t(3), target.size());
  EXPECT_EQ(2, target.front());
  EXPECT_EQ(4, target.back());
  EXPECT_EQ(2, target.dequeue());
  target.enqueue(5);
  EXPECT_EQ(3, target.dequeue());
  EXPECT_EQ(4, target.dequeue());
  EXPECT_EQ(5, target.dequeue());

  EXPECT_TRUE(source.empty());
  EXPECT_EQ(size_t(0), source.size());
  EXPECT_EQ(size_t(0), source.capacity());
}

TEST(TQueue, move_assignment_transfers_contents_and_frees_old_buffer)
{
  TQueue<int> source(3);
  source.enqueue(10);
  source.enqueue(20);
  source.enqueue(30);
  source.dequeue();
  source.enqueue(40);

  TQueue<int> target(2);
  target.enqueue(1);
  target = std::move(source);

  EXPECT_EQ(size_t(3), target.size());
  EXPECT_TRUE(target.full());
  EXPECT_EQ(20, target.front());
  EXPECT_EQ(40, target.back());

  EXPECT_TRUE(source.empty());
  EXPECT_EQ(size_t(0), source.size());
  EXPECT_EQ(size_t(0), source.capacity());
}

TEST(TQueue, self_move_assignment_keeps_queue_unchanged)
{
  TQueue<int> queue(2);
  queue.enqueue(1);
  queue.enqueue(2);
  TQueue<int>& alias = queue;

  queue = std::move(alias);

  EXPECT_EQ(size_t(2), queue.size());
  EXPECT_EQ(1, queue.dequeue());
  EXPECT_EQ(2, queue.dequeue());
}

TEST(TQueue, swap_exchanges_two_queues)
{
  TQueue<int> first(2);
  first.enqueue(1);
  TQueue<int> second(3);
  second.enqueue(2);
  second.enqueue(3);

  swap(first, second);

  EXPECT_EQ(size_t(2), first.size());
  EXPECT_EQ(size_t(3), first.capacity());
  EXPECT_EQ(2, first.dequeue());
  EXPECT_EQ(3, first.dequeue());
  EXPECT_EQ(size_t(1), second.size());
  EXPECT_EQ(size_t(2), second.capacity());
  EXPECT_EQ(1, second.dequeue());
}

TEST(TQueue, stores_copy_of_lvalue_and_moves_rvalue)
{
  TQueue<std::string> queue(2);
  std::string word = "first";

  queue.enqueue(word);
  word = "changed";
  queue.enqueue(std::string("second"));

  EXPECT_EQ("first", queue.dequeue());
  EXPECT_EQ("second", queue.dequeue());
}
