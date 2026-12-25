#include "pch.h"
#include "../DynamicArrayLab/DynamicArrayLab.hpp"

TEST(Insert, String) {
	Array<std::string> a(5);
	for (int i = 0; i < 100; ++i) {
		a.insert("string");
	}

	EXPECT_EQ(a.size(), 100);
}

TEST(Insert2, String) {
	Array<std::string> a(5);
	for (int i = 0; i < 5; ++i) {
		a.insert("old_string");
	}
	a.insert("spec_string");

	for (int i = 6; i < 100; ++i) {
		a.insert("string");
	}
	a[99] = "LAST";
	a.insert(5,"STRING!!!");

	EXPECT_EQ(a[4], "old_string");
	EXPECT_EQ(a[5], "STRING!!!");
	EXPECT_EQ(a[6], "spec_string");
	EXPECT_EQ(a[100], "LAST");

	EXPECT_EQ(a.size(), 101);
}

TEST(Remove, String) {
	Array<std::string> a(5);
	for (int i = 0; i < 100; ++i) {
		a.insert("string");
	}

	a.remove(4);

	EXPECT_EQ(a.size(), 99);
}

