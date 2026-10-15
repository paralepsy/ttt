# ttt

ttt is a tic-tac-toe engine. with it, you can play tic-tac-toe with any number of players, rows, columns, and consecutive marks needed to win that you wish.

## bugs
due to the nature of my spaghetti code, it's probable that you'll find a few bugs. in that case, please make a issue on the repo, or a pull request if you can fix it yourself.

## requirements
you'll need clang-format, since it's needed for the makefile to execute. for some reason. ttt also only supports posix/unix platforms, with no plans to support microslop windows.

## building
run this command in your shell to build ttt:
```sh
make
```
you can remove the build directory using:
```sh
make clean
```

## installation
run this command in your shell:
```sh
make install
```
you can uninstall using:
```sh
make uninstall
```

## examples
here are some horrific - i mean terrific - things ttt can do:
```sh
# classic tic-tac-toe
ttt

# gomoku
ttt --rows 15 --cols 15 --win 5

# connect-four-ish
ttt --rows 6 --cols 7 --win 4

# longshot
ttt --rows 10 --cols 10 --win 7

# battle royale
ttt --rows 8 --cols 8 --win 4 --players 4

# five-way-frenzy
ttt --rows 12 --cols 12 --win 5 --players 5

# tiny arena
ttt --rows 5 --cols 5 --players 3 --win 3
```
and this is just the beginning, you can get up to much more shenanigans with this thing. whoever gets doom running first gets a (hypothetical) pat on the back.
