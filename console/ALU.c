#include <console.h>
#include <mySimpleComputer.h>

void
ADD_ (int oper)
{
  int temp_value;
  sc_memoryGet (oper, &temp_value);
  int value;
  sc_accumulatorGet (&value);
  value += temp_value;
  sc_accumulatorSet (value);
}

void
SUB_ (int oper)
{
  int temp_value;
  sc_memoryGet (oper, &temp_value);
  int value;
  sc_accumulatorGet (&value);
  value -= temp_value;
  sc_accumulatorSet (value);
}

void
DIVIDE_ (int oper)
{
  int temp_value;
  sc_memoryGet (oper, &temp_value);

  int acc_value;
  sc_accumulatorGet (&acc_value);

  int sign_temp = temp_value >> 14;
  int sign_val = acc_value >> 14;

  if (temp_value == 0)
    {
      sc_regSet (O, 1);
      sc_regSet (E, 1);
      return;
    }

  temp_value = temp_value << 17;
  acc_value = acc_value << 17;
  int result_value = (acc_value / temp_value) & 0x3FFF;

  if (sign_temp ^ sign_val)
    result_value |= 0x4000;

  sc_accumulatorSet (result_value);
}

void
MUL_ (int oper)
{
  int temp_value;
  sc_memoryGet (oper, &temp_value);

  int acc_value;
  sc_accumulatorGet (&acc_value);

  int sign_temp = temp_value >> 14;
  int sign_val = acc_value >> 14;

  if (sign_val)
    acc_value = ~(acc_value - 1);
  if (sign_temp)
    temp_value = ~(temp_value - 1);

  int result_value = (temp_value * acc_value) & 0x3FFF;

  if (sign_temp ^ sign_val)
    result_value = ((~result_value & 0x3FFF) + 1) | 0x4000;

  sc_accumulatorSet (result_value);
}

void
NOT_ (int oper)
{
  int value;
  sc_accumulatorGet (&value);
  sc_memorySet (oper, ~value);
}

void
AND_ (int oper)
{
  int temp_value;
  sc_memoryGet (oper, &temp_value);
  int value;
  sc_accumulatorGet (&value);
  int a = value & temp_value;
  sc_accumulatorSet (a);
}

int
alu (int command, int operand)
{
  switch (command)
    {
    case ADD:
      ADD_ (operand);
      break;
    case SUB:
      SUB_ (operand);
      break;
    case DIVIDE:
      DIVIDE_ (operand);
      break;
    case MUL:
      MUL_ (operand);
      break;
    case NOT:
      NOT_ (operand);
      break;
    case AND:
      AND_ (operand);
      break;
    default:
      return -1;
    }
  return 0;
}
