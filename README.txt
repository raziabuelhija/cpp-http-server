# C++ HTTP Server (Thread Pool + Router)

A lightweight HTTP/1.1 server written in modern C++ (C++20).  
This project demonstrates low-level networking on Windows (WinSock), HTTP request parsing (including body via Content-Length), a simple router, and concurrency using a fixed-size thread pool.

---

## Features

- **HTTP/1.1 request parsing**
  - Parses request line: `METHOD target HTTP/version`
  - Parses headers into a map (stored as lowercase keys)
  - Supports body reading using **Content-Length**
  - Rejects oversized headers/bodies (basic safety)
- **Routing**
  - `GET /health`
  - `GET /`
  - `POST /echo` (echoes request body)
  - `GET /users/:id` (basic path pattern example)
- **Concurrency**
  - Fixed-size **Thread Pool**
  - Main thread accepts connections, worker threads handle clients
- **Windows networking**
  - Uses **WinSock2**
  - Links against `ws2_32`

---

## Tech Stack

- C++20
- CMake
- Ninja
- MSYS2 (UCRT64) GCC toolchain
- WinSock2 (Windows)

---


---

## Build & Run (Windows 11 + MSYS2 UCRT64)

### Prerequisites

Install MSYS2 and open the **MSYS2 UCRT64** terminal.

Install toolchain + CMake + Ninja:

```bash
pacman -S --needed \
  mingw-w64-ucrt-x86_64-toolchain \
  mingw-w64-ucrt-x86_64-cmake \
  mingw-w64-ucrt-x86_64-ninja

Build

From the project root:

cmake -S . -B build -G Ninja
cmake --build build
Run

Recommended: run from MSYS2 UCRT64 terminal:

./build/cpp_http_server.exe

If you run from PowerShell / VS Code, you may need MSYS2 runtime DLLs in PATH for that terminal session:

$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
.\build\cpp_http_server.exe

The server listens on:
http://localhost:8080

API Endpoints

GET /health
curl http://localhost:8080/health

Expected output:
OK

GET /
curl http://localhost:8080/

Expected output (example):

Welcome! Try /health or POST /echo

POST /echo
Echoes the request body back.
curl -X POST http://localhost:8080/echo -d "hello"

Expected output:

hello

GET /users/:id
Example path-pattern route.
curl http://localhost:8080/users/42

Expected output (example):

User endpoint (coming soon)