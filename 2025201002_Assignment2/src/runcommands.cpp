#include "runcommands.h"
#include "system.h"
#include "builtins.h"
#include <fcntl.h>
#include<sys/wait.h>
#include<bits/stdc++.h>
#include<unistd.h>
using namespace std;
bool runcommands(vector<string> &tokens){
string s=tokens.back();
if(s=="&" || s.back()=='&'){
    if(tokens[0]=="pwd" || tokens[0]=="cd" || tokens[0]=="ls" || tokens[0]=="echo" || tokens[0]=="pinfo"){cout<<"in background process we cna't run builtin functions"<<endl;return true;}
    return foreback(tokens);}

    bool ispipe=false;
    
     for(long unsigned int i=0;i<tokens.size();i++){
        if(tokens[i]=="|"){ispipe=true;break;}
    }
    if(ispipe){
        vector<vector<string>> v;
        vector<string> current;
        for(long unsigned int i=0;i<tokens.size();i++){
            if(tokens[i]=="|"){
                if(!current.empty())
                v.push_back(current);
                current.clear();
            }
            else{current.push_back(tokens[i]);}
        }
        if(!current.empty())v.push_back(current);
        int temp=STDIN_FILENO;
        for(unsigned long int i=0;i<v.size();i++){
            int pipefd[2];
            if(i<v.size()-1){ if(pipe(pipefd)==-1){perror("pipe failed");return true;}}
            pid_t pid=fork();
            if(pid<0){perror("fork failed");return true;}
            if(pid==0){
            if(temp!=STDIN_FILENO){dup2(temp,STDIN_FILENO);close(temp);} 
            if(i<v.size()-1){dup2(pipefd[1],STDOUT_FILENO);close(pipefd[0]);close(pipefd[1]);}
            int infd=-1,outfd=-1;
            for(unsigned long int  j=0;j<v[i].size();j++){
                if(v[i][j]=="<"){if (j + 1 >= v[i].size()) { perror("missing filename after >>"); _exit(1); }infd=open(v[i][j+1].c_str(),O_RDONLY);if(infd<0){perror("input file doesnot exist");_exit(1);}
            v[i].erase(v[i].begin()+j,v[i].begin()+j+2);j--;}
            else if(v[i][j]==">"){if (j + 1 >= v[i].size()) { perror("missing filename after >>"); _exit(1); }outfd=open(v[i][j+1].c_str(),O_WRONLY|O_CREAT|O_TRUNC,0644);if(outfd<0){perror("output file doesnot exist");_exit(1);}
            v[i].erase(v[i].begin()+j,v[i].begin()+j+2);j--;}
            else if(v[i][j]==">>"){if (j + 1 >= v[i].size()) { perror("missing filename after >>"); _exit(1); }outfd=open(v[i][j+1].c_str(),O_WRONLY|O_CREAT|O_APPEND,0644);if(outfd<0){perror("output file doesnot exist");_exit(1);}
             v[i].erase(v[i].begin()+j,v[i].begin()+j+2);j--;}
              if(infd!=-1){dup2(infd,STDIN_FILENO);close(infd);}
              if(outfd!=-1){dup2(outfd,STDOUT_FILENO);close(outfd);}
            }
            executebuiltins(v[i],true);
            _exit(1);
            }
            if(i<v.size()-1){close(pipefd[1]);}
            if(temp!=STDIN_FILENO){close(temp);}
            if(i<v.size()-1)temp=pipefd[0];
           
        }
        for(long unsigned int  i=0;i<v.size();i++){
            wait(nullptr);}


        return true;
    }
    int infd=-1,outfd=-1;
    int realin=-1,realout=-1;

   
    for(long unsigned int i=0;i<tokens.size();i++){
        if(tokens[i]=="<"){
            infd=open(tokens[i+1].c_str(),O_RDONLY);
            if(infd<0){perror("input file doesnot exist");return true;}
            tokens.erase(tokens.begin()+i,tokens.begin()+i+2);i--;
        }
        else if(tokens[i]==">"){
            outfd=open(tokens[i+1].c_str(),O_WRONLY|O_CREAT|O_TRUNC,0644);
            if(outfd<0){perror("outfile can't create or open");return true;}
            tokens.erase(tokens.begin()+i,tokens.begin()+i+2);i--;
        }
        else if(tokens[i]==">>"){
            outfd=open(tokens[i+1].c_str(),O_WRONLY|O_CREAT|O_APPEND,0644);
             if(outfd<0){perror("outfile can't create or open");return true;}
            tokens.erase(tokens.begin()+i,tokens.begin()+i+2);i--;

        }
        // else if(tokens[i]=="2>"){
        //     errfd=open(tokens[i+1].c_str(),O_WRONLY|O_CREAT|O_TRUNC,0644);
        //     if(errfd<0){perror("error file can't open or create");return true;}
        //     tokens.erase(tokens.begin()+i,tokens.begin()+i+2);i--;
        // }
    }
    //character arry conversion
    if(infd!=-1){realin=dup(STDIN_FILENO);dup2(infd,STDIN_FILENO);close(infd);}
    if(outfd!=-1){realout=dup(STDOUT_FILENO);dup2(outfd,STDOUT_FILENO);close(outfd);}
    //if(errfd!=-1){realerr=dup(STDERR_FILENO);dup2(errfd,STDERR_FILENO);close(errfd);}
    bool x=executebuiltins(tokens,false);
    if(realin!=-1){dup2(realin,STDIN_FILENO);close(realin);}
    if(realout!=-1){dup2(realout,STDOUT_FILENO);close(realout);}
    //if(realerr!=-1){dup2(realerr,STDERR_FILENO);close(realerr);}
    return x;

}
