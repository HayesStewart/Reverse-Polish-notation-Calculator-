#include <string>
#include <cstdio>
#include <cctype>
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept> 


#include "RPNCalc.h"
#include "Datum.h"
#include "DatumStack.h"
#include "parser.h"

using namespace std;

/*
* RPNCalc.cpp
*
defines fuctions used to create the RPNCalc simulation. Functions utilize the 
limited avalible vector manipulation functions within datumStack. This 
simulation repededly reads in strings from the input stream, which ever one is 
chosen by the user - this could be a file, string, or cin. After identifying 
the command given the program responds by either manipulating the stack, 
printing something out, or cerr'ing an error.
*/

/*
 * Name: got_int 
 * Purpose:    determines whether a string contains an encoding of an
 *             integer value and loads said integer into an integer
 *             variable whose address has been passed to this function.
 *             An integer encoding contains an optional sign and
 *             a sequence of digits.  Extraneous whitespace is
 *             ignored.
 * Parameters: s contains a string that might encode an integer.
 *             resultp contains the address of an integer variable to
 *             store the integer from s in, should the conversion
 *             succeed.
 *             can be parsed from said string
 * Returns:    true if an integer was successfully parsed from the
 *             provided string;
 *             false otherwise (s did not contain a valid integer
 *             encoding)
 * Effects:    *resultp will be set the integer value encoded by s
 *             on success; otherwise it is undetermined (may be set
 *             if there are extra characters after digits)
 *
 * Author: Mark A. Sheldon, Tufts University, Fall 2016
 * Note to students: you do not have to modify this comment!
 */
bool got_int(string s, int *resultp)
{
    char extra;  /* Holds first non-whitespace character after integer */
                 /* Should not match anything:  want "3." to fail      */
    return sscanf(s.c_str(), " %d %c", resultp, &extra) == 1;
}


/*
 * Name: run
 * Purpose:    begins the simulation by calling main function QueryLoop, as 
 *              well as extabilish the proper stream, setting 
 *             nessisary class variable quit, and trying/catching errors.
 * Parameters: None
 * Returns:    None
 * Effects:    calls queryLoop and sets quit to false
 *
 */
void RPNCalc::run(){
    //read in commands from cin as defalt, set priv bool quit to false
    istream* input = &cin; 
    quit = false;
    //grabs error messanges for the try/catch error catcher
    string error_message = "";

    try {
        queryLoop(input);
    } catch (std::runtime_error &e) {
        // if first is correctly implemented, a runtime_error will be thrown,
        error_message = e.what();
        cerr << "Error: " << error_message << endl;
    }
}


/*
 * Name: Query Loop
 * Purpose:    Reads in commands from infile one string at a time and 
 *              responds to each. Checks to see what the command is and
 *               then implements responce (ususally calling a similarly named 
 *              function). Repeats until quit or end of file is reached. 
 *              Calls errors if needed
 * Parameters: Istream* Input -  stream ment for flexibility
 * Returns:    None
 * Effects:    reads strings of input, adds datums to stack, prints messages, 
 *              calls errors if needed
 *
 */
void RPNCalc::queryLoop(istream* input){
    //takes commands string at a time
    string command;
    *input >> command; 
    //runs loop while quit is not called and file not ended
    // runs queryloop with cin input 
    while((not quit) and (not input->eof())){
        //grabs ascii of first char in command - use for command id
        int asciiVal = static_cast<int>(command[0]);

        //if command is number
        if((asciiVal >= 48) and (asciiVal <= 57)){
            daStack.push(Datum(std::stoi(command)));
        }
        //if command is an operator 
        else if(((asciiVal >= 42) and (asciiVal <= 62)) or (command == "mod")){
            //takes top two datums, passes them in to op1 (operatorFunc)
            //getNpop();
            op1(command, getNpop(), getNpop());
        } 
        //if command is a bool, pushes to stack
        else if(asciiVal == 35){ 
            if(command == "#t"){ 
                daStack.push(Datum(true)); 
            }else if(command == "#f"){ 
                daStack.push(Datum(false)); 
            } else {
                cerr << command << ": unimplemented\n"; 
            }
        } 
        //if it starts with an open bracket (rstring)
        else if (asciiVal == 123){ 
            //creates a new datum, parses it, then pushes it to the stack
            daStack.push(Datum(parseRString(input)));        
        }
        //if starts with a letter (specific command)
        else if(asciiVal >= 97 and asciiVal <= 122){
            words(command);
        }else{ 
            cerr << command << ": unimplemented\n"; 
        }   
        //if quit not called, grabs next string
        if (not quit){
            *input >> command;
        }
    }
}


