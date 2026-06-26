#include <gtest/gtest.h>
#include "../headers/Set.hpp"
#include <vector>
#include <algorithm>
#include <string>
#include <cstdlib>
#include <ctime>

class SetTest : public ::testing::Test
{
protected:
};

TEST_F(SetTest, BasicInsertAndSize) {
    Set<int> s;
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0);

    s.insert(10);
    s.insert(5);
    s.insert(15);

    EXPECT_FALSE(s.empty());
    EXPECT_EQ(s.size(), 3);
    EXPECT_EQ(s.count(10), 1);
    EXPECT_EQ(s.count(7), 0);
}

TEST_F(SetTest, DuplicateInsert) {
    Set<int> s;
    s.insert(10);
    std::pair<Set<int>::iterator, bool> result = s.insert(10);
    
    EXPECT_FALSE(result.second);
    EXPECT_EQ(s.size(), 1);
    EXPECT_EQ(*result.first, 10);
}

TEST_F(SetTest, ForwardIteration) {
    Set<int> s;
    int vals[] = {30, 10, 20, 50, 40};
    for (int i = 0; i < 5; ++i) s.insert(vals[i]);

    std::vector<int> expected;
    expected.push_back(10);
    expected.push_back(20);
    expected.push_back(30);
    expected.push_back(40);
    expected.push_back(50);

    std::vector<int> actual;
    for (Set<int>::iterator it = s.begin(); it != s.end(); ++it) {
        actual.push_back(*it);
    }
    EXPECT_EQ(actual, expected);
}

TEST_F(SetTest, ReverseIteration) {
    Set<int> s;
    int vals[] = {10, 30, 20};
    for (int i = 0; i < 3; ++i) s.insert(vals[i]);

    std::vector<int> expected;
    expected.push_back(30);
    expected.push_back(20);
    expected.push_back(10);

    std::vector<int> actual;
    for (Set<int>::reverse_iterator rit = s.rbegin(); rit != s.rend(); ++rit) {
        actual.push_back(*rit);
    }
    EXPECT_EQ(actual, expected);
}

TEST_F(SetTest, EraseOperations) {
    Set<int> s;
    s.insert(10);
    s.insert(20);
    s.insert(30);
    EXPECT_EQ(s.erase(20), 1);
    EXPECT_EQ(s.size(), 2);
    EXPECT_EQ(s.find(20), s.end());
    s.erase(s.begin());
    EXPECT_EQ(s.size(), 1);
    EXPECT_EQ(*s.begin(), 30);
    EXPECT_EQ(s.erase(100), 0);
}

TEST_F(SetTest, LowerAndUpperBound) {
    Set<int> s;
    s.insert(10);
    s.insert(20);
    s.insert(30);

    EXPECT_EQ(*s.lower_bound(15), 20);
    EXPECT_EQ(*s.lower_bound(20), 20);
    EXPECT_EQ(*s.upper_bound(20), 30);
    EXPECT_EQ(s.upper_bound(30), s.end());

    std::pair<Set<int>::iterator, Set<int>::iterator> range = s.equal_range(20);
    EXPECT_EQ(*range.first, 20);
    EXPECT_EQ(*range.second, 30);
}

TEST_F(SetTest, SetComparisons) {
    Set<int> s1, s2;
    s1.insert(1); s1.insert(2);
    s2.insert(1); s2.insert(2);

    EXPECT_TRUE(s1 == s2);
    EXPECT_FALSE(s1 != s2);

    s2.insert(3);
    EXPECT_TRUE(s1 != s2);
    EXPECT_TRUE(s1 < s2);
    EXPECT_FALSE(s1 > s2);
    EXPECT_TRUE(s1 <= s2);
    EXPECT_TRUE(s2 >= s1);
}

TEST_F(SetTest, RangeConstructor) {
    int arr[] = {5, 2, 8, 1, 9, 2};
    Set<int> s(arr, arr + 6);
    EXPECT_EQ(s.size(), 5);
    EXPECT_EQ(*s.begin(), 1);
    EXPECT_EQ(*(--s.end()), 9);
}

TEST_F(SetTest, CopyAndAssignment) {
    Set<int> s1;
    s1.insert(10);
    s1.insert(20);
    
    Set<int> s2(s1);
    EXPECT_EQ(s2.size(), 2);
    EXPECT_TRUE(s1 == s2);
    
    Set<int> s3;
    s3.insert(30);
    s3 = s1;
    EXPECT_EQ(s3.size(), 2);
    EXPECT_EQ(s3.count(30), 0);
    EXPECT_TRUE(s3 == s1);
    
    // Self assignment check
    s3 = s3;
    EXPECT_EQ(s3.size(), 2);
}

TEST_F(SetTest, IteratorStep) {
    Set<int> s;
    for(int i=1; i<=3; ++i) s.insert(i);
    
    Set<int>::iterator it = s.begin();
    EXPECT_EQ(*it, 1);
    EXPECT_EQ(*(++it), 2);
    EXPECT_EQ(*(it++), 2);
    EXPECT_EQ(*it, 3);
    EXPECT_EQ(*(--it), 2);
    EXPECT_EQ(*(it--), 2);
    EXPECT_EQ(*it, 1);
}

TEST_F(SetTest, InsertHint) {
    Set<int> s;
    s.insert(10);
    s.insert(30);
    Set<int>::iterator it = s.find(10);
    Set<int>::iterator res = s.insert(it, 20);
    EXPECT_EQ(*res, 20);
    EXPECT_EQ(s.size(), 3);
}

