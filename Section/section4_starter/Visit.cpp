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
 * Function: canVisitAllSites
 * ---------------------------
 * Write a function that takes as input a list of all the
 * sites you’d like to visit and an amount of free time
 * available to you and returns whether it’s possible to
 * visit all those sites in the allotted time (assume you’ve
 * already factored inthe cost of speaking at each site
 * and that you’re just concerned about the travel time.)
 */
Vector<GPoint> removeAt(Vector<GPoint> sites, int index) {
    sites.remove(index);
    return sites;
}

double distanceBetween(const GPoint& one, const GPoint& two) {
    double dx = one.x - two.x;
    double dy = one.y - two.y;
    return sqrt(dx * dx + dy * dy);
}

bool canVisitAllSitesRec(const Vector<GPoint>& sites, double timeAvailable,
                         const GPoint& last, Vector<GPoint>& result) {
    if (sites.isEmpty()) {
        result.clear();
        return true;
    }

    for (int i = 0; i < sites.size(); i++) {
        double dist = distanceBetween(last, sites[i]);

        if (dist <= timeAvailable && canVisitAllSitesRec(removeAt(sites, i), timeAvailable - dist, sites[i], result) )
        {
            result.insert(0,sites[i]);
            return true;
        }
    }

    return false;
}


bool canVisitAllSites(const Vector<GPoint>& sites, double timeAvailable, Vector<GPoint>& result) {
    if (sites.isEmpty()) {
        result.clear();
        return true;
    }

    for (int i = 0; i < sites.size(); i++) {
        if (canVisitAllSitesRec(removeAt(sites, i), timeAvailable, sites[i], result) )
        {
            result.insert(0,sites[i]);
            return true;
        }
    }
    return false;
}

/* * * * * Provided Tests Below This Point * * * * */

PROVIDED_TEST("Provided Test: Simple examples!") {
    Vector<GPoint> sites1 = {{0, 0}, {5, 5}};
    Vector<GPoint> sites2 = {{0, 0}, {2, 2}, {5, 5}};
    Vector<GPoint> res;
    EXPECT_EQUAL(canVisitAllSites(sites1, 8,res), true);
    EXPECT_EQUAL(canVisitAllSites(sites2, 8,res), true);
}
