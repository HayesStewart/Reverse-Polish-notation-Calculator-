#include <cassert>
#include "Datum.h"
#include "DatumStack.h"
#include "parser.h"
#include <sstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

/*
* Unit_tests.h
*
*/

//DATUMSTACK TESTS

//testing size() & isEmpty() functions of dataStack,
//mechanics going from empty stack to one element
void addingFrom0(){
    //initializes DatumStack
    DatumStack tester;
    //checks isEmpty & size
    assert(tester.isEmpty() == true);
    assert(tester.size() == 0);

    //creates and adds new datum
    Datum add(4);
    tester.push(add);
    //checks isEmpty & size
    assert(not tester.isEmpty());
    assert(tester.size() == 1);
}

/**/
//checks arrayConstructor & size() & isEmpty
void arrayInit(){
 
    Datum ex1(5);
    Datum ex2('c');
    Datum ex3(0);
    Datum ex4(true);
    Datum ex5("");
    Datum list[5] = {ex1, ex2, ex3, ex4, ex5};
    
   //initializes DatumStack with datum list
    DatumStack tester(list, 5);

    assert(not tester.isEmpty());
    assert(tester.size() == 5);
}

//tests clear checks if it leaves stack empty
void arrayClear(){
 
    Datum ex1(5);
    Datum ex2('c');
    Datum ex3(0);
    Datum ex4(true);
    Datum ex5("");
    Datum list[5] = {ex1, ex2, ex3, ex4, ex5};
    
   //initializes DatumStack with datum list
    DatumStack tester(list, 5);
    tester.clear();
    //checks if clear works
    assert(tester.isEmpty());
    assert(tester.size() == 0);
}

//checks if size can keep up with repeated adding of datums
void sizeOverload(){
    DatumStack tester;
    Datum ex1(5);
    for(int i = 0; i < 100; i++){
        assert(tester.size() == i);
        tester.push(ex1);
    }
}

//tests tops accuracy with stack & post pop
void topAccuracy(){
    Datum ex1(5);
    Datum ex2('c');
    Datum list[2] = {ex1, ex2};
    DatumStack tester(list, 2);
    assert(tester.top() == ex2);

    tester.pop();
    assert(tester.top() == ex1);
}

//tests if top properly calls a runtime error when empty 
void topErr(){
    //initializes testing variables
    bool runtime_error_thrown = false;
    DatumStack tester;
    string error_message = "";

    try {
        //tries to access top val
        tester.top();
    } catch (const std::runtime_error &e) {
        // if top is correctly implemented, a runtime_error will be thrown,
        runtime_error_thrown = true;
        error_message = e.what();
    }
    //tests errors correct functioning
    assert(runtime_error_thrown);
    assert(error_message == "empty_stack");
}

//tests if pop properly calls a runtime error when empty 
void popErr(){
    //initializes testing variables
    bool runtime_error_thrown = false;
    DatumStack tester;
    string error_message = "";

    try {
        //tries to pop from empty stack
        tester.pop();
    } catch (const std::runtime_error &e) {
        // if correctly implemented, a runtime_error will be thrown,
        runtime_error_thrown = true;
        error_message = e.what();
    }
    //tests errors correct functioning
    assert(runtime_error_thrown);
    assert(error_message == "empty_stack");
}

//pops until empty stack of 5, checks size and top along the way
//tests pop and top
void popOverload(){
 
    Datum ex1(5);
    Datum ex2('c');
    Datum ex3(0);
    Datum ex4(true);
    Datum ex5("");
    Datum list[5] = {ex1, ex2, ex3, ex4, ex5};
    
   //initializes DatumStack with datum list
    DatumStack tester(list, 5);
    for(int i = 5; i > 0; i--){
        assert(tester.size() == i);
        assert(tester.top() == list[i - 1]);
        tester.pop();
    }
    
    assert(tester.isEmpty() == true);
    assert(tester.size() == 0);
}


//PARSER TESTS

//just testing normal RString 
void parserTest0(){
    string data = "1 2 + }";
    istringstream iss(data);
    assert(parseRString(iss) == "{ 1 2 + }");
}

//tests nested loop
void parserTest1(){
    string data = "1 2 + { 4 4 - } - }";
    istringstream iss(data);
    assert(parseRString(iss) == "{ 1 2 + { 4 4 - } - }");
}

//checks multiple nexted loops with bool vals
void parserTest2(){
    string data = "{ #t }{ #f } }";
    istringstream iss(data);
    assert(parseRString(iss) == "{ { #t }{ #f } }");
}

//tests if parser reads additional chars after the brackets even out
void parserTest3(){
    string data = "{ #t }{ #f } } } 2 2 } ";
    istringstream iss(data);
    assert(parseRString(iss) == "{ { #t }{ #f } }");
}

//checks nested file and less inbetween spaces
void parser_embededFiles(){
    string data = "{file.txt}{1}2}";
    istringstream iss(data);
    assert(parseRString(iss) == "{ {file.txt}{1}2}");
}
/**/

//checks the ability to read in new lines as spaces and not double up
void parser_newlines(){
    string data = "{file.txt}\n {1}\n2}";
    istringstream iss(data);
    assert(parseRString(iss) == "{ {file.txt} {1} 2}");
}



//RPNCALC TESTS 

void numbers(){
    string data = "999999999999999";
    istringstream iss(data);
    queryloop(iss);
    assert(daStack.top().isInt());
    assert(daStack.top().getInt() == 999999999999999);
}
