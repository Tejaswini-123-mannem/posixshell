#include "prompt.h"
#include "runcommands.h"
#include "builtins.h"
#include "autocomplete.h"
#include <iostream>
#include <string>
#include <readline/readline.h>
#include <readline/history.h>
#include<bits/stdc++.h>
#include<pwd.h>
using namespace std;
string getHistoryFile(){
    // char path[256];
    // getcwd(path,sizeof(path));
    // string path1(path);
    return "./.myshell_history";
}
int main() {
    initShellHome();
    string histFile = getHistoryFile();

    read_history(histFile.c_str());
    stifle_history(20);
    while (true) {
    init_autocomplete();
   
    char *line = readline(getPrompt().c_str());  
    if (!line) break;  
    string input(line);
    free(line);

    if (input.empty()) continue; 
    add_history(input.c_str()); 
     write_history(histFile.c_str());
    history_truncate_file(histFile.c_str(), 20);
        if(input=="exit")return 0;
        vector<string> commands=stringtokenizer(input);
        for(auto &x:commands){
        vector<string> tokens = tokenize(x);
        bool handled = runcommands(tokens);
        //cout<<handled;
        if (!handled) {
            cerr << "Command not found (yet): " << tokens[0] << "\n";
        }
    }
    }
     
   
    return 0;
}
