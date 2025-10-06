# DT (Dumb Terminal)

A dumb POSIX PTY (pseudo-terminal) terminal implementation in C. 

## Overview

DT is a basic terminal program that creates a pseudo-terminal pair and spawns a shell process. It currently provides a minimal CLI interface, with the goal of evolving into a full-featured GUI terminal emulator.

## Features

- **PTY Creation**: Uses `openpty()` to create master/slave pseudo-terminal pairs
- **Shell Spawning**: Forks a child process and executes a shell (default: `/bin/zsh`)
- **I/O Multiplexing**: Implements `select()` for handling bidirectional communication between stdin/stdout and the PTY master
- **POSIX Compliant**: Written in standard C with strict compiler flags

## Current Implementation

The program operates as follows:

1. Creates a pseudo-terminal pair using `openpty()`
2. Forks a child process
   - **Child**: Attaches to the PTY slave using `login_tty()` and executes the shell
   - **Parent**: Monitors both stdin and the PTY master for I/O events
3. Uses `select()` to multiplex I/O between:
   - User input (stdin) → PTY master → shell
   - Shell output → PTY master → stdout

## Building

```bash
./compile.sh main.c
```

This compiles with strict ANSI C compliance and warning flags:
- `-ansi -pedantic -Wall -Wextra -Werror=pedantic`

## Running

```bash
./dt.out
```

The program will display the master/slave file descriptors and PTY device name, then provide an interactive shell session.

## Known Limitations / TODOs

- **No SIGCHLD handling**: Application doesn't terminate correctly when the child shell exits (see main.c:51)
- **No terminal capabilities**: Missing termios configuration for proper terminal behavior
- **CLI only**: Currently terminal I/O is directly to stdin/stdout

## Roadmap to GUI

The end goal is to create a GUI-based PTY terminal emulator. Future enhancements will include:

1. **Signal Handling**: Proper SIGCHLD handling for clean termination
2. **Terminal State Management**: Implement proper termios configuration
3. **GUI Framework Integration**: Replace stdin/stdout I/O with GUI rendering
4. **Terminal Emulation**: VT100/xterm escape sequence parsing
5. **Multiple Sessions**: Support for tabs/windows with multiple PTY instances
6. **Configuration**: User preferences for fonts, colors, keybindings

## Technical Details

- **PTY Devices**: Uses Unix98 PTYs via `openpty()` from `<pty.h>`
- **Process Model**: Fork/exec pattern with parent as terminal frontend
- **I/O Model**: Non-blocking I/O multiplexing via `select()`
- **Shell**: Configurable shell command (currently hardcoded to `/bin/zsh`)

## Dependencies

- POSIX-compliant system (Linux, BSD, macOS)
- C compiler (gcc recommended)
- System libraries: `util` (for `openpty()`, `login_tty()`)

## Acknowledgments

This project references and draws inspiration from the codebases of existing terminal emulators:

- **[st (simple terminal)](https://st.suckless.org/)** - A simple terminal implementation from suckless.org
- **[kitty](https://sw.kovidgoyal.net/kitty/)** - A fast, feature-rich, GPU-based terminal emulator

These projects serve as valuable references for terminal emulation techniques, PTY handling, and GUI integration patterns.

## Author

Burhanuddin Mogul
