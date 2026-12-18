# Implementation

`main.cpp` is the complete C++ program. It is one file with three classes:

| Class | Role |
|---|---|
| `Transaction` | Node of an account's transaction history list |
| `Account` | Node of the main accounts list; holds `transHead` for its own transaction list |
| `Bank` | Holds `head` of the main list and runs every menu operation |

## Build and run

```bash
g++ -std=c++11 -o bank main.cpp
```

```bash
./bank
```

On Windows: `g++ -std=c++11 -o bank.exe main.cpp`, then run `bank.exe`. It also builds in Code::Blocks, Dev-C++ or Visual Studio as a console project.
