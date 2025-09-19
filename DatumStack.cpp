#include <cstdlib>
#include <iostream>
#include <vector>
#include "DatumStack.h"

using namespace std;

/*
* DatumStack.cpp
*
initializes all funcitons, vector, and variables used to make the datumStack 
funciton. Allows for limitied use of the vector commands. 
*/

/*
 * Name: DatumStack() - default constructor
 * Purpose:    Needed for valgrind to make up for externally initialized 
 *              DatumStack (daStack within RPNCalc.h)
 * Parameters: none
 * Returns:    None
 * Effects:    none - for valgrind
 *
 */
DatumStack::DatumStack(){
}

/*
 * Name: DatumStack() - array constructor
 * Purpose:   adds contents of a datum array passed 
 *          in as an argument to a datumStack
 * Parameters: Datum array, int size representign size of array
 * Returns:    None
 * Effects:    Adds datums to a datum stack
 *
 */
DatumStack::DatumStack(Datum data[], int size){
    for(int i = 0; i < size; i++){
        data_stack.push_back(data[i]);
    }
}

/*
 * Name: isEmpty() 
 * Purpose:    Checks if DatumStack is empty
 * Parameters: Datum array, int size representign size of array
 * Returns:    None
 * Effects:    Adds datums to a datum stack
 *
 */
bool DatumStack::isEmpty(){
    return (data_stack.size() == 0);
}

/*
 * Name: clear() 
 * Purpose:    emptys the datum stack of all its datums 
 * Parameters: none
 * Returns:    None
 * Effects:    deletes contents of a datum stack
 *
 */
void DatumStack::clear(){
    data_stack.clear();
}

/*
 * Name: size() 
 * Purpose:    returns number of datums within a datumStack
 * Parameters: none
 * Returns:    int representing number of datums
 * Effects:    none
 *
 */
int DatumStack::size(){
    return data_stack.size();
}

/*
 * Name: top() 
 * Purpose:    returns the top datum in the datum stack
 * Parameters: none
 * Returns:    datum on the top of the stack
 * Effects:    none
 *
 */
Datum DatumStack::top(){
    if(isEmpty()){
        throw std::runtime_error("empty_stack");
    }else {
        return data_stack.back();
    }
}

/*
 * Name: pop() 
 * Purpose:    removes the topmost datum in the datum stack
 * Parameters: none
 * Returns:    none
 * Effects:    removes and deletes the top most datum in the datum stack
 *
 */
void DatumStack::pop(){
    if(isEmpty()){
        throw std::runtime_error("empty_stack");
    }else {
        data_stack.pop_back();
    }
}

/*
 * Name: push() 
 * Purpose:    adds provided datum on to the top of the stack
 * Parameters: Datum d 
 * Returns:    none
 * Effects:    adds datum to the top of the datum stack
 *
 */
void DatumStack::push(Datum d){
    data_stack.push_back(d);
}


/*
 * Name: printer() 
 * Purpose:    prints top datum on the datumstack
 * Parameters: none
 * Returns:    none
 * Effects:    couts a datum 
 *
 */

void DatumStack::printer(){
    //checks 
    string error_message = "";
    try {
        // runs queryloop with cin input 
        cout << top().toString() << endl;
    } catch (runtime_error &e) {

        // if first is correctly implemented, a runtime_error will be thrown,
        error_message = e.what();
        cerr << "Error: " << error_message << endl;
    }
    
}

