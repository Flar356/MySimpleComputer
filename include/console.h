#ifndef CONSOLE_H
#define CONSOLE_H

#include "myBigChars.h"
#include "myTerm.h"

void printCell (int address, enum Colors fg, enum Colors bg);
void printFlags ();
void printDecodedCommand (int value);
void printAccumulator ();
void printCounters ();
void printTerm (int address, int input);
void printCommand ();
void printBigCell (int address, int bigchars[18][ARR_SIZE]);

void CU (void);
int alu (int command, int operand);
void IRC (int signum);
#endif // CONSOLE_H