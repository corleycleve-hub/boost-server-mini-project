# boost-server-mini-project

## Features
- Coroutine-based async server
- Handles multiple clients concurrently
- Graceful shutdown with signals

## How to run
g++ -std=c++20 server.cpp -lboost_system -pthread
./a.out

## Test
telnet localhost 8080
