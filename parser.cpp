/*
*  Parser.cpp
* 
*/

#include <string>
#include <vector>
#include "parser.h"
#include "Datum.h"
#include "DatumStack.h"

using namespace std;


/*
ParseRString
*/
string parseRString(istream *input){
    //initilizes vars
    string fileContents = "{ ";
    int bracketCounter = 1;
    char ch;
    //grabs first char
    input->get(ch);
    //file reader loop begins
    
    while(not input->eof()){
        //checks if brackets are even, ends loop if so
        if(bracketCounter == 0){ return fileContents; }

        //updates bracket Counter
        if(ch == '{') { bracketCounter++; }
        if(ch == '}') { bracketCounter--; }
        
        //reads new lines as spaces
        if(ch == '\n'){ ch = ' '; }

        //accounts for double spaces
        if(not ((fileContents.back() == ' ') and (ch == ' '))){ 
            fileContents += ch; 
        }

        //moves on to next char
        input->get(ch);
    }
    //returns string
    return fileContents;
}
