```text
┌────────────────────────────────────────────┐
│ λ By: Oussama_ES-SλIDY - LambdaTeam710     │
│ self-taught C / systems engineer           │
└────────────────────────────────────────────┘
```

> This is my personal completed project. Please do not copy it for evaluation.

---

## What is Pipex?

Pipex is a project that aims to reimplement a Unix pipeline in C. 

Specifically, it is a program that executes two commands connected by a pipe, reads from a source file, and outputs the result to a destination file.

It mimics the exact behavior of this shell command:

```bash
< infile cmd1 | cmd2 > outfile
```

This project covers:

```text
process creation and management (fork, execve, waitpid)
inter-process communication (pipe)
file descriptor manipulation (dup2, open, close)
environment variable parsing (PATH resolution)
```

For me, this was the project where Unix system calls finally became concrete. It bridged the gap between abstract concepts like "processes" and the actual mechanics of how data flows through the kernel.

---

## Background

I am self-taught and a 1337 (42 Morocco) piscine survivor for the 2025/2026 pool.

After the 2026 pool did not go my way, I did not stop. I kept learning alone, reading man pages, testing, failing, and rebuilding until things started to make sense.

Pipex is my first major systems programming project built entirely by myself after the pool. 

It was difficult, but it taught me how to manage system resources properly.

---

## Project Constraints

This project was built with strict constraints:

- Written in C
- Mandatory part only (no multiple pipes, no `here_doc`, no shell quote parsing)
- No external libraries (uses my own custom Libft)
- Compiled with strict flags:

```bash
cc -Wall -Wextra -Werror
```

- Must handle errors cleanly without leaking memory
- Must close all file descriptors properly to prevent fd leaks

---

## Architecture & Flow

Under the hood, the program follows this execution flow:

```text
      [infile]
         │
         ▼
    ┌─────────┐      ┌───────┐      ┌─────────┐        ┌──────────┐
    │ Child 1 │ ───▶ │ Pipe  │ ───▶ │ Child 2 │ ───▶ │ [outfile] │
    │  (cmd1) │      └───────┘      │  (cmd2) │        └──────────┘
    └─────────┘                     └─────────┘
```

1. The parent process opens `infile` and `outfile`.
2. The parent creates a `pipe`.
3. The parent `forks` the first child.
   - Child 1 redirects `stdin` to `infile` and `stdout` to the pipe's write end.
   - Child 1 executes `cmd1`.
4. The parent `forks` the second child.
   - Child 2 redirects `stdin` to the pipe's read end and `stdout` to `outfile`.
   - Child 2 executes `cmd2`.
5. The parent closes its copies of the file descriptors and uses `waitpid` to collect the exit status of both children.

---

## Syscalls & Tools Used

### System Calls

| Syscall | Purpose |
|---|---|
| `open` / `close` | Opening and closing files and pipe ends |
| `read` / `write` | Low-level I/O operations |
| `pipe` | Creating the inter-process communication channel |
| `fork` | Spawning child processes |
| `dup2` | Redirecting standard input and output |
| `execve` | Replacing the child process image with the target command |
| `waitpid` | Waiting for children to finish and collecting exit codes |
| `access` | Checking if a resolved path exists and is executable |
| `exit` | Terminating processes with specific status codes |

### Libft Functions Used

This project relies on my own custom **Libft** (available on my GitHub : [libft](https://github.com/LambdaTeam710/libft)). 

Key functions used in Pipex:

```text
ft_split        (parsing commands and PATH directories)
ft_strjoin      (building absolute paths)
ft_strdup       (duplicating path strings)
ft_strncmp      (finding the PATH variable in envp)
ft_putstr_fd    (printing error messages to stderr)
ft_putendl_fd   (printing formatted output to stderr)
```

---

## Exit Codes & Error Handling

Pipex maps kernel errors and process states to standard shell-like exit codes:

| Code | Meaning |
|---|---|
| `0` | Success |
| `1` | General Pipex error (e.g., file open failure, pipe failure) |
| `127` | Command not found / Permission Denied (Temporary) |
| `128+n` | Child killed by signal `n` |

*Note: Just like a real shell pipeline, the final exit code of the program is determined by the exit status of the second command.*

---

## Hardest Parts

The hardest part for me was **PATH resolution**.

It required careful handling of:

```text
extracting the PATH variable from envp
splitting the path string by ':'
joining each directory with the command name
checking file existence and executability using access()
managing memory allocations and avoiding leaks on failure paths
```

It forced me to deeply understand how the shell actually finds executables when you type a simple command like `ls`, and how to safely construct and free strings at every step of the search.

---

## How to Build

Clone the repository:

```bash
git clone https://github.com/lambdateam710/pipex.git
cd pipex
```

Compile the project:

```bash
make
```

This creates the `pipex` executable.

---

## How to Use It

Basic usage:

```bash
./pipex infile cmd1 cmd2 outfile
```

**Important Warning:** 
If your commands contain arguments with spaces, you must quote them in your shell, exactly as you would in a normal terminal.

Example:

```bash
./pipex infile "grep pipex" "wc -l" outfile
```

Equivalent shell behavior:

```bash
< infile grep pipex | wc -l > outfile
```

---

## Testing

All functionality was tested against equivalent shell pipelines to ensure byte-for-byte output matching.

Memory and file descriptor hygiene were validated using `Valgrind`:

```bash
valgrind --leak-check=full --track-fds=yes ./pipex infile "cmd1" "cmd2" outfile
```

The testing flow verified:

```text
zero definitely lost bytes
only standard file descriptors open at exit
correct exit codes for missing files
correct exit codes for missing commands or Denied Permissions (127) (temporary)
correct handling of signaled processes (128 + n)
```

---

## AI Usage

I used AI during this project, but not as a copy-paste tool.

I read the man pages and the subject first, then used AI as a learning assistant.

Specifically:

- **Qwen**  
  Used for deep explanations, understanding process states, return types, memory ownership, and organizing my implementation plan.

- **Gemini**  
  Used for quick testing ideas, sanity checks, and minimal code verification.

AI helped me understand faster and debug more consciously.

It did not replace:

```text
reading documentation
writing code
debugging
testing
understanding memory and file descriptors
```

I used AI as a tool, not as a shortcut around learning.

---

## What This Project Taught Me

Pipex taught me how to think in terms of processes and resources.

Before this project, concepts like `fork`, `pipe`, and `dup2` were mostly abstract theory.

After this project, I understand much better:

```text
process memory isolation
file descriptor inheritance
the exact mechanics of execve
zombie process prevention
exit code propagation
```

Most importantly, it taught me how to track the lifecycle of every single file descriptor and allocated byte from creation to cleanup.

---

## Future Work

This project is a stepping stone in my self-directed systems engineering roadmap. 

Next, I plan to tackle:

```text
Minishell (building a full shell)
Webserv (building an HTTP server from scratch)
```

My goal is to build a strong foundation for a career in Systems Engineering, Backend Engineering, and Infrastructure.

---

## Final Note

This project was built with effort, frustration, debugging, and persistence. 

It is an independent educational project and is not an official 42 submission.

If this repository helps someone understand Unix pipelines, process management, or file descriptors, I am happy to share it. 

Feel free to read it, learn from it, and use it as a reference for your own future projects.

Just do not submit it as your own evaluation work.

---

Made With ❤️ By `LambdaTeam710`
