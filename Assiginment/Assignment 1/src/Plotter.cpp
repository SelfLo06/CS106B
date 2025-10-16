#include "Plotter.h"
#include "strlib.h"
using namespace std;

void runPlotterScript(istream& input) {
    /* TODO: Delete this line and the one after it, then implement this function. */
    bool pen = false;
    PenStyle style = { 1, "black" };
    double x = 0.0;
    double y = 0.0;
    for (string line; getline(input, line); ) {
        Vector<string> commend = stringSplit(line, " ");
        commend[0] = toLowerCase(commend[0]);
        if (startsWith(commend[0],'p')) {
            if (commend[0] == "pendown") {
            pen = true;
            }
            else if (commend[0] == "penup") {
            pen = false;
            }
            else {
                if (commend[0] == "pencolor") {
                    style.color = commend[1];
                }
                else {
                    int width = stringToReal(commend[1]);
                    style.width = width;
                }
            }
        }
        else {
            double x1 = stringToReal(commend[1]);
            double y1 = stringToReal(commend[2]);
            if (commend[0] == "moveabs") {
                if (pen) drawLine(x,y,x1,y1,style);
                x = x1;
                y = y1;
            }
            else {
                if (pen) drawLine(x,y,x + x1,y + y1,style);
                x += x1;
                y += y1;
            }
        }
    }
}
