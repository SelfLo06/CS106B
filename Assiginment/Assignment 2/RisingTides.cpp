#include "RisingTides.h"
#include "GUI/SimpleTest.h"
#include "queue.h"
#include "set.h"
using namespace std;

int v[4][2] = {{1,0},{0,1},{-1,0},{0,-1}};

Grid<bool> floodedRegionsIn(const Grid<double>& terrain,
                            const Vector<GridLocation>& sources,
                            double height) {
    /* TODO: Delete this line and the next four lines, then implement this function. */
    // 简化的BFS，注意这里把Queue换成Stack使用DFS也可以实现，而且两种方法的时间复杂度是相同的，都与网格的格子数量成正比
    //Queue<GridLocation> queue;
    Stack<GridLocation> stack;
    Grid<bool> flooded = Grid<bool>(terrain.numRows(),terrain.numCols(),false);

    for (GridLocation source: sources) {
        if (height >= terrain[source.row][source.col]) {
        //queue.enqueue(source);
            stack.push(source);
        flooded[source.row][source.col] = true;
        }
    }

    //while (!queue.isEmpty()) {
    while (!stack.isEmpty()) {
        //GridLocation toProcess = queue.dequeue();
        GridLocation toProcess = stack.pop();

        for (int i = 0; i < 4; i++) {
            GridLocation neighbor = {toProcess.row + v[i][0], toProcess.col + v[i][1]};
            if (terrain.inBounds(neighbor) && !flooded[neighbor.row][neighbor.col] && height >= terrain[neighbor.row][neighbor.col]) {
                //queue.enqueue(neighbor);
                stack.push(neighbor);
                flooded[neighbor.row][neighbor.col] = true;
            }
        }
    }

    return flooded;
}


/***** Test Cases Below This Point *****/
PROVIDED_TEST("Nothing gets wet if there are no water sources.") {
    Grid<double> world = {
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 }
    };

    Vector<GridLocation> sources = {
        // empty
    };

    /* There are no water sources, so nothing should be underwater. */
    Grid<bool> water = floodedRegionsIn(world, sources, 1.0);
    Grid<bool> expected = {
        { false, false, false },
        { false, false, false },
        { false, false, false }
    };

    EXPECT_EQUAL(water, expected);
}

PROVIDED_TEST("Everything gets wet if all locations are below the water level.") {
    Grid<double> world = {
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 }
    };

    Vector<GridLocation> sources = {
        { 0, 0 }
    };

    /* Everything should flood; there are no barriers to stop the water. */
    Grid<bool> water = floodedRegionsIn(world, sources, 1.0);
    Grid<bool> expected = {
        {  true,  true,  true },
        {  true,  true,  true },
        {  true,  true,  true }
    };

    EXPECT_EQUAL(water, expected);
}

PROVIDED_TEST("Water can't cross a vertical levee.") {
    Grid<double> world = {
        { 0, 2, 0 },
        { 0, 2, 0 },
        { 0, 2, 0 }
    };

    Vector<GridLocation> sources = {
        { 0, 0 }
    };

    /* Only locations to the left of the barrier should be under water. */
    Grid<bool> water = floodedRegionsIn(world, sources, 1.0);
    Grid<bool> expected = {
        {  true, false, false },
        {  true, false, false },
        {  true, false, false }
    };

    EXPECT_EQUAL(water, expected);
}

PROVIDED_TEST("Water can't cross a diagonal levee.") {
    Grid<double> world = {
        { 0, 0, 2 },
        { 0, 2, 0 },
        { 2, 0, 0 }
    };

    Vector<GridLocation> sources = {
        { 0, 0 }
    };

    /* Water only flows in the four cardinal directions, so it can't
     * pass through the barrier. Only the top should be flooded.
     */
    Grid<bool> water = floodedRegionsIn(world, sources, 1.0);
    Grid<bool> expected = {
        {  true,  true, false },
        {  true, false, false },
        { false, false, false }
    };

    EXPECT_EQUAL(water, expected);
}

PROVIDED_TEST("Water can't flow diagonally.") {
    Grid<double> world = {
        { 0, 2, 0 },
        { 2, 0, 2 },
        { 0, 2, 0 }
    };

    Vector<GridLocation> sources = {
        { 1, 1 }
    };

    /* Water should be trapped in the center, since it can't move
     * diagonally.
     */
    Grid<bool> water = floodedRegionsIn(world, sources, 1.0);
    Grid<bool> expected = {
        { false, false, false },
        { false,  true, false },
        { false, false, false }
    };

    EXPECT_EQUAL(water, expected);
}

PROVIDED_TEST("Water can flow in all cardinal directions.") {
    Grid<double> world = {
        { 2, 0, 2 },
        { 0, 0, 0 },
        { 2, 0, 2 }
    };

    Vector<GridLocation> sources = {
        { 1, 1 }
    };

    /* The water in this case should flow up, down, left, and right. */
    Grid<bool> water = floodedRegionsIn(world, sources, 1.0);
    Grid<bool> expected = {
        { false,  true, false },
        {  true,  true,  true },
        { false,  true, false }
    };

    EXPECT_EQUAL(water, expected);
}

