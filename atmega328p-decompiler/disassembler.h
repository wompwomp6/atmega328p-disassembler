#pragma once
#include <stdio.h>
#include "common.h"
#include "opcode.h"


typedef const char* Label_t;

Label_t* labelTable = NULL;

void InitLabelTable(size_t progSize)
{
	size_t size = sizeof(Label_t) * (progSize / sizeof(WORD));
	labelTable = (Label_t*)malloc(size);
	memset(labelTable, NULL, size);
}

void PushLabel(Label_t name, size_t address)
{
	if (!labelTable || !name)
		return;

	labelTable[address / sizeof(WORD)] = name;
}

Label_t GetLabel(size_t address)
{
	return labelTable[address / sizeof(WORD)];
}

void PharseLabels(BYTE* bytes, size_t size)
{
	InitLabelTable(size);

	PushLabel("Vectors", 0x0);
	for (size_t i = 0; i < size; i += sizeof(Instruction_t))
	{
		Instruction_t* instruction = (Instruction_t*)PTR_ADD(bytes, i);

		if (g_bigInstruction)
		{
			g_bigInstruction = FALSE;
			continue;
		}

		const Opcode_t* opcode = GetOpcode(instruction);
		if (!opcode)
			continue;


		//if (i < 0x68 && StrCmp(opcode->syntax, "JMP "))
		//{
		//
		//}

		if (StrCmp(opcode->syntax, "JMP ") || StrCmp(opcode->syntax, "CALL "))
		{
			char* buff = (char*)malloc(8);
			snprintf(buff, sizeof(buff), "sub_%hx", i);
			PushLabel(buff, i);
		}
	}
	g_bigInstruction = FALSE;
}

void PrintDisassembly(BYTE* bytes, size_t size)
{
	PharseLabels(bytes, size);

	for (size_t i = 0; i < size; i += sizeof(Instruction_t))
	{
		Instruction_t* instruction = (Instruction_t*)PTR_ADD(bytes, i);

		if (g_bigInstruction)
		{
			g_bigInstruction = FALSE;
			continue;
		}

		//Label_t label = GetLabel(i);
		//if (label)
		//{
		//	printf("0x%04hx:  %s\n", i, label);
		//}

		printf("0x%04hx:  %02hhx %02hhx ", i, instruction->low, instruction->high);

		PrintOpcode(instruction);

		printf("\n");
	}
}