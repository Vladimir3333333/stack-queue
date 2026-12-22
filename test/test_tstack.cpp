#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <utility>

#include "tstack.h"

namespace
{
struct Tracked
{
  static int alive;
  int value;

  explicit Tracked(int v = 0) : value(v) { ++alive; }
  Tracked(const Tracked& other) : value(other.value) { ++alive; }
  Tracked(Tracked&& other) noexcept : value(other.value)
  {
    other.value = -1;
    ++alive;
  }
  Tracked& operator=(const Tracked& other)
  {
    value = other.value;
    return *this;
  }
  Tracked& operator=(Tracked&& other) noexcept
  {
    value = other.value;
    other.value = -1;
    return *this;
  }
  ~Tracked() { --alive; }
};

int Tracked::alive = 0;
}

TEST(TStack, default_constructed_stack_is_empty)
{
  TStack<int> stack;

  EXPECT_TRUE(stack.empty());
  EXPECT_TRUE(stack.isEmpty());
  EXPECT_EQ(size_t(0), stack.size());
  EXPECT_EQ(TStack<int>::DEFAULT_CAPACITY, stack.capacity());
}

TEST(TStack, throws_when_capacity_is_too_large)
{
  EXPECT_THROW(TStack<int> stack(TStack<int>::max_size() + 1), std::length_error);
}

TEST(TStack, supports_zero_initial_capacity_and_grows_on_first_push)
{
  TStack<int> stack(0);

  EXPECT_TRUE(stack.empty());
  EXPECT_EQ(size_t(0), stack.capacity());

  stack.push(7);

  EXPECT_EQ(size_t(1), stack.size());
  EXPECT_EQ(7, stack.top());
}

TEST(TStack, push_top_and_pop_follow_lifo_order)
{
  TStack<int> stack;
  stack.push(1);
  stack.push(2);
  stack.push(3);

  EXPECT_EQ(size_t(3), stack.size());
  EXPECT_FALSE(stack.empty());
  EXPECT_EQ(3, stack.top());
  EXPECT_EQ(3, stack.pop());
  EXPECT_EQ(2, stack.pop());
  EXPECT_EQ(1, stack.pop());
  EXPECT_TRUE(stack.empty());
}

TEST(TStack, grows_without_losing_or_reordering_elements)
{
  TStack<int> stack(2);

  for (int value = 1; value <= 100; ++value)
    stack.push(value);

  ASSERT_EQ(size_t(100), stack.size());
  EXPECT_GE(stack.capacity(), stack.size());
  for (int value = 100; value >= 1; --value)
    EXPECT_EQ(value, stack.pop());
  EXPECT_TRUE(stack.empty());
}

TEST(TStack, top_allows_changing_the_last_element)
{
  TStack<int> stack;
  stack.push(5);

  stack.top() += 3;

  EXPECT_EQ(8, stack.top());
  EXPECT_EQ(8, stack.pop());
}

TEST(TStack, clear_makes_stack_empty_and_allows_reuse)
{
  TStack<int> stack;
  stack.push(1);
  stack.push(2);

  stack.clear();

  EXPECT_TRUE(stack.empty());
  EXPECT_EQ(size_t(0), stack.size());
  stack.push(9);
  EXPECT_EQ(size_t(1), stack.size());
  EXPECT_EQ(9, stack.top());
}

TEST(TStack, pop_from_empty_stack_throws_underflow_error)
{
  TStack<int> stack;

  EXPECT_THROW(stack.pop(), std::underflow_error);
  EXPECT_TRUE(stack.empty());
}

TEST(TStack, top_from_empty_stack_throws_underflow_error)
{
  TStack<int> stack;
  const TStack<int>& constStack = stack;

  EXPECT_THROW(stack.top(), std::underflow_error);
  EXPECT_THROW(constStack.top(), std::underflow_error);
}

TEST(TStack, copied_stack_has_equal_elements_and_its_own_memory)
{
  TStack<int> source;
  source.push(10);
  source.push(20);
  source.push(30);

  TStack<int> copy(source);
  EXPECT_EQ(size_t(3), copy.size());
  EXPECT_EQ(30, copy.top());

  source.top() = 300;
  source.pop();

  EXPECT_EQ(size_t(3), copy.size());
  EXPECT_EQ(30, copy.top());
  EXPECT_EQ(30, copy.pop());
  EXPECT_EQ(20, copy.pop());
  EXPECT_EQ(10, copy.pop());
}

