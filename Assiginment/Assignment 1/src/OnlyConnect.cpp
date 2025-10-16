/* File: OnlyConnect.cpp
 *
 * TODO: Edit these comments to describe anything interesting or noteworthy in your implementation.
 *
 * TODO: Edit these comments to leave a puzzle for your section leader to solve!
 */
#include "OnlyConnect.h"
#include "GUI/SimpleTest.h"
using namespace std;

bool isVowels(char c){
    switch (c) {
    case 'A':  case 'E' : case 'I' : case 'O': case 'U':case 'a' :case 'e' : case 'i': case 'o': case 'u':
        return true;
        break;
    default:
        return false;
        break;
    }
}

bool isA(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

string onlyConnectize(string phrase) {
    /* TODO: The next few lines just exist to make sure you don't get compiler warning messages
     * when this function isn't implemented. Delete these lines, then implement this function.
     */
    if (phrase.empty()) return "";
    char ch = phrase[0];
    if (!isA(ch) || isVowels(ch)) {
        return onlyConnectize(phrase.erase(0,1));
    }
    //C++ 不保证 + 号两边的求值顺序
    return toUpperCase(string{ch}) + onlyConnectize(phrase.erase(0,1));
}






/* * * * * * Provided Test Cases * * * * * */

PROVIDED_TEST("Converts lower-case to upper-case.") {
    EXPECT_EQUAL(onlyConnectize("lowercase"), "LWRCS");
    EXPECT_EQUAL(onlyConnectize("uppercase"), "PPRCS");
}

PROVIDED_TEST("Handles non-letter characters properly.") {
    EXPECT_EQUAL(onlyConnectize("2.718281828459045"), "");
    EXPECT_EQUAL(onlyConnectize("'Hi, Mom!'"), "HMM");
}

PROVIDED_TEST("Handles single-character inputs.") {
    EXPECT_EQUAL(onlyConnectize("A"), "");
    EXPECT_EQUAL(onlyConnectize("+"), "");
    EXPECT_EQUAL(onlyConnectize("Q"), "Q");
}

/* TODO: You will need to add your own tests into this suite of test cases. Think about the sorts
 * of inputs we tested here, and, importantly, what sorts of inputs we *didn't* test here. Some
 * general rules of testing:
 *
 *    1. Try extreme cases. What are some very large cases to check? What are some very small cases?
 *
 *    2. Be diverse. There are a lot of possible inputs out there. Make sure you have tests that account
 *       for cases that aren't just variations of one another.
 *
 *    3. Be sneaky. Don't just try standard inputs. Try weird ones that you wouldn't expect anyone to
 *       actually enter, but which are still perfectly legal.
 *
 * Happy testing!
 */

STUDENT_TEST("One Last Kiss"){
    EXPECT_EQUAL(onlyConnectize("11451435144876531468541@!#$#$^8%^&^#%&%^U^&I!@$#%&%$^765418765348754618654189654189689748654865349683743865683574865358645364865749638856498646/**/77*/498*/896986/986431986-4/*4*/89653869-4=8964864984-=654-=864"),"");
    EXPECT_EQUAL(onlyConnectize("0ne 1ast ki55"),"NSTK");
}




