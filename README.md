# ARES Monitor / APOSI Specification
A basic Monitor for Linux/macOS with VERY specific Types.

## What's APOSI?
"APOSI" (Anti POSIX System Interface) is a System model that goes against EVERYTHING POSIX offers.

Made for the funs and giggles to cause YOU headaches and constant 'No Command Specified.' errors.

____
___
## How to build?

### Before Building

* *This project requires either macOS' version of clang++ (LLVM) and CMAKE (Both come from Xcode(CLANG) and MacPorts(CMAKE) )*
> Requirements:General
>>  cmake, zsh, clang(Apple Clang), cstdio(comes with CLang), openssl(OpenSSL from `ports` or `homebrew`/`brew`), OpenSSL(If Building with NetUtils)
___
___
## Installing Dependencies(port/MacPorts)

### One Shot All
```zsh
lilly@Lillys-iMac-Pro ares % sudo port install cmake openssl
```
> You can also install `cmake` independently if you do not wish to use OpenSSL's library(`NETUTILS`) when building ARES's Shell target.

## Configuring
simply run
```bash
$ cmake -S . -B build
```
> defaults to making the default target without any other modules other than `CORE`.

```bash
$ cmake -S . -B build -DOPENSSL_ROOT_DIR=/opt/local -DARES_ALL_MODULES=ON
```
> Compile with all ARES Modules(ASC, NUTILS and AEX)

Or Specify your desired modules with:
```bash
$ cmake -S . -B build -DOPENSSL_ROOT_DIR=/opt/local -D<ModuleName>
```
> Current modules by LDST are:
> - __MODULE_ASC
> - __MODULE_NETUTILS
> - __MODULE_AEX

>> Note: If you have built your own module, please keep in mind how you define it, and enable it on CMAKE Configs.

## Building

```bash
$ cmake --build build -j$(nproc) # Though more cores won't change much because ARES is a single binary.
```

## To clean all binaries

Just run:
```bash
$ rm ./bin/*
```

___
___
## How to use:
ARES Expects either:
```
@[CMD]
\@[BUILTIN]
[varname] [value]
```

so using `ls .` will NOT work, and will just set a variable :v