/*
 * Name: Op1
 * Purpose:    Takes in command and responds to specific operation issues. 
 * Parameters: Istream* Input -  stream ment for flexibility
 * Returns:    None
 * Effects:    reads strings of input, adds datums to stack, prints messages, 
 *              calls errors if needed
 *
 */
void RPNCalc::op1(string op, Datum oneD, Datum twoD){
    //each if statement checks if the command is an operation then pushes 
    //result
    if(op == "=="){
        daStack.push(Datum(oneD == twoD));
    } else if(op == "<"){ 
        daStack.push(Datum(oneD < twoD)); 
    } else if(op == ">"){ 
        daStack.push(Datum(twoD < oneD)); 
    } else if(op == "<=" ){ 
        if ((oneD < twoD) and (oneD == twoD)){
            daStack.push(Datum(true)); 
        } else {
            daStack.push(Datum(false)); 
        }
    } else if(op == ">=" ){ 
        if ((twoD < oneD) and (twoD == oneD)){
            daStack.push(Datum(true)); 
        } else {
            daStack.push(Datum(false)); 
        }
    } else if(op == "+"){ 
         daStack.push(Datum(oneD.getInt()+twoD.getInt())); 
    } else if(op == "-" ){ 
        daStack.push(Datum(oneD.getInt()-twoD.getInt())); 
    } else if(op == "*"){ 
        daStack.push(Datum(oneD.getInt()*twoD.getInt())); 
    } else if(op == "/"){ 
        daStack.push(Datum(oneD.getInt()/twoD.getInt())); 
    } else if(op == "mod"){ 
        daStack.push(Datum(oneD.getInt()%twoD.getInt())); 
    }
    else{
        //if op wasnt recognized, cerrs message
        cerr << op << ": unimplemented\n";
    }
}

/*
 * Name: exec()
 * Purpose:    runs the comands within an the Rstring contained in the datum 
 *             on the top of the stack
 * Parameters: None
 * Returns:    None
 * Effects:    Takes off the top datum and then reads in its contents, triggers 
 *             reactions and functions
 *
 */
void RPNCalc::exec(){
    //checks if top is an Rstring 
    if (not daStack.top().isRString()){
        cerr << "Error: cannot execute non rstring\n"; 
    } else {
        string onTop = getNpop().getRString();
         //get rid of first opening and closing bracket
        istringstream input(onTop.substr(2, (onTop.length() - 3)));
        //reloop with RString contents as input
        queryLoop(&input);
    }
}

/*
 * Name: getNpop()
 * Purpose:    used for modularity - returns and removes the top datum on the 
 *          datumStack
 * Parameters: None
 * Returns:    the top datum on the datum stack
 * Effects:    removes the top datum on daStack
 *
 */
Datum RPNCalc::getNpop(){ 
    Datum temp = daStack.top();
    daStack.pop();
    return temp;
}

/*
 * Name: file()
 * Purpose:    opens and executes a cylc file whose file name is held within 
 *             the top datum that must be an rstring datum. 
 * Parameters: None
 * Returns:    None
 * Effects:    removes top datum, finds and opens the file referenced within 
 *             the datum, reads and resonds to the files contents as an input 
 *              stream, returns to reading previously provided stream
 *
 */
