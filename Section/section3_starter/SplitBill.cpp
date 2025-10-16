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
#include "testing/SimpleTest.h"
#include "testing/TextUtils.h"
#include "set.h"
#include "error.h"
#include "map.h"
using namespace std;

/*
 * Function: listPossiblePayments
 * -------------------------------
 * Write a function that takes as input a total amount of money
 * to pay (in dollars) and a set of all the people who ordered
 * something, then lists off every possible way you could split
 * the bill, assuming everyone pays a whole number of dollars.
 */


void help(int amount, Vector<string>& people, Map<string, int>& result) {
     if (people.isEmpty()) {
        if (amount == 0) {
             cout << result << endl;
        }
        return;
     }

     string currentPerson = people[0];
     Vector<string> remainingPeople = people.subList(1);

     for (int i = 0; i <= amount; i++) {
         result[currentPerson] = i;
         help(amount - i, remainingPeople,result);
     }
 }

void listPossiblePayments(int total, const Set<string>& people) {

    Vector<string> peoples;

    for (string p : people) {
        peoples.add(p);
    }

    Map<string, int> res;
    help(total,peoples,res);
}

/* * * * * Provided Tests Below This Point * * * * */

/*
 * Since this is a void function, we don't have a return value to verify with.
 * We will instead just run your code to make sure there is no obvious error.
 */
PROVIDED_TEST("Provided Test: Run the provided example. There should be 15 entries.") {
    Set<string> s = {"A", "B", "C"};
    listPossiblePayments(4, s);
}
