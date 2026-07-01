# Braindamn

Braindamn is an esolang compatible with Brainfuck (**BEHOLD, A NEW ESOLANG!**).

## Compile

Make sure a C++11-compatible compiler is installed.  
To compile, run:  
- GCC: `g++ -std=c++11 -o braindamn main.cpp`  
- Clang: `clang++ -std=c++11 -o braindamn main.cpp`  
- MSVC: `cl /std:c++11 /Febraindamn.exe main.cpp`  

## Run

Execute the program in the same directory as the executable. Replace <filename> with the name of your Braindamn script.  
To run:
- Windows: `\braindamn.exe <filename>`  
- Linux and macOS: `chmod +x braindamn` `./braindamn <filename>`

## Syntax

| Symbol | Function |
| :---- | ----: |
| `+` | Increment | 
| `-` | Decrement |
| `*` | Multiply |
| `/` | Divide |
| `%` | Remainder (Modulo) |
| `=` | Assign (Set) |
| `~` | Bitwise |
| `.` | Output |
| `,` | Input |
| `:` | Output number |
| `;` | Input number |
| `>` | Move to right |
| `<` | Move to left |

- L: The value of the left cell.
- S: The value of the current cell.
- R: The value of the right cell.
- p: The address of the current cell.

L, S, and R may be chained. Currently, only calculation operators and `=` are supported.
Example `+L`: Adds the value of the left cell to the current cell.

## License

This project is licensed under the Mozilla Public License 2.0. See [here](LICENSE) for details.
