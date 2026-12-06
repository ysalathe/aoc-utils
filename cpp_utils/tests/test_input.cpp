
#include <cpp_utils/input.hpp>

#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <utility>
#include <tuple>

namespace {

  using SplitStringOnceWithCharParamT = std::tuple<std::string, char, std::string, std::string>;
  class SplitStringOnceWithChar : public testing::TestWithParam<SplitStringOnceWithCharParamT> {
  };

  TEST_P(SplitStringOnceWithChar, Check) {
    const SplitStringOnceWithCharParamT example = GetParam();
    auto pair = cpp_utils::splitStringOnce(std::get<0>(example), std::get<1>(example));

    EXPECT_EQ(pair.first, std::get<2>(example));
    EXPECT_EQ(pair.second, std::get<3>(example));
  }

  INSTANTIATE_TEST_SUITE_P(UtilsInput, SplitStringOnceWithChar,
    testing::Values(
      std::make_tuple("hello;world", ';', "hello", "world"),
      std::make_tuple("hi;world", ';', "hi", "world"),
      std::make_tuple("hello world", ';', "hello world", ""),
      std::make_tuple(";hello world", ';', "", "hello world")
    ));

  using SplitStringOnceWithStringParamT = std::tuple<std::string, std::string, std::string, std::string>;
  class SplitStringOnceWithString : public testing::TestWithParam<SplitStringOnceWithStringParamT> {
  };

  TEST_P(SplitStringOnceWithString, Check) {
    const SplitStringOnceWithStringParamT example = GetParam();
    auto pair = cpp_utils::splitStringOnce(std::get<0>(example), std::get<1>(example));

    EXPECT_EQ(pair.first, std::get<2>(example));
    EXPECT_EQ(pair.second, std::get<3>(example));
  }

  INSTANTIATE_TEST_SUITE_P(UtilsInput, SplitStringOnceWithString,
    testing::Values(
      std::make_tuple("hello nice world", "nice", "hello ", " world"),
      std::make_tuple("hiniceworld", "nice", "hi", "world"),
      std::make_tuple("hello world", "nice", "hello world", ""),
      std::make_tuple("nicehello world", "nice", "", "hello world")
    ));

}  // namespace
