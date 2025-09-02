#include <regex>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

void RegIterFind(string& str, regex& pattern);
string ReadFile (string& path);
void CleanString (string& str);

int main() {
    string file;
    do {
        string path;
        cout << "Input file path (Must be a .txt file): ";
        getline(cin, path);
        CleanString(path);
        file = ReadFile(path);
    } while (file == "Error");
   
    while (true) {
        string userInput;
        cout << '\n' << "Search for Word or Phrase: ";
        getline(cin, userInput);
        if (userInput == "Exit" || userInput == "End") { break; }
        
        string patt = "([^.]+" + userInput + "[^.]+)";
        regex pattern(patt); // regex obj  [^ ]+bur[^ ]+
        RegIterFind(file, pattern);
    }
}


void RegIterFind(string& str, regex& pattern) { 

    sregex_iterator start(str.begin(), str.end(), pattern); // sregex_iterator obj "start" that iterates over the string and finds the pattern
    sregex_iterator end; // By default this is similar to .end(), this can be named anything btw
    int count = 0;
    for (sregex_iterator i = start; i != end; ++i) { 
        //cout << "Found: " << i->str() << " That begins at index: " << i->position() << endl;
        //cout << " And the characters before and after them (respectively) are: " << i->prefix() << " | " << i->suffix() << endl; 
        // could also be (*i).str() etc and is a ptr to an object "regex" so it can access class functions using ->func()
        count++;
        cout << '\n' << "FOUND(" << count << "):" << i->str() << '\n';
       
    }
}

string ReadFile (string& path) {
    ifstream file(path);
    stringstream container;

    if (file.is_open()) {
        container << file.rdbuf();
        return container.str();
    } else {
        cout << "File did not Read" << endl;
        return "Error";
    }
}

void CleanString (string& str) {
    if (str.front() == '"' && str.back() == '"') {
        str = str.substr(1, str.size()-2); // Basically like splicing in python str[1:-1]
    }
}


