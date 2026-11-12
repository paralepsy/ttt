# ttt

ttt is a tic-tac-toe engine. with it, you can play tic-tac-toe with any number of players, rows, columns, and consecutive marks needed to win that you wish. also it has horribly implemented gravity physics if you're into that.

## license
this project is licensed under the mit license. please follow it, i'm too poor to sue you.

## bugs
due to the nature of my spaghetti code, it's probable that you'll find a few bugs. in that case, please make a issue on the repo, or a pull request if you can fix it yourself. who am i kidding, this is a personal project, hands off!

## requirements
you'll need clang-format, since it's needed for the glued together build script to execute... for some reason. ttt also only supports posix/unix platforms, with no plans to support microslop windows.

## building
run this command in your shell to build ttt:
```sh
./build build
```
you can remove build artefacts using:
```sh
./build clean
```

## installation
you may need sudo permissions for the following commands.
run this command in your shell:
```sh
./build install
```
to create a symlink, useful for development where you need to build repeatedly:
```sh
./build install_link
```
you can uninstall using:
```sh
./build uninstall
```

## examples
here are some horrific - i mean terrific - things ttt can do:
```sh
# classic tic-tac-toe
ttt

# gomoku
ttt --rows 15 --cols 15 --win 5

# connect-four
ttt --rows 6 --cols 7 --win 4 --down-gravity

# longshot
ttt --rows 10 --cols 10 --win 7

# battle royale
ttt --rows 8 --cols 8 --win 4 --players 4

# five-way-frenzy
ttt --rows 12 --cols 12 --win 5 --players 5

# tiny arena
ttt --rows 5 --cols 5 --players 3 --win 3

# sideways stacker
ttt --rows 6 --cols 7 --win 4 --right-gravity

# the face of god
ttt --rows 9 --cols 9 --players 9 --win 9 --left-gravity --right-gravity --down-gravity --up-gravity
```
and this is just the beginning, you can get up to much more shenanigans with this thing. basically any mnk game can be played using this abomination. whoever gets doom running first gets a (hypothetical) pat on the back.
