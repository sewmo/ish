# ish

A minimal Linux shell in C.

**Created:** April 2026 or earlier  
**Last changed:** 21 June 2026

> **Status:** Unfinished. It can run commands, but see Known bugs first.

## About

Reads a line, splits it into arguments, and runs the command with `fork` and `execvp`. The name stands for i(on)sh(ell).

## Tools and libraries

- GCC and GNU Make
- C standard library and POSIX process functions (`fork`, `execvp`, `waitpid`)

## Building

```
mkdir -p build
make
```

## Usage

```
$ ./ish
pwd
/home/user
```

There is no prompt. Press Ctrl+C to quit.

## To do

- Piping with `|` and redirection with `>`. The help text already mentions both.
- Built-in commands such as `cd` and `exit`.
- A prompt.

## Known bugs

- **Don't press Ctrl+D.** At end of input, the shell keeps creating processes until it hits the system limit.
- Arguments must be separated by tabs, because the space character is missing from the delimiter list. `ls -l` fails.
- `ish_launch` uses `status` before giving it a value, so it may not wait for the command.

## Credits

The structure follows Stephen Brennan's tutorial [Write a Shell in C](https://brennan.io/2015/01/16/write-a-shell-in-c/), including the read, parse and launch functions.

## License

MIT, see [LICENSE](LICENSE).
