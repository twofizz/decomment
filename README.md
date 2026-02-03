# Decomment
A simple single-pass goto-based state machine implemented in C. Removes inline and multiline C-style comments. O(1) memory footprint; processes input as a raw stream from stdin to stdout.

Inspired by [Legitimate Uses For goto](https://icarus.cs.weber.edu/~dab/cs1410/textbook/3.Control/goto.html) and [Apple XNU kernel decomment utility](https://github.com/apple-oss-distributions/xnu/blob/main/SETUP/decomment/decomment.c). 

This version improves upon Apple's implementation by correctly handling string literals and backslash line continuations, edge cases that cause Apple's utility to corrupt source code. 

### Edge Cases Handled
This implementation correctly handles **string literals**:
```c
printf("/* Not a comment when inside string */");
```
and **backslash continuations**:
```c
// This is a comment \
   that continues on the next line
```

## Quick Start
```console
$ cc decomment.c -o decomment
$ ./decomment < input.c > output.c
```

