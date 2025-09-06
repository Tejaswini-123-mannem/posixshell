#include "builtins.h"
#include "prompt.h"
#include "system.h"
#include<bits/stdc++.h>
#include <readline/readline.h>
#include <readline/history.h>
#include<sys/stat.h>
#include<dirent.h>
#include<pwd.h>
#include<grp.h>
using namespace std;
static string lastdir="";
vector<string> stringtokenizer(string &input){
    
    vector<string> commands; 
    char* dup=strdup(input.c_str());//c_str() cstyle string conversion
    char *token=strtok(dup,";");
    while(token!=nullptr){
     string command=token;
     size_t start = command.find_first_not_of(" \t"); //include both space and tab space
     size_t end = command.find_last_not_of(" \t"); 
     if (start != string::npos) { commands.push_back(command.substr(start, end - start + 1)); }
     token=strtok(nullptr,";");//start from the index where token has prevserved
    }
    free(dup);
    return commands;
}
vector<string> tokenize(string &commands){
    vector<string> tokens;
    string token;
    int quote=0;
    char quotechar='\0';
    for(long unsigned int i=0;i<commands.size();i++){
        char c=commands[i];
        if(c=='"' || c=='\'' || c== '`'){
            if(quote==0){quote=1;quotechar=c;}
            else if(c==quotechar)quote=0;
            continue;
        }
        else if(c=='>' || c=='<'){
            if(!token.empty()){tokens.push_back(token);token.clear();}
            if(c=='>' && i+1<commands.size() && commands[i+1]=='>'){tokens.push_back(">>");i++;}
            //else if(c=='2' && i+1<commands.size() && commands[i+1]=='>'){tokens.push_back("2>");i++;}
            else {tokens.push_back(string(1,c));}
            continue;
        }
            else if (c == '|') {if (!token.empty()) {tokens.push_back(token);token.clear();}
            tokens.push_back("|");
            continue;
        }
        else {if(isspace(c)){if(!token.empty()){tokens.push_back(token);token.clear();}continue;}}
        token.push_back(c);

    }
    if(!token.empty())tokens.push_back(token);
    token.clear();
    // if(quote==1){cout<<"\n>";string}
    // for(auto &x:tokens)cout<<x<<" ";
    return tokens;
}
bool search(string token,string s){
DIR *direc=opendir(s.c_str());
if(!direc){perror("can't open directory in search");return false;}
struct dirent *var;
string filename;
struct stat filestat;
while((var=readdir(direc))!=nullptr){
filename=var->d_name;
if(filename=="." || filename=="..")continue;
string filepath=s+"/"+filename;
if(stat(filepath.c_str(),&filestat)==-1){//perror("can't open file in serach");
    continue;}
if(S_ISDIR(filestat.st_mode)){if(filename==token){closedir(direc);return true;}else{ if(search(token,filepath)){closedir(direc);return true;}}}
else{if(token==filename){closedir(direc);return true;}}
}
closedir(direc);
return false;
}
bool executebuiltins(vector<string> &tokens,bool ispipeline){
    //for(size_t i=0;i<tokens.size();i++)cout<<tokens[i];
    if(tokens.size()==0)return true;
    string command=tokens[0];
    if(command=="pwd"){
    char cwd[PATH_MAX];//max path file in ubuntu usually 4096 
    if(getcwd(cwd,sizeof(cwd))!=nullptr)
    cout<<cwd<<endl;
    return true;
    }
    else if(command=="echo"){
    if(tokens.size()==1){cout<<"\n";return true;}
    for(size_t i=1;i<tokens.size();i++){
    cout<<tokens[i];
    if(i<tokens.size()-1)cout<<" ";
    }
    cout<<endl;
    return true;
    }
    else if(command=="cd"){
       // cout<<"cd";
    if(tokens.size()>2){cout<<"Invalid no of argumnets\n";return false;}
    char cwd[PATH_MAX];
    getcwd(cwd,sizeof(cwd));
    string currdir=cwd;
    string targetdir="";
    if(tokens.size()==1){extern string shellHome;targetdir=shellHome;}
    else{
        string arg=tokens[1];
        if(arg=="."){targetdir=currdir;}
        else if(arg==".."){targetdir=currdir+"/..";}
        else if(arg=="-"){if(lastdir.empty()){cerr<<"No last directory\n";return true;}targetdir=lastdir;}
        else if(arg=="~"){extern string shellHome;targetdir=shellHome;}
        else targetdir=arg;
        
    }
    if(chdir(targetdir.c_str())==-1){cerr<<"directory not changed\n";return true;}
        else lastdir=currdir;
        return true;
    }
    else if(command=="history"){
    if(tokens.size()>2){return true;}
    int start = max(0, history_length - 10); 
    if(tokens.size()==2){
         int in=stoi(tokens[1]);
      if(in>history_length)in=history_length;
        if(start<=10){start=history_length-in;}else{start+=(10-in);}}
    HIST_ENTRY **the_list = history_list();
    for (int i = start; i < history_length; i++) {
        cout << (i+1)<< "  " << the_list[i]->line << endl;}
    return true;
    }
    else if(command=="ls"){
    vector<string> comm;
    bool showhidden=false;
    bool showlist=false;
    for(size_t i=1;i<tokens.size();i++){
        if(tokens[i]=="-a"){showhidden=true;}
        else if(tokens[i]=="-l"){showlist=true;}
        else if(tokens[i]=="-al" || tokens[i]=="-la"){showhidden=true;showlist=true;}
        else{if(tokens[i]=="~"){extern string shellHome;comm.push_back(shellHome);}else {comm.push_back(tokens[i]);}}
    }
    if(comm.size()==0)comm.push_back(".");//current working directory
    for(size_t i=0;i<comm.size();i++){
        if(comm.size()>1)cout<<comm[i]<<endl;
    // char currdir[1024];
    // getcwd(currdir,sizeof(currdir));
    DIR* dir=opendir(comm[i].c_str());
    struct stat filestat;
    if(stat(comm[i].c_str(),&filestat)==-1){perror("provide correct path in ls");return true;}
    if(!(S_ISDIR(filestat.st_mode))){cout<<comm[i]<<endl;return true;}
    if(!dir){perror("can't open directory in ls ");return true;}
    struct dirent *entry1;
    string name1;
    if(showlist){
        long total=0;
        while((entry1=readdir(dir))!=nullptr){
        name1=entry1->d_name;
        if(!showhidden && name1[0]=='.'){continue;}
        string fullpath1=comm[i]+"/"+name1;
         struct stat filestat;
         if(stat(fullpath1.c_str(),&filestat)==-1){
        perror("provide correct path in ls");return true;}
        total+=filestat.st_blocks;
        }
        cout<<"total:"<<total/2<<endl;
    }
   rewinddir(dir);   // reset to beginning

    struct dirent *entry;
    string name;
    while((entry=readdir(dir))!=nullptr){
        name=entry->d_name;
        if(!showlist){
        if(!showhidden && name[0]=='.')continue;
        cout<<name<<"\n";}
        else{
        if(!showhidden && name[0]=='.')continue;
        string fullpath=comm[i]+"/"+name;
         struct stat filestat;
         if(stat(fullpath.c_str(),&filestat)==-1){
        perror("provide correct path in ls");return true;}
         cout<<(S_ISDIR(filestat.st_mode)?"d":"-");
         cout<<((filestat.st_mode & S_IRUSR)?"r":"-");
         cout<<((filestat.st_mode & S_IWUSR)?"w":"-");
         cout<<((filestat.st_mode & S_IXUSR)?"x":"-");
         cout<<((filestat.st_mode & S_IRGRP)?"r":"-");
         cout<<((filestat.st_mode & S_IWGRP)?"w":"-");
         cout<<((filestat.st_mode & S_IXGRP)?"x":"-");
         cout<<((filestat.st_mode & S_IROTH)?"r":"-");
         cout<<((filestat.st_mode & S_IWOTH)?"w":"-");
         cout<<((filestat.st_mode & S_IXOTH)?"x":"-");
         cout<<" "<<filestat.st_nlink;

         cout<<" "<<getpwuid(filestat.st_uid)->pw_name;
         cout<<" "<<getgrgid(filestat.st_gid)->gr_name;
         cout<<" "<<filestat.st_size;
         char timebuf[256];
         strftime(timebuf,sizeof(timebuf),"%b %d %H:%M",localtime(&filestat.st_mtime));
         cout<<" "<<timebuf;
         cout<<" "<<name<<endl;
        }

    }
    closedir(dir); 
    if (i < comm.size() - 1) std::cout << "\n";
    }
    return true;
    }
    else if(command=="pinfo"){
    if(tokens.size()>2){return true;}
    pid_t pid;
    if(tokens.size()==1){pid=getpid();}
    else pid=stoi(tokens[1]);
    string stat="/proc/"+to_string(pid)+"/stat";
    FILE *fp=fopen(stat.c_str(),"r");
    if(!fp){perror("fopen stat file error in pinfo");return true;}
    string status="/proc/"+to_string(pid)+"/status";
    FILE *fp1=fopen(status.c_str(),"r");
    if(!fp1){perror("fopen status file error in pinfo");return true;}
    string exefile="/proc/"+to_string(pid)+"/exe";
    //cout<<pid<<endl;
    int pid1,ppid,pgrp,sessionid,tty_nr,tpgid;
    char comm[2048],state;
    fscanf(fp,"%d %s %c %d %d %d %d %d ",&pid1,comm,&state,&ppid,&pgrp,&sessionid,&tty_nr,&tpgid);
    string state1(1,state);//take first character
    if(pgrp==tpgid)state1+='+';//if foregorund;
    cout<<pid1<<" "<<comm<<" "<<state1<<" "<<ppid<<" "<<pgrp<<" "<<pgrp<<" "<<sessionid<<" "<<tty_nr<<" "<<tpgid<<endl;
    cout<<"pid: "<<pid1<<endl;
    cout<<"process state:  "<<state1<<endl;
    fclose(fp);
    char line[256];
    while(fgets(line,sizeof(line),fp1)){
        if(strncmp(line,"VmSize:",7)==0){cout<<line;}
    }
    fclose(fp1);
    char pathbuf[2048];
    readlink(exefile.c_str(),pathbuf,sizeof(pathbuf)-1);
    cout<<"executable path:  "<<pathbuf<<endl;
    return true;
    }
    else if(command=="search"){
    if(tokens.size()!=2)return true;
    char cwd[256];
    getcwd(cwd,sizeof(cwd));
    string currdir(cwd);
if(search(tokens[1],currdir))cout<<"true"<<endl;
else cout<<"false"<<endl;
return true;
}

    else {
        if(ispipeline){
            vector<char*> args;
            for (auto &t : tokens) args.push_back(const_cast<char*>(t.c_str()));
            args.push_back(nullptr);
            execvp(args[0], args.data());
            perror("execvp failed in pipeline");
            _exit(1);}
        else{
        if(foreback(tokens))return true;}

    }
    return false;
}