[Usage Documentation](https://softworks.aizawallc.org/APOSI) @ LDS Softworks LLC's WebSite


## Making ARES your default shell
First of all, we DO NOT recommend doing this. as ARES' Environment will break mostly ALL software running on top of it.

Before doing this, you have to install ARES(either through your package manager(APT And PACMAN are supported on LYNX), or through the helper scripts provided)

Example on OSX Through macinstall.sh(within ARES):
```ares
ARES &> @sudo ./Helpers/macinstall.sh
```
Example on Lynx Through install.sh(within ARES):
```ares
ARES &> @sudo ./Helpers/install.sh --privileged
```
After Installing you can set it as your shell with `chsh`(Example for macOS within ARES):
```
ARES &> @chsh -s %HOME/.local/bin/ares-mon %USER
Changing shell for lilly.
Password for lilly: 
chsh: /Users/lilly/.local/bin/ares-mon: non-standard shell
```
> Note: Doing this, will setup your preferred login shell to ARES, these changes require you to log out and log back on for it to be applied.
>
> As well, these changes can break OS Assumptions of UNIX-Like Flags such as `-c|-p|-x` and others such as Script Shebangs.
>
> Please keep this in mind, and ensure that you KNOW what you're doing before changing your shell to ARES.

___
___
# Changeslog

## 0.0.13-Alpha Additions:
- [`\@APPEND`](src/include/write.cpp#L102-161) : Append stuff to a file, either using variables or plaintext content.
- [`\@AEX` ](src/include/modules/AEX/ares.cpp) Additions : [IF-ELSE-ELIF](src/include/modules/AEX/ares.cpp#L206-247) blocks, [`\#BLOCK` & `\#BLOCKEND`](src/include/modules/AEX/ares.cpp#L288-352) for LongForm File Additions(using APPEND or WRITE.), New AEX Version (you might wanna update your scripts :3)
___
___
## 0.0.14-Alpha Additions:
- [`\C`](src/shell.cpp#L27-43) : Run OneShot Commands/Scripts without running on a interactive loop. *NEW
- [`\QUIET`](src/shell.cpp#L44-51) : Silences the BTHM(Boot Time Help Message) header on Interactive Mode. *NEW
- `%var` autocompletion (In-Dev) : ARES now autocompletes `%env` with a value from the environment variables. (Could be risky, added for EOU(Ease Of Use) reasons, and to avoid repetitive tasks). *REIMPLEMENTATION
> It is recommended that this is used carefully, as ENV does not have guardrails on sensitive data.


- [ARES::BOOTTIME::`%SHELL`](src/include/get_self_path.cpp#L16-25) : Now, ARES can find where this is installed by using `/proc/self/exe` on Linux (Linux Specific, needs tidying for macOS) before setting the [`SHELL`](src/include/core_sys.cpp#L27-28) environment variable
- [ARES::ENV::`%ARES_VERSION`](src/include/core_sys.cpp#L25-26) : ARES_VERSION now holds a more detailed ARES version string (Default ARES Version + BRANCH). *TWEAK
- [ARES::ENV::`%ARES_RELEASE`](src/include/core_sys.cpp#L26-27) : ARES_RELEASE Environment holds a string for Release No and Release Date. *NEW
#### 0.0.14-alpha (Patch 1 - 2026-05-17 6:00 AM [PDT] ) changes:
Added [`\@CEL`](src/include/getErrors.cpp#L21-32) command for clearing error logs.

Added more "Quick Start" commands on ["Start Message"](src/include/std_glbl.hpp#L127-142)

Minor patch on [get_self_path()](src/include/get_self_path.cpp#L16-61) method to ensure safe fallbacks on other platforms.
#### 0.0.14-Alpha (Patch 2 - 2026-06-9 6:16 PM [PDT]) changes:

- Added required command [`\@DCD`](src/include/fs_ops.cpp#L16-20) including a new global state set on Init (Initializes the "current dir" on start, to avoid empty returns.)

- Fixed a small edge case when trying to remove directories/files with "RECURSIVE", now it simply logs the error instead of crashing the whole shell.

- Fixed small edge-case on symlinks crashing ARES' command `\@LDC` and making so only a few files were listed.

- Finally added the "WITHEXT" functionality on `\@DELETE FILE ...`, as this was not finished on last patch.

- Added a few logging messages for when running certain commands (forgot exactly where, has been a long week.)

- New Network Requests Commands (`\@REQUEST`, `\@FETCH` and `\@REACH`).
___

### 0.0.14-Alpha Release 2 2026-09-04 6:00 AM [PDT] Changes:

- Fixed Small bug with `\@WRITE` : Writing FROM file and `%ENV` would cause `%THING/file` to be interpreted as a single string.
    Now this is fixed(doing fuckery math.)
> No, i do not know what caused that bug.

- Added: `%HOME/.QUIET` HEADER Silencing, now if the file exists, this will remove the need to specify `\QUIET`.

- Added: `%HOME/System/Programs/ARES/preinit.ares` Profile File. Dependant on user, can be used to print or do anything that AEX allows you to.

- AEX Parser Version changed, please update your scripts (Updated for Parity reasons.)

- Small commenting in codebase.
___

### 0.0.15-Alpha Release 1 2026-12-01 10:20PM [PDT] Changes:
- Added Registering of Compile Time Modules into a RTE Subscriber(Per-APOSI-1.1;RTE.v.RTL)
- Modified [net.cpp](src/include/net.cpp), [ares.cpp](src/include/modules/AEX/ares.cpp) and [core_sys.cpp](src/include/core_sys.cpp) to accomodate the new subscribing system.
- Commented out hardcoded HELP messages(in favor for RTE Help Messasges.)
- Bumped version, as mayor System changes were made, AEX Version remains the same, only Shell Base version was changed.
- Added support for `prompt` customization via `%HOME/System/Programs/ARES/prompt`(*Plaintext* )
#### 0.0.15-Alpha Release 1 - Patch 1:

Small string concatenation issue with previously made accomodations, C++ compileer assumptions clashing with code LDST Softworks readability.

___
# Untagged:
- Fixed Make Flags for Modules (Now AEX Module requires a Compiler Definition to be included.)
- Fixed flags for `ALLWMOD` target in [Makefile](https://github.com/LDS-Softworks/ARES.MONITOR/blob/main/Makefile) (main/Does not affect darwin/OSX tag.)
- Copyright Line Update(Against old name `LDS LLC` to new `LDST Softworks`.)
- Added small changes to Build System
> Now CMake on Darwin/OSX Workloads. Because fuck you, that's why.

**And so much more!**
___
___