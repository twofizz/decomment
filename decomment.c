/*
 * Copyright (C) 2025  Kevin Garza 
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
/*
 * decomment.c
 *
 * A simple goto-based state machine implemented in C.
 * Removes inline and multiline C-style comments from
 * stdin and writes result to stdout.
 *
 * Usage:
 *   decomment < input.c > output.c
 */
#include <stdio.h>

int main(void)
{
    int c;

reading:
    c = fgetc(stdin);
    switch(c) {
        case EOF:   goto done;
        case '\\':  goto backslash_trap;
        case '"':   putchar(c); goto literal_dq;
        case '\'':  putchar(c); goto literal_sq;
        case '/':   goto slash;
        default:    putchar(c); goto reading;
    }

backslash_trap:
    c = fgetc(stdin);
    switch(c) {
        case EOF:   putchar('\\'); goto done;
        case '\n':  goto reading;
        default:    putchar('\\'); putchar(c); goto reading;
    }

literal_dq:
    c = fgetc(stdin);
    switch(c) {
        case EOF:   goto done;
        case '\\':  putchar(c); goto dq_esc;
        case '"':   putchar(c); goto reading;
        default:    putchar(c); goto literal_dq;
    }

dq_esc:
    c = fgetc(stdin);
    switch(c) {
        case EOF:   goto done;
        default:    putchar(c); goto literal_dq;
    }

literal_sq:
    c = fgetc(stdin);
    switch(c) {
        case EOF:   goto done;
        case '\\':  putchar(c); goto sq_esc;
        case '\'':  putchar(c); goto reading;
        default:    putchar(c); goto literal_sq;
    }

sq_esc:
    c = fgetc(stdin);
    switch(c) {
        case EOF:   goto done;
        default:    putchar(c); goto literal_sq;
    }

slash:    
    c = fgetc(stdin);
    switch(c) {
        case EOF:   putchar('/'); goto done;
        case '/':   goto line_cmt;
        case '*':   goto block_cmt;
        default:    putchar('/'); putchar(c); goto reading;
    }

line_cmt:
    c = fgetc(stdin);
    switch(c) {
        case EOF:   goto done;
        case '\n':  putchar(c); goto reading;
        case '\\':  goto line_cmt_esc;
        default:    goto line_cmt;
    }

line_cmt_esc:
    c = fgetc(stdin);
    switch(c) {
        case EOF:  goto done;
        case '\n': goto line_cmt;
        default:   goto line_cmt;
    }

block_cmt:
    c = fgetc(stdin);
    switch(c) {
        case EOF:  goto done;
        case '*':  goto block_end;
        default:   goto block_cmt;
    }

block_end:
    c = fgetc(stdin);
    switch(c) {
        case EOF:  goto done;
        case '/':  goto reading;
        case '*':  goto block_end;
        default:   goto block_cmt;
    }

done:
    return 0;
}
