#include <gtest/gtest.h>
#include <cstddef>

extern "C" {
#include <data.h>
}

#define MAX_LEN 1024

void testLinkedList(DataNode *your_node, const char *answer, int len_property,
                    int origin) {
  std::string node_str;
  std::string answer_str;

  // build node string
  for (DataNode *current = your_node; current; current = current->next) {
    node_str += static_cast<char>(current->number);
  }

  // check length
  ASSERT_EQ(node_str.length(), len_property)
      << "The length of return data is different from its len property"
      << "\nActual length: " << node_str.length()
      << "\nExpected: " << len_property;

  // build answer string
  for (int i = 0; answer[i] != '\0'; i++) {
    answer_str += answer[i];
  }

  // check answer
  if (origin) {
    ASSERT_EQ(node_str, answer_str)
        << "The original data should not be changed"
        << "\nModified data: " << node_str << "\nExpected: " << answer_str;
  } else {
    ASSERT_EQ(node_str, answer)
        << "The return data doesn't match the answer"
        << "\nReturn data: " << node_str << "\nExpected: " << answer_str;
  }
}

char compareList(DataNode *result, DataNode *answer) {
  DataNode *your_node = result;
  DataNode *answer_node = answer;

  std::string node_str;
  std::string answer_str;

  for (DataNode *current = your_node; current; current = current->next) {
    node_str += static_cast<char>(current->number);
  }

  for (DataNode *current = answer_node; current; current = current->next) {
    answer_str += static_cast<char>(current->number);
  }

  EXPECT_EQ(node_str, answer_str)
      << "The return data doesn't match the answer"
      << "\nReturn data: " << node_str << "\nExpected: " << answer_str;

  return 0;
}

TEST(ProjectTests, Convert_to_base_2) {
  DataNode b0 = {'5', NULL};
  DataNode b1 = {'0', &b0};
  DataNode b2 = {'2', &b1};

  Data d205;
  d205.base = 10;
  d205.sign = 0;
  d205.len = 3;
  d205.number_bits = 8;
  d205.data = &b2;

  Data b = convert_to_base_n(d205, 2);

  EXPECT_EQ(b.base, 2)
      << "The return data of convert_to_base_n function is not base 2";
  EXPECT_EQ(b.sign, 0) << "The return data of convert_to_base_n function "
                          "should have the same sign";
  EXPECT_EQ(b.number_bits, 8) << "The return data of convert_to_base_n "
                                 "function should have the same number_bits";
  EXPECT_EQ(b.len, 8) << "The return data of convert_to_base_n function should "
                         "have a linkedList with length 8";
  testLinkedList(b.data, "11001101", b.len, 0);
}

TEST(ProjectTests, Convert_int_basic) {
  Data a = convert_int_to_data(-2, 10, 8);

  EXPECT_EQ(a.base, 10)
      << "The return data of convert_int_to_data function is not base 10";
  EXPECT_EQ(a.sign, 1) << "The return data of convert_int_to_data function "
                          "should be 1";
  EXPECT_EQ(a.number_bits, 8) << "The return data of convert_int_to_data "
                                 "function should be 8";
  EXPECT_EQ(a.len, 3)
      << "The return data of convert_int_to_data function should "
         "have a linkedList with length 3";
  testLinkedList(a.data, "254", a.len, 0);

  Data b = convert_int_to_data(-2, 2, 4);

  EXPECT_EQ(b.base, 2)
      << "The return data of convert_int_to_data function is not base 10";
  EXPECT_EQ(b.sign, 1) << "The return data of convert_int_to_data function "
                          "should be 1";
  EXPECT_EQ(b.number_bits, 4) << "The return data of convert_int_to_data "
                                 "function should be 4";
  EXPECT_EQ(b.len, 4)
      << "The return data of convert_int_to_data function should "
         "have a linkedList with length 4 after being truncated";
  testLinkedList(b.data, "1110", b.len, 0);
}


int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
