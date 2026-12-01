#pragma once
#include "tables.h"

typedef struct Instruction_t
{
	union
	{
		WORD word;
		struct
		{
			BYTE low;
			BYTE high;
		};
	};
}Instruction_t;

WORD GetMask(Opcode_t* opcode, char key)
{
	WORD mask = 0;

	size_t maskBitIndex = 0;
	for (size_t i = strlen(opcode->opcode); i > 0; i--)
	{
		char byte = opcode->opcode[i - 1];

		if (byte == ' ')
			continue;

		if (byte == key)
			SET_BIT(mask, maskBitIndex);

		maskBitIndex++;
	}

	return mask;
}

WORD ReadSplitMask(Instruction_t* instruction, WORD mask)
{
	WORD result = 0;
	WORD maskIndex = 0;

	for (size_t i = 0; i < sizeof(mask) * 8; i++)
	{
		if (!IS_BIT_SET(mask, i))
			continue;

		if (IS_BIT_SET(instruction->word, i))
			SET_BIT(result, maskIndex);

		maskIndex++;
	}

	return result;
}

const Opcode_t* GetOpcode(Instruction_t* instruction)
{
	for (size_t i = 0; i < ARRAY_SIZE(opcodeTable); i++)
	{
		Opcode_t* opcode = &opcodeTable[i];
		WORD posMask = GetMask(opcode, '1');
		WORD mask = GetMask(opcode, '0') | posMask;

		if (READ_MASK(instruction->word, mask) == posMask)
		{
			return opcode;
		}
	}
	return NULL;
}

const Operand_t* GetOperand(char arg)
{
	for (size_t i = 0; i < ARRAY_SIZE(operandTable); i++)
	{
		Operand_t* operand = &operandTable[i];
		if (operand->arg == arg)
			return operand;
	}
	return NULL;
}

void PrintOpcodeName(const Opcode_t* opcode)
{
	for (size_t i = 0; i < strlen(opcode->syntax); i++)
	{
		char c = opcode->syntax[i];
		if (c == ' ')
			break;

		printf("%c", (char)tolower((char)c));
	}
	printf(" ");
}

void PrintXYZPtr(const Opcode_t* opcode, Instruction_t* instruction, const char* argStart)
{
	size_t printLen = 1;
	if (argStart[0] == '+' || argStart[0] == '-' ||
		argStart[1] == '+' || argStart[1] == '-')
		printLen++;

	for (size_t i = 0; i < printLen; i++)
	{
		printf("%c", argStart[i]);
	}

	WORD mask = GetMask(opcode, 'q');
	if (mask)
	{
		printf(FORMAT_u8, ReadSplitMask(instruction, mask));
	}
}

static BYTE g_bigInstruction = FALSE;//little hack for 32 bits large instructions

void PrintOpcodeArg(const Opcode_t* opcode, Instruction_t* instruction, const char* argStart)
{
	if (ContainsXYZPointer(opcode) && 
		argStart[0] == 'X' ||
		argStart[1] == 'X' ||
		argStart[0] == 'Y' ||
		argStart[1] == 'Y' ||
		argStart[0] == 'Z' ||
		argStart[1] == 'Z')
	{
		PrintXYZPtr(opcode, instruction, argStart);
		return;
	}

	const Operand_t* operand = GetOperand(argStart[0]);
	if (!operand)
	{
		printf("???");
		return;
	}

	size_t keyCount = strlen(operand->keys);
	if (keyCount > 2)
	{
		printf("<FATAL ERROR> key count is bigger then expected %llu\n", keyCount);
		exit(EXIT_FAILURE);
	}

	WORD mask = NULL;
	for (size_t i = 0; i < keyCount; i++)
	{
		mask |= GetMask(opcode, operand->keys[i]);
	}

	const char* format = operand->format;

	WORD result = ReadSplitMask(instruction, mask);

	if (isLargeInstruction(opcode) && *argStart == 'k')
	{
		g_bigInstruction = TRUE;

		WORD addressLow = (instruction + 1)->word;
		DWORD address = (result << 16) + addressLow;


		printf(FORMAT_h32, address * 2);
		return;
	}

	if (StrCmp(opcode->syntax, "LDI ") && argStart[0] == 'R')
		result += 16;

	if (StrCmp(opcode->syntax, "CBR ") && argStart[0] == 'K')
		result = ~result;

	if (StrCmp(opcode->syntax, "MOVW "))
		result *= 2;

	if (StrCmp(opcode->syntax, "R") || StrCmp(opcode->syntax, "BR") && *argStart == 'k')
	{
		printf(".");

		if (!result)
			return;

		if (result & 0x0800)//check if k is neg
			result |= 0xF000;//set neg bit for i16 (cuz k is not 16 bits so will never make the print neg sign)
		else
			printf("+");

		result *= 2;

		format = FORMAT_i16;
	}

	printf(format, result);
}

void PrintOpcode(Instruction_t* instruction)
{
	const Opcode_t* opcode = GetOpcode(instruction);
	if (!opcode)
	{
		printf(".word "FORMAT_h16, instruction->word);
		return;
	}

	if (isLargeInstruction(opcode))
	{
		Instruction_t* nextInstruction = instruction + 1;
		printf("%02hhx %02hhx ", nextInstruction->low, nextInstruction->high);
	}

	PrintOpcodeName(opcode);

	if (StrCmp(opcode->operands, "None"))
		return;

	char* pSpace = strchr(opcode->syntax, ' ');
	if (!pSpace)
	{
		printf("<FATAL ERROR> space char not found\n");
		exit(EXIT_FAILURE);
	}

	PrintOpcodeArg(opcode, instruction, pSpace + 1);

	char* pComma = strchr(opcode->syntax, ',');
	if (pComma)
	{
		printf(", ");

		pComma++;
		if (*pComma == ' ')
			pComma++;

		PrintOpcodeArg(opcode, instruction, pComma);
	}
}