TEST(TStack, copying_empty_stack_gives_empty_stack)
{
  TStack<int> source(5);
  TStack<int> copy(source);

  EXPECT_TRUE(copy.empty());
  copy.push(1);
  EXPECT_EQ(1, copy.top());
}

TEST(TStack, copy_assignment_replaces_old_contents_and_is_independent)
{
  TStack<int> source;
  source.push(1);
  source.push(2);

  TStack<int> target;
  target.push(50);
  target.push(60);
  target.push(70);
  target = source;

  EXPECT_EQ(size_t(2), target.size());
  EXPECT_EQ(2, target.top());

  source.pop();
  source.push(8);

  EXPECT_EQ(size_t(2), target.size());
  EXPECT_EQ(2, target.pop());
  EXPECT_EQ(1, target.pop());
}

TEST(TStack, self_copy_assignment_keeps_stack_unchanged)
{
  TStack<int> stack;
  stack.push(1);
  stack.push(2);
  TStack<int>& alias = stack;

  stack = alias;

  EXPECT_EQ(size_t(2), stack.size());
  EXPECT_EQ(2, stack.pop());
  EXPECT_EQ(1, stack.pop());
}

TEST(TStack, move_constructor_transfers_contents_and_leaves_source_empty)
{
  TStack<int> source(2);
  source.push(3);
  source.push(4);

  TStack<int> target(std::move(source));

  EXPECT_EQ(size_t(2), target.size());
  EXPECT_EQ(4, target.pop());
  EXPECT_EQ(3, target.pop());

  EXPECT_TRUE(source.empty());
  EXPECT_EQ(size_t(0), source.size());
  EXPECT_EQ(size_t(0), source.capacity());

  source.push(11);
  EXPECT_EQ(11, source.top());
}

TEST(TStack, move_assignment_transfers_contents_and_frees_old_buffer)
{
  TStack<int> source;
  source.push(7);
  source.push(8);
  source.push(9);

  TStack<int> target(2);
  target.push(1);
  target.push(2);
  target = std::move(source);

  EXPECT_EQ(size_t(3), target.size());
  EXPECT_EQ(9, target.pop());
  EXPECT_EQ(8, target.pop());
  EXPECT_EQ(7, target.pop());
  EXPECT_TRUE(target.empty());

  EXPECT_TRUE(source.empty());
  EXPECT_EQ(size_t(0), source.size());
  EXPECT_EQ(size_t(0), source.capacity());
}

TEST(TStack, self_move_assignment_keeps_stack_unchanged)
{
  TStack<int> stack;
  stack.push(1);
  stack.push(2);
  TStack<int>& alias = stack;

  stack = std::move(alias);

  EXPECT_EQ(size_t(2), stack.size());
  EXPECT_EQ(2, stack.pop());
  EXPECT_EQ(1, stack.pop());
}

TEST(TStack, swap_exchanges_two_stacks)
{
  TStack<int> first;
  first.push(1);
  TStack<int> second;
  second.push(2);
  second.push(3);

  swap(first, second);

  EXPECT_EQ(size_t(2), first.size());
  EXPECT_EQ(3, first.top());
  EXPECT_EQ(size_t(1), second.size());
  EXPECT_EQ(1, second.top());
}

TEST(TStack, stores_copy_of_lvalue_and_moves_rvalue)
{
  TStack<std::string> stack;
  std::string word = "first";

  stack.push(word);
  word = "changed";
  stack.push(std::string("second"));

  EXPECT_EQ("second", stack.pop());
  EXPECT_EQ("first", stack.pop());
}

TEST(TStack, releases_buffers_and_element_objects)
{
  ASSERT_EQ(0, Tracked::alive);

  {
    TStack<Tracked> stack(2);
    stack.push(Tracked(1));
    stack.push(Tracked(2));
    stack.push(Tracked(3));

    TStack<Tracked> copy(stack);
    TStack<Tracked> moved(std::move(copy));
    stack = moved;
    stack.pop();
  }

  EXPECT_EQ(0, Tracked::alive);
}
