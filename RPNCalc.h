#ifndef __RPNCALC_H__
#define __RPNCALC_H__

#include <string>
#include <cstdio>
#include <cctype>
#include <iostream>
#include "RPNCalc.h"
#include "Datum.h"
#include "DatumStack.h"
#include "parser.h"

/*
* RPNCalc.h
*
initializes all fuctions used to create the RPNCalc simulation. Functions
 utilize the limited avalible vector manipulation functions within datumStack. 
 This simulation repededly reads in strings from the input stream, which ever 
one is chosen by the user - this could be a file, string, or cin. After 
identifying the command given the program responds by either manipulating the 
stack, printing something out, or cerr'ing an error.
*/


class RPNCalc{
    public:
    void run();
    bool got_int(string s, int *resultp);

    private:
    void op1(string op, Datum oneD, Datum twoD);
    void exec();
    void file();
    void queryLoop(istream *input);
    Datum getNpop();
    void opIf();
    void clear();
    void drop();
    void dup();
    void swap();
    void words(string command);

    DatumStack daStack;
    bool quit;

};

#endif
