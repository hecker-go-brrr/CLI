#pragma once
#include <string>
#include <vector>

// Returns true if `args[0]` was a builtin and it was handled in-process.
bool run_builtin(const std::vector<std::string>& args, bool& should_exit);
