#include "prompt.h"
#include <unistd.h>
#include <pwd.h>
#include <sys/types.h>
#include <string>
#include<bits/stdc++.h>
using namespace std;

string shellHome;

void initShellHome() {
    char cwd[PATH_MAX];
    getcwd(cwd, sizeof(cwd));
    shellHome = string(cwd);   // save starting directory as shellhome
}

string getPrompt() {
    // Username
    struct passwd *pw = getpwuid(getuid());
    string username = (pw ? pw->pw_name : "user");

    // Hostname
    char hostname[PATH_MAX];
    gethostname(hostname, sizeof(hostname));

    // Current working directory
    char cwd[PATH_MAX];
    getcwd(cwd, sizeof(cwd));
    string directory = cwd;
    //Replace shellHome with ~ properly
   if (directory.rfind(shellHome, 0) == 0) {  // rfind(..., 0) means "starts with"
        if (directory == shellHome) {
            directory = "~";  // exactly at home
        } else {
            directory.replace(0, shellHome.length(), "~");
        }
    }

    return username + "@" + hostname + ":" + directory +"> ";
}