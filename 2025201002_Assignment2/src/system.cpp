#include "system.h"
#include<unistd.h>
#include<bits/stdc++.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<cstring>
#include<stdlib.h>
using namespace std;
bool foreback(vector<string> &tokens){
string s=tokens.back();
int i=0;
if(s=="&"){i=1;tokens.pop_back();}
else if(s.back()=='&'){i=1;tokens.pop_back();s=s.erase(s.size()-1);tokens.push_back(s);}
vector<char *> chararr;
for(auto &t:tokens)chararr.push_back(const_cast<char *>(t.c_str()));
chararr.push_back(nullptr);
pid_t pid=fork();
if(pid==0){if(execvp(chararr[0],chararr.data())==-1){perror("execvp failed");_exit(0);}}
else{
    if(i){cout<<"background process pid:"<<pid<<endl;}
    else{
     int status;
     waitpid(pid,&status,0);
    }
}
return true;
}
