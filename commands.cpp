#include "commands.h"
#include <iostream>
#include <unistd.h>
#include <climits>

bool run_builtin(const std::vector<std::string>& args, bool& should_exit) {
    if (args.empty()) return true;
    const std::string& cmd = args[0];
    if (cmd == "exit") { should_exit = true; return true; }
    if (cmd == "pwd") {
        char buf[PATH_MAX];
        if (getcwd(buf, sizeof buf)) std::cout << buf << '\n';
        else perror("pwd");
        return true;
    }
    if (cmd == "cd") {
        const char* target = args.size() > 1 ? args[1].c_str() : getenv("HOME");
        if (!target || chdir(target) != 0) perror("cd");
        return true;
    }
    return false;
}