PROVIDED_TEST("Water can flow from multiple sources.") {
    Grid<double> world = {
        { 0, 0, 2 },
        { 0, 2, 0 },
        { 2, 0, 0 }
    };

    Vector<GridLocation> sources = {
        { 0, 0 },
        { 2, 2 }
    };

    /* Everything except the levee should be under water. */
    Grid<bool> water = floodedRegionsIn(world, sources, 1.0);
    Grid<bool> expected = {
        {  true,  true, false },
        {  true, false,  true },
        { false,  true,  true }
    };

    EXPECT_EQUAL(water, expected);
}

PROVIDED_TEST("Handles asymmetric worlds and non-square grids") {
    Grid<double> world = {
        { 3, 1, 4, 1 },
        { 5, 9, 2, 6 },
        { 5, 3, 5, 8 }
    };

    /* Initial test - water shouldn't leak out from the 2 if the height is 3.5. */
    Vector<GridLocation> sources = {
        { 1, 2 }
    };

    Grid<bool> expected = {
        { false, false, false, false },
        { false, false,  true, false },
        { false, false, false, false },
    };

    EXPECT_EQUAL(floodedRegionsIn(world, sources, 3.5), expected);

    /* Now, increase the water height to 4.5. */
    expected = {
        {  true,  true,  true,  true },
        { false, false,  true, false },
        { false, false, false, false },
    };

    EXPECT_EQUAL(floodedRegionsIn(world, sources, 4.5), expected);

    /* Now, increase the water height to 5.5. */
    expected = {
        {  true,  true,  true,  true },
        {  true, false,  true, false },
        {  true,  true,  true, false },
    };

    EXPECT_EQUAL(floodedRegionsIn(world, sources, 5.5), expected);

    /* Now, increase the water height to 6.5. */
    expected = {
        {  true,  true,  true,  true },
        {  true, false,  true,  true },
        {  true,  true,  true, false },
    };

    EXPECT_EQUAL(floodedRegionsIn(world, sources, 6.5), expected);

    /* Now, increase the water height to 9.5. */
    expected = {
        {  true,  true,  true,  true },
        {  true,  true,  true,  true },
        {  true,  true,  true,  true },
    };

    EXPECT_EQUAL(floodedRegionsIn(world, sources, 9.5), expected);
}

PROVIDED_TEST("Stress test: Handles a large, empty world quickly.") {
    Grid<double> world(100, 100); // Large world, everything defaults to 0 height.
    Vector<GridLocation> sources = {
        { 0, 0 }
    };

    /* This may take a long time to complete if the solution is inefficient. Look
     * for things like
     *
     * 1. passing around large objects by *value* rather than by *reference*,
     * 2. revisiting the same squares multiple times (e.g. flooding the same
     *    cell many times due to not checking if something is flooded),
     *
     * etc.
     */
    Grid<bool> water = floodedRegionsIn(world, sources, 1.0);
    EXPECT_EQUAL(water.numRows(), world.numRows());
    EXPECT_EQUAL(water.numCols(), world.numCols());

    /* Everything should be flooded. */
    for (int row = 0; row < world.numRows(); row++) {
        for (int col = 0; col < world.numCols(); col++) {
            EXPECT_EQUAL(water[row][col], true);
        }
    }
}

STUDENT_TEST("Source is an 'island' above the water level.") {
    /* * 测试目的：检查当水源点本身的海拔高于水位时，程序是否能正确处理。
     * 在这种情况下，水不应该从这个源点流出，任何地方都不应该被淹没。
     */
    Grid<double> world = {
        { 0, 0, 0 },
        { 0, 5, 0 }, // 中间是一个海拔为 5 的高点
        { 0, 0, 0 }
    };

    // 将唯一的源点设置在这个高点上
    Vector<GridLocation> sources = {
        { 1, 1 }
    };

    // 水位为 1.0，远低于源点的海拔 5.0
    Grid<bool> water = floodedRegionsIn(world, sources, 1.0);

    // 预期结果：没有任何地方被淹没
    Grid<bool> expected = {
        { false, false, false },
        { false, false, false },
        { false, false, false }
    };

    EXPECT_EQUAL(water, expected);
}

STUDENT_TEST("Water must flow around a 'U-shaped' barrier.") {
    /* * 测试目的：检验算法是否能处理需要“绕路”的复杂情况。
     * 水源在一侧，需要绕过一个U型的堤坝才能淹没另一片区域。
     * 这可以确保广度优先搜索（BFS）的完整性。
     */
    Grid<double> world = {
        { 0, 2, 0, 0, 0 }, // 0 代表低地, 2 代表高墙 (堤坝)
        { 0, 2, 2, 2, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 2, 2, 2, 0 },
        { 0, 2, 0, 0, 0 }
    };

    // 水源在左上角
    Vector<GridLocation> sources = {
        { 0, 0 }
    };

    // 水位为 1.0
    Grid<bool> water = floodedRegionsIn(world, sources, 1.0);

    // 预期结果：水会从左侧的通道流下，淹没中间区域，并向上蔓延到U型内部
    Grid<bool> expected = {
        {  true, false,  true,  true,  true },
        {  true, false, false, false,  true },
        {  true,  true,  true,  true,  true },
        {  true, false, false, false,  true },
        {  true, false,  true,  true,  true }
    };

    EXPECT_EQUAL(water, expected);
}
