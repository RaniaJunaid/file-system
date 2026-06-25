# OmniFS — Custom File System with HTTP Server

A custom file system implementation built in C++ with a Node.js/Express HTTP server and a browser-based UI for interacting with the file system over the network.

## Overview

OmniFS is a low-level file system built from scratch that supports user management, file and directory operations, Unix-style permissions, and session handling — all exposed via a REST API and accessible through a web interface.

## Features

- **File System Core (C++)** — format, initialize, read, and write to a custom `.omni` disk image
- **File & Directory Operations** — create, delete, read, write, list directories
- **User Management** — multiple users with role-based access (Normal / Admin)
- **Unix-style Permissions** — owner/group/others read, write, execute flags
- **Session Management** — login/logout with session validation
- **HTTP REST API** — Express.js proxy server bridges the browser UI to the C++ backend
- **Browser UI** — HTML/CSS/JS interface for interacting with the file system
- **FIFO Queue & Worker Threads** — concurrent request handling

## Project Structure

```
file system/
├── source/
│   ├── core/           # C++ file system core
│   │   ├── config.cpp/h        # Configuration handling
│   │   ├── dir_ops.cpp/h       # Directory operations
│   │   ├── file_ops.cpp/h      # File operations
│   │   ├── fs_format.cpp/h     # Disk formatting
│   │   ├── fs_init.cpp/h       # File system initialization
│   │   ├── fs_io.cpp/h         # Raw I/O operations
│   │   ├── fs_load.cpp/h       # Loading the file system
│   │   ├── user_ops.cpp/h      # User management
│   │   ├── worker.cpp/h        # Worker thread
│   │   └── fifo_queue.cpp/h    # FIFO request queue
│   ├── server/         # C++ server layer
│   │   ├── server.cpp/h        # TCP server
│   │   ├── request_handler.cpp # Request routing
│   │   ├── json_parser.cpp     # JSON parsing
│   │   └── session_utils.cpp   # Session management
│   ├── include/
│   │   ├── ofs_types.h         # Core enums & structs
│   │   └── config_struct.h     # Config structure
│   ├── ui/             # Web interface
│   │   ├── index.html
│   │   ├── script.js
│   │   ├── style.css
│   │   └── proxy-server.js     # Node.js/Express proxy
│   └── tests/          # Unit tests per module
├── bin/                # Compiled test binaries
├── build/              # Object files
├── configs/            # Configuration files
├── omni_files/         # File system disk image (.omni)
└── Makefile
```

## Tech Stack

- **C++** — File system core, TCP server, request handling
- **Node.js / Express** — Proxy server bridging browser to C++ backend
- **HTML/CSS/JS** — Browser-based UI

## Build & Run

**Build the project:**
```bash
make
```

**Run the C++ server:**
```bash
./bin/server_main
```

**Start the Node.js proxy server:**
```bash
node source/ui/proxy-server.js
```

Then open `source/ui/index.html` in your browser.

**Run tests:**
```bash
./bin/fs_format_test
./bin/fs_init_test
./bin/file_ops_test
./bin/dir_ops_test
./bin/user_ops_test
./bin/server_init_test
```

## Error Codes

| Code | Meaning |
|------|---------|
| 0 | Success |
| -1 | Not found |
| -2 | Permission denied |
| -3 | I/O error |
| -4 | Invalid path |
| -5 | Already exists |
| -6 | No space |
| -9 | Invalid session |
| -10 | Directory not empty |
