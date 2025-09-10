#pragma once
#include "myBigChars.h"
#include <myTerm.h>
#include <stdio.h>
#include <string.h>
#define OFF 0
#define ON 1
#define SIZERAM 128
#define P 0b00000001
#define O 0b00000010
#define M 0b00000100
#define E 0b00001000
#define T 0b00010000

enum commands
{
  NOP = 0x00,
  CPUINFO = 0x01,
  READ = 0x0A,
  WRITE = 0x0B,
  LOAD = 0x14,
  STORE = 0x15,
  ADD = 0x1E,
  SUB = 0x1F,
  DIVIDE = 0x20,
  MUL = 0x21,
  JUMP = 0x28,
  JNEG = 0x29,
  JZ = 0x2A,
  HALT = 0x2B,
  NOT = 0x33,
  AND = 0x34,
  OR = 0x35,
  XOR = 0x36,
  JNS = 0x37,
  JC = 0x38,
  JNC = 0x39,
  JP = 0x3A,
  JNP = 0x3B,
  CHL = 0x3C,
  SHR = 0x3D,
  RCL = 0x3E,
  RCR = 0x3F,
  NEG = 0x40,
  ADDC = 0x41,
  SUBC = 0x42,
  LOGLC = 0x43,
  LOGRC = 0x44,
  RCCL = 0x45,
  RCCR = 0x46,
  MOVA = 0x47,
  MOVR = 0x48,
  MOVCA = 0x49,
  MOVCR = 0x4A,
  ADDC2 = 0x4B,
  SUBC2 = 0x4C
};

// константа размера массива, сохраняющего шрифт
#define BIGC 36
// массив, хранящий большой шрифт
extern int font[BIGC];

int sc_accumulatorGet (int *value);
int sc_accumulatorInit (void);
int sc_accumulatorSet (int value);
int sc_commandDecode (int value, int *sign, int *command, int *operand);
int sc_commandEncode (int sign, int command, int operand, int *value);
int sc_icounterGet (int *value);
int sc_icounterInit (void);
int sc_icounterSet (int value);
int sc_memoryGet (int address, int *value);
int sc_memoryInit (void);
int sc_memoryLoad (char *filename);
int sc_memorySave (char *filename);
int sc_memorySet (int address, int value);
int sc_regGet (int register1, int *value);
int sc_regInit (void);
int sc_regSet (int register1, int value);
int sc_commandValidate (int command);
void printAccumulator (void);
void printCell (int adress, enum Colors fg, enum Colors bg);
void printDecodedCommand (int value);
void printFlags (void);
void printIcounter (void);
void printTerm (int address, int input);
void printCommand (void);
void printBigCell (int address, int bigchars[18][ARR_SIZE]);