void RPNCalc::file(){ 
//grabs the first one and checks if rstring, if isnt calls error
    if (not daStack.top().isRString()){
        cerr << "Error: file operand not rstring\n";                           
    } else {
        //creates a string equil to rstring contents without bracket 
        string onTop = getNpop().getRString();
        ifstream fileInput;
        //opens stream
        fileInput.open(onTop.substr(2, (onTop.length() - 4)));
        if (not fileInput.is_open()) {
            //calls error if unopenable 
            cerr << "Unable to read ";
            cerr << onTop.substr(2, (onTop.length() - 4)) << endl;
        }else {
            //if openable, calls query loop to add to stack 
            queryLoop(&fileInput);
            //calls query loop again to exec what was added
            istringstream iss("exec");
            queryLoop(&iss);
        }
    }
}

/*
 * Name: opIf()
 * Purpose:    Executes the if command. Takes the first 3 datums and depending 
 *             on the value of the last datum - a bool value - pushes either 
 *              the first or secondly grabbed datum back on to the stack.  
 * Parameters: None
 * Returns:    None
 * Effects:    removes and stores top three datums in daStack, checks if they 
 *              are proper types, if not calls an error, checks condition and 
 *              pushes a datum on the stack with a data that depends on the 
 *              conditions boolean value
 *
 */
void RPNCalc::opIf(){
    //grabs and removes top three, sets vars to them
    Datum falseD = getNpop();
    Datum trueD = getNpop();
    Datum conditionD = getNpop();

    //checks if they are right types, calls error if not
    if((not falseD.isRString()) or (not trueD.isRString())){
        cerr << "Error: expected rstring in if branch\n";
    } else if(not conditionD.isBool()) {
        cerr << "Error: expected boolean in if test\n";
    }else {
        //gets val of each datum
        bool conditionB = conditionD.getBool();
        //if condition is true
        if (conditionB){
            //runs
            daStack.push(trueD);
        } else { 
            daStack.push(falseD);
        }
        exec();
    }
}

/*
 * Name: words()
 * Purpose:    Takes in command, discovers its value through if statements then 
 *              responds appropriatly. if not recognized, calls error
 * Parameters: string command found in input stream
 * Returns:    None
 * Effects:    calls another function if command is recognized, if command is 
 *              "quit" changes bool quitter to true, if unrecognizes cerrs 
 *              "unimplimented"
 *
 */
void RPNCalc::words(string command){
    //ifstatements to discover and repsond to the command
    if(command == "exec"){
        exec();
    } else if(command == "quit"){
        //changes quit bool - loop condition to stop query
        quit = true;
    } else if(command == "file"){
        file();
    }else if(command == "print"){
        //calls 
       daStack.printer();
    }else if(command == "if"){
        opIf();
    }else if(command == "clear"){
        clear();
    }else if(command == "dup"){
        dup();
    }else if(command == "swap"){
        swap();
    }else if(command == "drop"){
        drop();
    } else{
        //if starts with a letter but not a command - prints err
    cerr << command << ": unimplemented\n"; 
    }
}

/*
 * Name: clear()
 * Purpose:    clears the contents of daStack
 * Parameters: None
 * Returns:    None
 * Effects:    removes every datum within daStack
 *
 */
void RPNCalc::clear(){
    
    while(not daStack.isEmpty()){
        drop();
    }
}

/*
 * Name: drop()
 * Purpose:    used as a resonce to the drop command, just allows user to 
 *              remove top datum in dastack 
 * Parameters: None
 * Returns:    None
 * Effects:    removes top datum within daStack
 *
 */
void RPNCalc::drop(){
    daStack.pop();
}

/*
 * Name: dup()
 * Purpose:    allows user to add a duplicate datum to the stack, a repeat of 
 *              the top datum
 * Parameters: None
 * Returns:    None
 * Effects:    adds top datum to the stack a second time
 *
 */
void RPNCalc::dup(){
    daStack.push(daStack.top());
}

/*
 * Name: swap()
 * Purpose:    swiches the possition of the top two datums on daStack
 * Parameters: None
 * Returns:    None
 * Effects:    swiches the possitioning of the top two datums on daStack
 *
 */
void RPNCalc::swap(){
    Datum temp1 = getNpop();
    Datum temp2 = getNpop();

    daStack.push(temp1);
    daStack.push(temp2);
}