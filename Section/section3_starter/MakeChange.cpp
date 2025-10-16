/*
 * CS106B Section Handout Test Harness: Section 3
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
#include <string>
#include "testing/SimpleTest.h"
#include "testing/TextUtils.h"
#include "set.h"
using namespace std;

/*
 * Function: fewestCoinsFor
 * -------------------------
 * Write a function that takes as input a number of cents and a Set<int>
 * indicating the different denominations of coins used in a country,
 * then returns the minimum number of coins required to make change
 * for that total. In the case of US coins, this should always return
 * the same number as the greedy approach, but in general it might return
 * a lot fewer!
 */

int change(const Set<int> coins, int cents, Vector<int>& memo) {

    if (cents == 0) return 0;
    if (cents < 0) return INT_MAX; // 此路不通

    if (memo[cents] != -2) return memo[cents]; // 如果存在直接返回已经计算好的结果


    int mini = INT_MAX;

    for (int coin : coins) {
        int res = change(coins, cents - coin, memo);

        if (res != INT_MAX) {
            // 优先判断是否为无限确保不会溢出
            mini = min(mini, res + 1);// 注意还要加上自己
        }
    }

    memo[cents] = mini;

    return mini;
}

int fewestCoinsFor(int cents, const Set<int>& coins) {
    Vector<int> memo(cents +1, -2);

    int res = change(coins, cents, memo);

    return (res == INT_MAX) ? -1 : res;
}

/* * * * * Provided Tests Below This Point * * * * */

PROVIDED_TEST("Provided Test: Verify that the solution works on a simple example and the provided example") {
    Set<int> coins = {50, 25, 10, 5, 1};
    EXPECT_EQUAL(fewestCoinsFor(12, coins), 3);
    // You might want to uncomment this after implementing memoization.
    // EXPECT_EQUAL(fewestCoinsFor(97, coins), 6);
}
