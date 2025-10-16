/*
 * CS106B Section Handout Test Harness: Section 2
 * ----------------------------------------------
 * These problems have been galvanized from years of
 * section handouts that have been worked on by numerous
 * instructors and TA's. Codified for Qt and Ed by Neel
 * Kishnani for Winter 2022.
 *
 * A huge thank you to Keith Schwarz and Julie Zelenski
 * for creating an amazing testing harness!
 */

#include "testing/SimpleTest.h"
#include "set.h"
#include "queue.h"
#include "filelib.h"
#include "simpio.h"
#include "tokenscanner.h"
#include "error.h"
using namespace std;

/*
 * See Stanford library's promptUserForFile function to get
 * a file into a stream format:
 * https://web.stanford.edu/dept/cs_edu/resources/cslib_docs/filelib.html#Function:promptUserForFile
 */


string queueToString(Queue<string>& queue){
    string res;
    while (!queue.isEmpty()) {
        if (queue.peek() != " ") res += " ";
        res += queue.dequeue();
    }
    return res;
}


Set<string> kGramsIn(istream& input, int k) {
    if (k < 0) error("k必须为正");
    TokenScanner scanner(input);
    scanner.addWordCharacters("'");

    Queue<string> kGram;
    Set<string> result;

    while (scanner.hasMoreTokens()) {
        string token = scanner.nextToken();
        if (scanner.getTokenType(token) == TokenScanner::TokenType::WORD) {
            kGram.enqueue(token);

            if (kGram.size() == k) {
                result.add(queueToString(kGram));
            }
        }
    }

    return result;
}

Set<string> wordsIn(istream& input) {
    return kGramsIn(input,1);
}



