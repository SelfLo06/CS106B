/*
 * CS106B Section Handout Test Harness: Section 4
 * ----------------------------------------------
 * These problems have been galvanized from years of
 * section handouts that have been worked on by numerous
 * instructors and TA's. Codified for Qt and Ed by Neel
 * Kishnani for Winter 2022.
 *
 * A huge thank you to Keith Schwarz and Julie Zelenski
 * for creating an amazing testing harness!
 */

#include <iostream>
#include "testing/SimpleTest.h"
#include "testing/TextUtils.h"
#include "set.h"
#include "map.h"
using namespace std;

/*
 * Function: matches
 * ------------------
 * Your task is to write a function that takes as input a
 * string and a pattern, then returns whether that string
 * matches the pattern.
 */
bool m(const string& text, const string& pattern, int indexT, int indexP) {
    // 基本情况1: pattern 已经耗尽
    if (indexP == pattern.size()) {
        // 如果 text 也刚好耗尽，则匹配成功
        return indexT == text.size();
    }

    // 基本情况2: text 已经耗尽，但 pattern 还有剩余
    if (indexT == text.size()) {
        // 只有当 pattern 剩下的全是 '*' 时，才能匹配空字符串
        if (pattern[indexP] == '*') {
            return m(text, pattern, indexT, indexP + 1);
        }
        return false;
    }

    char p = pattern[indexP];

    if (p == '*') {
        // 选择1: '*' 匹配空字符串，跳过 '*'
        bool matchEmpty = m(text, pattern, indexT, indexP + 1);
        // 选择2: '*' 匹配一个字符，indexP不变，继续用 '*' 匹配 text 的下一部分
        bool matchOne = m(text, pattern, indexT + 1, indexP);
        return matchEmpty || matchOne;
    }
    else if (p == '?') {
        // 选择1: '?' 匹配空字符串，跳过 '?'
        bool matchEmpty = m(text, pattern, indexT, indexP + 1);
        // 选择2: '?' 匹配一个字符，跳过 '?' 和 text 的当前字符
        bool matchOne = m(text, pattern, indexT + 1, indexP + 1);
        return matchEmpty || matchOne;
    }
    else if (p == '.' || p == text[indexT]) {
        // 普通字符匹配 或 '.' 匹配
        return m(text, pattern, indexT + 1, indexP + 1);
    }
    else {
        // 字符不匹配
        return false;
    }
}

bool matches(const string& text, const string& pattern) {
    return m(text, pattern, 0, 0);
}

/* * * * * Provided Tests Below This Point * * * * */

PROVIDED_TEST("Provided Test: Testing *") {
    EXPECT_EQUAL(matches("apple", "a*"), true);
    EXPECT_EQUAL(matches("apply", "a*"), true);
    EXPECT_EQUAL(matches("apoplexy", "a*"), true);
    EXPECT_EQUAL(matches("Amicus", "a*"), false);
    EXPECT_EQUAL(matches("banana", "a*"), false);
}

PROVIDED_TEST("Provided Test: Testing .") {
    EXPECT_EQUAL(matches("three", "th..."), true);
    EXPECT_EQUAL(matches("threshold", "th..."), false);
}

PROVIDED_TEST("Provided Test: Testing ?") {
    EXPECT_EQUAL(matches("color", "colo?r"), true);
    EXPECT_EQUAL(matches("colour", "colo?r"), true);
    EXPECT_EQUAL(matches("colouxr", "colo?r"), false);
}
