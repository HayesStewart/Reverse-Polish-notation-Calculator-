#ifndef __DATUMSTACK_H__
#define __DATUMSTACK_H__

#include <cstdlib>
#include <iostream>
#include <vector>
#include "Datum.h"

using namespace std;

/*
* DatumStack.h
*
*/

class DatumStack {
    public: 
        DatumStack();
        DatumStack(Datum data[], int size);

        bool isEmpty();
        void clear();
        int size();
        Datum top();
        void pop();
        void push(Datum d);
        void printer();
    private:
        vector<Datum> data_stack;

};

#endif
