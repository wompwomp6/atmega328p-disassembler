#pragma once
#include <stdio.h>
#include "common.h"
#include "opcode.h"

void PrintDisassembly(BYTE* bytes, size_t size)
{
	for (size_t i = 0; i < size; i += sizeof(Instruction_t))
	{
		Instruction_t* instruction = (Instruction_t*)PTR_ADD(bytes, i);

		if (g_bigInstruction)
		{
			g_bigInstruction = FALSE;
			continue;
		}

		printf("0x%04hx:  %02hhx %02hhx ", i, instruction->low, instruction->high);

		PrintOpcode(instruction);
		
		printf("\n");
	}
}