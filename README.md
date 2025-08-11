# Mini-shell

## 📌 Overview
**Mini-shell** is a lightweight shell implemented in C for Linux environments that demonstrates core shell features: process creation, command parsing, piping, I/O redirection, and simple job control. It is intended as a systems-programming exercise to understand how UNIX shells work.

---

## 🎯 Motivation
Understanding shell internals is essential for systems programming and debugging. This mini-shell exposes how commands are tokenized, how processes are spawned, and how the kernel interfaces with user-level programs through system calls.

---

## ⚙️ Features
- Execute external commands (with arguments)
- Input/output redirection (`<`, `>`, `>>`)
- Simple piping between commands (`|`)
- Built-in commands: `cd`, `exit`, `help`
- Signal handling for `SIGINT` (Ctrl+C) and background job awareness
- Basic tokenization with quoted-argument support

---

## 🛠️ Technologies Used
- **Programming Language:** C
- **Platform:** Linux
- **Concepts & APIs:** `fork()`, `execvp()`, `waitpid()`, `pipe()`, `dup2()`, signal handlers, file descriptors, command parsing

---

## 📐 System Architecture
[ User Input ] --> [ Parser & Tokenizer ] --> [ Command Executor ]
| |
[ Built-in Command Handler ] [ Process Control ]
|
[ Pipes / Redirection ]

---

## 🚀 How It Works
1. **Read Loop:** Shell reads input line from `stdin`.  
2. **Tokenization:** Input is tokenized into commands and arguments, respecting quotes and escapes.  
3. **Dispatch:** If the command is built-in (`cd`, `exit`), handle internally; otherwise, set up pipes/redirection as needed.  
4. **Execution:** `fork()` a child process and call `execvp()` to run the external command; parent waits for completion or continues for background jobs.  
5. **Signal Handling:** Shell handles `SIGINT` to avoid terminating itself and forwards signals to foreground jobs.

---

## 📊 Example Session
$ ./mini-shell
mini-shell> ls -l | grep ".c" > c_files.txt
mini-shell> cat c_files.txt
-rw-r--r-- 1 user user 1024 Aug 10 12:01 main.c
mini-shell> cd projects
mini-shell> pwd
/home/user/projects
mini-shell> exit

---

## 🔑 Future Enhancements
- Support for background jobs (`&`) and job control (`fg`, `bg`, `jobs`)
- History feature with arrow-key navigation
- Tab-completion for filenames and commands
- Better quoting and environment variable expansion

---
