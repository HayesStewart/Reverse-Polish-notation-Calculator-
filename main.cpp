/*
 *  Main.cpp
 *  Hayes Stewart
 *  3/1/2025
 *
 *  CS 15 HW 4 CalcYouLater
 *
 * Main creates an instance of the RPNCalc class and calls the RPNcalc 
 * function runNexecute. This creates begins the simulation, the rest is 
 * controlled by the RPNCalc functions.
 *
 */

#include <iostream>
#include <fstream>
#include <string>
#include "RPNCalc.h"

using namespace std;

/*
 * name:      Main()
 * purpose:   This begins the simulation by creating an instance of RPNCalc
 *            and running the function run and exicute
 * arguments: ...
 * returns:   none
 * effects:   starts the simulation by calling runNexecute
 */
int main(){
        //create a new instance of the metroSim Class
        RPNCalc mySim;
        //calls function Run and Execute on mySim
        mySim.run();
        cerr << "Thank you for using CalcYouLater.\n";
        return 0;
}
