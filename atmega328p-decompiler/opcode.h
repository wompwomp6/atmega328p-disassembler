#pragma once
#include "opcodeTable.h"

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

void PrintOpcodeArg(const Opcode_t* opcode, Instruction_t* instruction, const char* argStart)
{
	switch (argStart[0])
	{
	case 'A':
		printf("0x%hhx", ReadSplitMask(instruction, GetMask(opcode, 'A')));
		break;
	case 'b':
		printf("%hhu", ReadSplitMask(instruction, GetMask(opcode, 'b')));
		break;
	case 'R':
		switch (argStart[1])
		{
		case 'r':
			break;
			printf("r%hhu", ReadSplitMask(instruction, GetMask(opcode, 'r')));
		case 'd':
			printf("r%hhu", ReadSplitMask(instruction, GetMask(opcode, 'd')));
			break;

		default:
			printf("<FATAL ERROR> arg R extention not found %c\n", argStart[1]);
			exit(EXIT_FAILURE);
			break;
		}
		break;
	case 'K':
		printf("0x%hhx", ReadSplitMask(instruction, GetMask(opcode, 'K')));
		break;
	case 'k':
		printf("0x%hx", ReadSplitMask(instruction, GetMask(opcode, 'k')));
		break;
	case 's':
		printf("%hhu", ReadSplitMask(instruction, GetMask(opcode, 's')));
		break;
	case 'Z'://handle other case x,y,z + varients
		printf("Z");
		return;
		break;

		//handle case x, y, z + q and varients

	default:
		printf("<FATAL ERROR> arg id not found %c\n", argStart[0]);
		exit(EXIT_FAILURE);
		break;
	}
}

void PrintOpcode(Instruction_t* instruction)
{
	const Opcode_t* opcode = GetOpcode(instruction);
	if (!opcode)
	{
		printf("???");
		return;
	}

	PrintOpcodeName(opcode);

	if (!memcmp(opcode->operands, "None", 4))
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

