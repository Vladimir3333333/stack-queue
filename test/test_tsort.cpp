#include <gtest/gtest.h>

#include <algorithm>
#include <functional>
#include <initializer_list>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "tsort.h"

namespace
{
template <typename T>
TStack<T> makeStack(std::initializer_list<T> values)
{
  TStack<T> stack(values.size());
  for (const T& value : values)
    stack.push(value);
  return stack;
}

template <typename T>
std::vector<T> drain(TStack<T> stack)
{
  std::vector<T> values;
  while (!stack.empty())
    values.push_back(stack.pop());
  return values;
}
}

TEST(TStackSort, empty_stack_is_sorted)
{
  TStack<int> result = sortStack(TStack<int>());

  EXPECT_TRUE(result.empty());
  EXPECT_EQ(size_t(0), result.size());
}

TEST(TStackSort, single_element_stack_is_sorted)
{
  TStack<int> result = sortStack(makeStack<int>({42}));

  ASSERT_EQ(size_t(1), result.size());
  EXPECT_EQ(42, result.pop());
  EXPECT_TRUE(result.empty());
}

TEST(TStackSort, already_ordered_input_stays_ordered)
{
  TStack<int> input = makeStack<int>({3, 2, 1});

  TStack<int> result = sortStack(std::move(input));

  EXPECT_EQ(std::vector<int>({1, 2, 3}), drain(result));
}

TEST(TStackSort, reverse_ordered_input_is_sorted)
{
  TStack<int> input = makeStack<int>({1, 2, 3});

  TStack<int> result = sortStack(std::move(input));

  EXPECT_EQ(std::vector<int>({1, 2, 3}), drain(result));
}

TEST(TStackSort, mixed_input_is_sorted_in_ascending_pop_order)
{
  TStack<int> input = makeStack<int>({7, -1, 4, 2, 9, 0});

  TStack<int> result = sortStack(std::move(input));

  ASSERT_EQ(size_t(6), result.size());
  EXPECT_EQ(-1, result.top());
  EXPECT_EQ(std::vector<int>({-1, 0, 2, 4, 7, 9}), drain(result));
}

TEST(TStackSort, keeps_duplicates)
{
  TStack<int> input = makeStack<int>({4, 1, 4, 2, 1, 4});

  TStack<int> result = sortStack(std::move(input));

  EXPECT_EQ(std::vector<int>({1, 1, 2, 4, 4, 4}), drain(result));
}

TEST(TStackSort, handles_all_equal_elements)
{
  TStack<int> input = makeStack<int>({8, 8, 8, 8});

  TStack<int> result = sortStack(std::move(input));

  EXPECT_EQ(std::vector<int>({8, 8, 8, 8}), drain(result));
}

TEST(TStackSort, lvalue_argument_is_not_modified)
{
  TStack<int> input = makeStack<int>({4, 1, 3, 2});

  TStack<int> result = sortStack(input);

  EXPECT_EQ(std::vector<int>({1, 2, 3, 4}), drain(result));
  EXPECT_EQ(size_t(4), input.size());
  EXPECT_EQ(2, input.top());
  EXPECT_EQ(std::vector<int>({2, 3, 1, 4}), drain(input));
}

TEST(TStackSort, moved_argument_becomes_empty_and_result_contains_all_elements)
{
  TStack<int> input = makeStack<int>({5, 2, 4, 1, 3});

  TStack<int> result = sortStack(std::move(input));

  EXPECT_TRUE(input.empty());
  EXPECT_EQ(size_t(0), input.size());
  EXPECT_EQ(std::vector<int>({1, 2, 3, 4, 5}), drain(result));
}

TEST(TStackSort, can_sort_in_place_through_move_assignment)
{
  TStack<int> stack = makeStack<int>({5, 1, 4, 2, 3});

  stack = sortStack(std::move(stack));

  EXPECT_EQ(1, stack.top());
  EXPECT_EQ(std::vector<int>({1, 2, 3, 4, 5}), drain(stack));
}

TEST(TStackSort, custom_comparator_puts_maximum_on_top)
{
  TStack<int> input = makeStack<int>({1, 5, 2, 4, 3});

  TStack<int> result = sortStack(std::move(input), std::greater<int>());

  EXPECT_EQ(5, result.top());
  EXPECT_EQ(std::vector<int>({5, 4, 3, 2, 1}), drain(result));
}

TEST(TStackSort, sorts_strings_lexicographically)
{
  TStack<std::string> input = makeStack<std::string>({"pear", "apple", "banana", "apple"});

  TStack<std::string> result = sortStack(std::move(input));

  EXPECT_EQ(
    std::vector<std::string>({"apple", "apple", "banana", "pear"}),
    drain(result));
}

TEST(TStackSort, matches_std_sort_on_many_deterministic_inputs)
{
  std::mt19937 generator(123456u);
  std::uniform_int_distribution<int> distribution(-100, 100);

  for (int length = 0; length <= 64; ++length)
  {
    for (int trial = 0; trial < 10; ++trial)
    {
      std::vector<int> values(static_cast<size_t>(length));
      for (int& value : values)
        value = distribution(generator);

      TStack<int> input(static_cast<size_t>(length));
      for (int value : values)
        input.push(value);

      std::vector<int> expected(values);
      std::sort(expected.begin(), expected.end());

      TStack<int> result = sortStack(std::move(input));
      ASSERT_TRUE(input.empty());
      ASSERT_EQ(expected.size(), result.size());

      for (int value : expected)
      {
        ASSERT_FALSE(result.empty());
        EXPECT_EQ(value, result.pop());
      }
      EXPECT_TRUE(result.empty());
    }
  }
}