TEST_F(SetTest, InsertRange) {
    Set<int> s;
    std::vector<int> v;
    v.push_back(100);
    v.push_back(50);
    v.push_back(150);
    s.insert(v.begin(), v.end());
    EXPECT_EQ(s.size(), 3);
    EXPECT_EQ(*s.begin(), 50);
}

TEST_F(SetTest, EraseRange) {
    Set<int> s;
    for(int i=0; i<10; ++i) s.insert(i);
    
    s.erase(s.find(3), s.find(7));
    EXPECT_EQ(s.count(3), 0);
    EXPECT_EQ(s.count(7), 1);
    EXPECT_EQ(s.count(2), 1);
}

TEST_F(SetTest, EraseComplexNodes) {
    Set<int> s;
    int vals[] = {50, 25, 75, 12, 37, 62, 87};
    for(int i=0; i<7; ++i) s.insert(vals[i]);
    s.erase(12);
    EXPECT_EQ(s.count(12), 0);
    EXPECT_EQ(s.size(), 6);
    s.erase(25);
    EXPECT_EQ(s.count(25), 0);
    EXPECT_EQ(s.size(), 5);
    s.erase(50);
    EXPECT_EQ(s.count(50), 0);
    EXPECT_EQ(s.size(), 4);
}

TEST_F(SetTest, LargeDataStability) {
    Set<int> s;
    const int count = 500;
    for(int i=0; i<count; ++i) s.insert(i);
    EXPECT_EQ(s.size(), count);
    
    for(int i=0; i<count; i+=2) s.erase(i);
    EXPECT_EQ(s.size(), count/2);
    
    for(int i=1; i<count; i+=2) EXPECT_EQ(s.count(i), 1);
    for(int i=0; i<count; i+=2) EXPECT_EQ(s.count(i), 0);
}

TEST_F(SetTest, StringDataSupport) {
    Set<std::string> s;
    s.insert("zebra");
    s.insert("apple");
    s.insert("banana");
    
    Set<std::string>::iterator it = s.begin();
    EXPECT_EQ(*it, "apple");
    EXPECT_EQ(*(++it), "banana");
    EXPECT_EQ(*(++it), "zebra");
}

TEST_F(SetTest, EmptySetEdgeCases) {
    Set<int> s;
    EXPECT_EQ(s.find(10), s.end());
    EXPECT_EQ(s.lower_bound(10), s.end());
    EXPECT_EQ(s.upper_bound(10), s.end());
    EXPECT_EQ(s.erase(10), 0);
    EXPECT_TRUE(s.begin() == s.end());
}

TEST_F(SetTest, BoundEdgeCases) {
    Set<int> s;
    for (int i = 10; i <= 50; i += 10) s.insert(i); // 10, 20, 30, 40, 50

    EXPECT_EQ(*s.lower_bound(5), 10);
    EXPECT_EQ(*s.upper_bound(5), 10);

    EXPECT_EQ(s.lower_bound(55), s.end());
    EXPECT_EQ(s.upper_bound(55), s.end());

    EXPECT_EQ(*s.lower_bound(50), 50);
    EXPECT_EQ(s.upper_bound(50), s.end());
}

TEST_F(SetTest, DeepCopyIndependence) {
    Set<int> s1;
    s1.insert(1);
    s1.insert(2);

    Set<int> s2 = s1;
    s2.insert(3);
    s2.erase(1);

    EXPECT_EQ(s1.size(), 2);
    EXPECT_EQ(s1.count(1), 1);
    EXPECT_EQ(s1.count(3), 0);

    EXPECT_EQ(s2.size(), 2);
    EXPECT_EQ(s2.count(1), 0);
    EXPECT_EQ(s2.count(3), 1);
}

TEST_F(SetTest, EraseEmptyRange) {
    Set<int> s;
    for (int i = 0; i < 5; ++i) s.insert(i);
    
    Set<int>::iterator it = s.find(2);
    s.erase(it, it);
    EXPECT_EQ(s.size(), 5);
    EXPECT_EQ(s.count(2), 1);
}

TEST_F(SetTest, ClearAndReinsert) {
    Set<int> s;
    s.insert(10);
    s.insert(20);
    
    s = Set<int>();
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0);

    s.insert(30);
    EXPECT_EQ(s.size(), 1);
    EXPECT_EQ(*s.begin(), 30);
}

TEST_F(SetTest, LargeRandomStress) {
    Set<int> s;
    std::vector<int> v;
    std::srand(42);

    for (int i = 0; i < 1000; ++i) {
        int val = std::rand() % 5000;
        if (s.insert(val).second) {
            v.push_back(val);
        }
    }
    EXPECT_EQ(s.size(), v.size());

    std::random_shuffle(v.begin(), v.end());
    size_t to_erase = v.size() / 2;
    for (size_t i = 0; i < to_erase; ++i) {
        EXPECT_EQ(s.erase(v[i]), 1);
    }
    EXPECT_EQ(s.size(), v.size() - to_erase);
    int last = -1;
    for (Set<int>::iterator it = s.begin(); it != s.end(); ++it) {
        if (last != -1) {
            EXPECT_LT(last, *it);
        }
        last = *it;
    }
}

TEST_F(SetTest, OperatorComparisonPrefix) {
    Set<int> s1, s2;
    s1.insert(1);
    s1.insert(2);

    s2.insert(1);
    s2.insert(2);
    s2.insert(3);

    EXPECT_TRUE(s1 < s2);
    EXPECT_FALSE(s2 < s1);
    EXPECT_TRUE(s1 <= s2);
    EXPECT_TRUE(s2 >= s1);
    EXPECT_FALSE(s1 == s2);
    
    s1.insert(4);
    EXPECT_TRUE(s2 < s1);
}

int
main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
