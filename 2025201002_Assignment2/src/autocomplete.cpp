#include <readline/readline.h>
#include <readline/history.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <signal.h>
#include <sys/wait.h>
using namespace std;
static vector<string> builtins = {
    "cd", "pwd", "echo", "ls", "pinfo", "search", "history"
};

vector<string> get_path_executables() {
    static vector<string> cached;
    static bool done = false;
    if (done) return cached;

    const char* path_env = getenv("PATH");
    if (!path_env) return cached;

    string path(path_env);
    istringstream iss(path);
    string dir;
    while (getline(iss, dir, ':')) {
        DIR* dp = opendir(dir.c_str());
        if (!dp) continue;
        struct dirent* entry;
        while ((entry = readdir(dp)) != nullptr) {
            string name = entry->d_name;
            string full = dir + "/" + name;
            struct stat st;
            if (stat(full.c_str(), &st) == 0 && (st.st_mode & S_IXUSR)) {
                cached.push_back(name);
            }
        }
        closedir(dp);
    }
    done = true;
    return cached;
}

char* builtin_generator(const char* text, int state) {
    static size_t index;
    static vector<string> candidates;

    if (state == 0) {
        index = 0;
        candidates.clear();

        string buffer(rl_line_buffer);
        size_t pos = buffer.find_last_of(";|");
        string current = (pos == string::npos) ? buffer : buffer.substr(pos+1);

        current.erase(0, current.find_first_not_of(" \t"));
        istringstream iss(current);
        vector<string> toks;
        string t;
        while (iss >> t) toks.push_back(t);

        bool completing_first_word = toks.empty() || (toks.size() == 1 && toks[0] == text);

       
        if (!toks.empty()) {
            string prev = toks.back();
            if (prev == "<" || prev == ">" || prev == ">>") {
                return nullptr; 
            }
        }

        if (completing_first_word) {
            // Builtins
            for (auto& b : builtins) {
                if (b.rfind(text, 0) == 0) {
                    candidates.push_back(b);
                }
            }
            // PATH executables
            auto execs = get_path_executables();
            for (auto& e : execs) {
                if (e.rfind(text, 0) == 0) {
                    candidates.push_back(e);
                }
            }
        }
    }

    if (index < candidates.size()) {
        return strdup(candidates[index++].c_str());
    }
    return nullptr;
}

char** my_completion(const char* text, int start, int end) {
    return rl_completion_matches(text, builtin_generator);
}


void init_autocomplete() {
    rl_attempted_completion_function = my_completion;
}
