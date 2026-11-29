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

#define OPCODE_NAME_MAX_SIZE 8
typedef struct OpcodeName_t 
{
	size_t size;
	char str[OPCODE_NAME_MAX_SIZE];
}OpcodeName_t;

void GetOpcodeName(const Opcode_t* opcode, OpcodeName_t* name)
{
	if (!opcode || !name)
		return;

	memset(name->str, NULL, OPCODE_NAME_MAX_SIZE);

	for (size_t i = 0; i < OPCODE_NAME_MAX_SIZE - 1; i++)
	{
		char byte = (char)tolower((char)opcode->syntax[i]);
		if (byte == ' ' || byte == '\0')
			break;

		name->str[i] = byte;
	}

	name->size = strlen(name->str);
}
//WORD GetOpcodeArg(Instruction_t* instruction, const Opcode_t* opcode, BYTE argIndex)
//{
//	if (!instruction || !opcode || argIndex >= MAX_ARGS)
//		return NULL;
//
//	WORD result = NULL;
//
//	WORD bitMaskCount = NULL;
//	for (size_t i = 0; i < (sizeof(result) * 8); i++)
//	{
//		WORD singleBitMask = CREATE_MASK(i);
//		if (IS_MASK_SET(opcode->argMasks[argIndex], singleBitMask))
//		{
//			if (IS_MASK_SET(instruction->word, singleBitMask))
//			{
//				SET_BIT(result, bitMaskCount);
//			}
//			bitMaskCount++;
//		}
//	}
//	return result;
//}

void PrintOpcode(Instruction_t* instruction)
{
	const Opcode_t* opcode = GetOpcode(instruction);
	if (!opcode)
	{
		printf("invalid opcode");
		return;
	}

	OpcodeName_t name;
	GetOpcodeName(opcode, &name);
	printf("%s", name.str);
}

