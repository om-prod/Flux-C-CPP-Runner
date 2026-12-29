# _FLUX_

This program is a shortcut to __Compile__ and __Run__ your C/C++ File. It also can receive arguments if your program needs it.

Flux for now is strictly LINUX only.
##
#### How to add as command to bash :
- create a folder to hold the compiled file on your $HOME (or anywhere you want)
  or compile the source code then -^
- drag the executable to the folder
- open terminal and add that folder to $PATH 
### Help Command :
```console
$ flux -h
usage:   flux [-flag/s] <c/c++ file> [arguments]
example: "flux tree.cpp 10" or "flux -s tictactoe.c"
flags:
    -H        prompts this message; is ignored if not called first.
              (usage: flux -h)
    -nh        don't add (./) to beginning of executable name to hide.
    -nd        don't automatically delete executable.
    -d <path>        redirect executable's location.
                     (warning: path is not checked. Be cautious. Will exit if mv command fails)
    -vs              prints the command stack.
    -as <number>     sets max argument printable to be what great number is given
                     (default max: 5)
```
### Code Flow:
```flow
flux add_two_num.cpp 10 20
           ↓
delete always: true
hidden always: true
file name (full):     add_two_num.cpp
file name (stripped): add_two_num
file extension:       cpp
arguments: 10, 20
           ↓
    (Compiler String)

g++ -o .add_two_num add_two_num.cpp && ./.add_two_num
           ↓
    (Add the arguments)

g++ -o .add_two_num add_two_num.cpp && ./.add_two_num 10 20
           ↓
    (Run using system())

system(Compiler String)
system(delete file)
```

### Credits to @Pabl95789 (Pabl0) on Roblox for the name suggestion
![pablo](https://i.imageupload.app/c98139842c288caf969f.png)