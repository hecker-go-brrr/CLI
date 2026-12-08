<div align="center">

<img src="https://capsule-render.vercel.app/api?type=rect&height=110&color=0:010208,60:071436,100:3b0764&text=%E2%9D%AF_%20CLI&fontColor=dbeafe&fontSize=46&desc=a%20Unix-style%20shell%20from%20scratch%20in%20C%2B%2B&descAlignY=78&descSize=15" width="100%"/>

<img src="https://img.shields.io/badge/C%2B%2B-17-a78bfa?style=for-the-badge&logo=cplusplus&logoColor=white&labelColor=02050f"/>
<img src="https://img.shields.io/badge/POSIX-fork%20%7C%20exec%20%7C%20pipe-3b82f6?style=for-the-badge&labelColor=02050f"/>
<img src="https://img.shields.io/badge/status-WIP-7c3aed?style=for-the-badge&labelColor=02050f"/>

</div>

A shell built from the ground up to learn what really happens between pressing <kbd>Enter</kbd> and a process running: tokenizing, parsing, `fork()`, `execvp()`, file descriptors, pipes and signals.

## Roadmap

- [x] REPL loop and whitespace tokenizer
- [x] Builtins: `cd`, `exit`, `pwd`
- [ ] More builtins: `export`, `history`
- [ ] Run external programs with `fork()` + `execvp()` + `waitpid()`
- [ ] Quoting and escapes (`"..."`, `'...'`, `\`)
- [ ] I/O redirection: `>`, `>>`, `<`, `2>`
- [ ] Pipelines: `a | b | c` using `pipe()` and `dup2()`
- [ ] Signals: Ctrl-C kills the child process, not the shell
- [ ] Job control: `&`, `jobs`, `fg`, `bg`
- [ ] Line editing with raw terminal mode (`termios`)

## Build

```bash
g++ -std=c++17 -O2 -Wall -Wextra -o brsh main.cpp commands.cpp
./brsh
```

## Architecture (planned)

```text
read line ─► lexer (tokens) ─► parser (AST: pipeline → commands → redirs)
                                         │
                            builtin? ──yes──► run in-process
                                         │no
                         fork() ─► child: dup2() redirs/pipes ─► execvp()
                            └────► parent: waitpid() / job table
```
