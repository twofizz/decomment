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
    case EOF:
        goto done;
    case '"': /* double-quote literal */
        putchar(c);
        goto literal_dq; 
    case '\'': /* single-quote literal */
        putchar(c);
        goto literal_sq;
    case '/': /*
     * Might be start of a comment.
     */
        goto slash;
    default:
        putchar(c);
        goto reading;
    }

literal_dq:
    /*
     * inside a string literal
     */
    c = fgetc(stdin);
    putchar(c);

    switch(c) {
    case EOF:
        goto done;
    case '\\':  /* char *s = "string with escaped quote: \""; */
        c = fgetc(stdin);
        putchar(c);
        goto literal_dq;
    case '"':
        goto reading;
    default:
        goto literal_dq;
    }

literal_sq:
    /*
     * inside a char literal
     */
    c = fgetc(stdin);
    putchar(c);

    switch(c) {
    case EOF:
        goto done;
    case '\\': /* char s = '\''; // escaped single quote */
        c = fgetc(stdin);
        putchar(c);
        goto literal_sq;
    case '\'': /* end of char literal */
        goto reading;
    default:
        goto literal_sq;
    }

slash:    
    /* saw a single '/' 
     * decide what follows 
     */
    c = fgetc(stdin);

    switch(c) {
    case EOF:  /* lone '/' at EOF */
        goto done;  
    case '/':     // start of // comment
        goto line_comment;
    case '*':    // start of /* */ comment
        goto block_comment;
    default:
        putchar('/'); // not a comment, just a '/'
        putchar(c);  
        goto reading;
    }
line_comment:
    c = fgetc(stdin);

    switch(c) {
    case EOF:
        goto done;
    case '\n':
        putchar(c);
        goto reading;
    default:
        goto line_comment;
    }

block_comment:

    c = fgetc(stdin);
    switch(c) {
    case EOF:
        goto done;
    case '*':  
        goto block_end;
    default:
        goto block_comment;
    }

block_end:
    /* check for '/' to end block comment
    */
    c = fgetc(stdin);

    switch(c) {
    case EOF:
        goto done;
    case '/': /* 
     * actual end of block comment
     */
        goto reading;
    default:
        goto block_comment; // it was a * inside comment, not the end
    }

done:
   return 0;
}

