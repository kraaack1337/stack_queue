#include <gtest/gtest.h>
#include "forwardlist.h"

TEST(ForwardListTest, default_constructor_creates_empty_list) {
    ForwardList<int> fl;
    EXPECT_TRUE(fl.empty());
}

TEST(ForwardListTest, fill_constructor_creates_n_identical_elements) {
    ForwardList<int> fl(3, 42);
    EXPECT_FALSE(fl.empty());
    
    EXPECT_EQ(fl.front(), 42);
    fl.pop_front();
    EXPECT_EQ(fl.front(), 42);
    fl.pop_front();
    EXPECT_EQ(fl.front(), 42);
    fl.pop_front();
    
    EXPECT_TRUE(fl.empty());
}

TEST(ForwardListTest, push_front_adds_element_to_beginning) {
    ForwardList<int> fl;
    fl.push_front(10);
    EXPECT_EQ(fl.front(), 10);
    
    fl.push_front(20);
    EXPECT_EQ(fl.front(), 20);
}

TEST(ForwardListTest, pop_front_removes_first_element) {
    ForwardList<int> fl;
    fl.push_front(10);
    fl.push_front(20);
    
    fl.pop_front();
    EXPECT_EQ(fl.front(), 10);
    
    fl.pop_front();
    EXPECT_TRUE(fl.empty());
}

TEST(ForwardListTest, pop_front_on_empty_list_does_not_crash) {
    ForwardList<int> fl;
    fl.pop_front();
    EXPECT_TRUE(fl.empty());
}

TEST(ForwardListTest, clear_removes_all_elements) {
    ForwardList<int> fl;
    fl.push_front(1);
    fl.push_front(2);
    fl.push_front(3);
    
    fl.clear();
    EXPECT_TRUE(fl.empty());
}

TEST(ForwardListTest, copy_constructor_creates_deep_copy) {
    ForwardList<int> fl1;
    fl1.push_front(30);
    fl1.push_front(20);
    fl1.push_front(10);

    ForwardList<int> fl2(fl1);
    
    EXPECT_EQ(fl2.front(), 10);
    fl2.pop_front();
    EXPECT_EQ(fl2.front(), 20);
    
    EXPECT_EQ(fl1.front(), 10);
}

TEST(ForwardListTest, copy_assignment_operator_creates_deep_copy) {
    ForwardList<int> fl1;
    fl1.push_front(100);
    fl1.push_front(50);

    ForwardList<int> fl2;
    fl2.push_front(999); 
    
    fl2 = fl1;
    
    EXPECT_EQ(fl2.front(), 50);
    fl2.pop_front();
    EXPECT_EQ(fl2.front(), 100);
    fl2.pop_front();
    EXPECT_TRUE(fl2.empty());
    
    EXPECT_EQ(fl1.front(), 50);
}

TEST(ForwardListTest, move_constructor_transfers_ownership) {
    ForwardList<int> fl1;
    fl1.push_front(5);
    fl1.push_front(15);

    ForwardList<int> fl2(std::move(fl1));
    
    EXPECT_EQ(fl2.front(), 15);
    EXPECT_TRUE(fl1.empty());
}

TEST(ForwardListTest, sort_empty_list) {
    ForwardList<int> fl;
    fl.sort();
    EXPECT_TRUE(fl.empty());
}

TEST(ForwardListTest, sort_single_element) {
    ForwardList<int> fl;
    fl.push_front(42);

    ForwardList<int> fl2;
    fl2.push_front(42);

    fl.sort();
    EXPECT_EQ(fl, fl2);
}

TEST(ForwardListTest, sort_two_elements) {
    ForwardList<int> fl1;
    fl1.push_front(1);
    fl1.push_front(2);

    ForwardList<int> fl2;
    fl2.push_front(2);
    fl2.push_front(1);

    ForwardList<int> fl3;
    fl3.push_front(2);
    fl3.push_front(1);

    fl1.sort();
    fl2.sort();

    EXPECT_EQ(fl1, fl3);
    EXPECT_EQ(fl2, fl3);
}

TEST(ForwardListTest, sort_unsorted_list_even_size) {
    ForwardList<int> fl;

    for (int x : {3, 9, 1, 8, 2, 5}) {
        fl.push_front(x);
    }

    ForwardList<int> fl2;

    for (int x : {9, 8, 5, 3, 2, 1}) {
        fl2.push_front(x);
    }

    fl.sort();
    EXPECT_EQ(fl, fl2);
}

TEST(ForwardListTest, sort_unsorted_list_odd_size) {
    ForwardList<int> fl;
    for (int x : {5, 3, 1, 2, 4}) {
        fl.push_front(x);
    }

    ForwardList<int> fl2;
    for (int x : {5, 4, 3, 2, 1}) {
        fl2.push_front(x);
    }

    fl.sort();
    EXPECT_EQ(fl, fl2);
}

TEST(ForwardListTest, sort_already_sorted_list) {
    ForwardList<int> fl;
    for (int x : {5, 4, 3, 2, 1}) {
        fl.push_front(x);
    }

    ForwardList<int> fl2(fl);

    fl.sort();
    EXPECT_EQ(fl, fl2);
}

TEST(ForwardListTest, sort_reverse_sorted_list) {
    ForwardList<int> fl;
    for (int x : {1, 2, 3, 4, 5}) {
        fl.push_front(x);
    }

    ForwardList<int> fl2;
    for (int x : {5, 4, 3, 2, 1}) {
        fl2.push_front(x);
    }

    fl.sort();
    EXPECT_EQ(fl, fl2);
}

TEST(ForwardListTest, sort_list_with_duplicates) {
    ForwardList<int> fl;
    for (int x : {2, 5, 1, 2, 3, 5, 1, 2}) {
        fl.push_front(x);
    }

    ForwardList<int> fl2;
    for (int x : {5, 5, 3, 2, 2, 2, 1, 1}) {
        fl2.push_front(x);
    }

    fl.sort();
    EXPECT_EQ(fl, fl2);
}

TEST(ForwardListTest, sort_all_identical_elements) {
    ForwardList<int> fl(5, 7);
    ForwardList<int> fl2(5, 7);

    fl.sort();
    EXPECT_EQ(fl, fl2);
}

TEST(ForwardListTest, sort_large_list) {

    const int n = 10000;

    std::vector<int> values;

    ForwardList<int> fl;
    for (int i = 0; i < n; ++i) {

        int val = (i * 37 + 13) % 1000;
        fl.push_front(val);
        values.push_back(val);
    }

    std::sort(values.begin(), values.end());

    ForwardList<int> fl2;
    for (auto it = values.rbegin(); it != values.rend(); ++it) {
        fl2.push_front(*it);
    }

    fl.sort();
    EXPECT_EQ(fl, fl2);
}