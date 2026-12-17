# _FLUX_

This program is a shortcut to __Compile__ and __Run__ your C/C++ File. It also can receive compiler flags or options for the compiler (gcc/g++).

Flux for now is strictly LINUX only.
##
#### How to add as command to bash :
- create a folder to hold the compiled file on your $HOME (or anywhere you want)
- drag the executable to the folder
- open terminal and add that folder to $PATH 
### Help Command :
```console
$ flux -h
usage: flux [-flags] <c/c++ file>
flags: \n
    -h               prompts help; will ignore preceding flags; will be ignored if used in a flux command.
                     (usage: flux -h)
    -s               don't automatically delete executable.\n"
    -gc={-options;}  set flags for C compiler (gcc), separated with a semicolon.
    -gp={-options;}  set flags for C++ compiler (g++), separated with a semicolon

```

### Credits to @Pabl95789 (Pabl0) on Roblox for the name suggestion
![pablo](https://i.imageupload.app/c98139842c288caf969f.png)