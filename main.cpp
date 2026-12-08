#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "commands.h"

int main() {
    std::string line;
    bool should_exit = false;
    while (!should_exit) {
        std::cout << "brsh ❯ " << std::flush;           // prompt *before* reading
        if (!std::getline(std::cin, line)) break;       // Ctrl-D exits

        std::vector<std::string> tokens;
        std::istringstream ss(line);
        for (std::string tok; ss >> tok;) tokens.push_back(tok);

        if (run_builtin(tokens, should_exit)) continue;
        std::cerr << "brsh: " << tokens[0] << ": external commands not implemented yet\n";
    }
    std::cout << '\n';
    return 0;
}
