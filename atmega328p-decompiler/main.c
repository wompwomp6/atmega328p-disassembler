#include <stdio.h>
#include "file.h"
#include "intelHex8.h"
#include "disassembler.h"

void PrintUsageExit()
{
	printf("usage: atmega328p-disassembler.exe <filepath>");
	exit(EXIT_FAILURE);
}

int main(int argc, char** argv)
{
	if (argc != 2)
		PrintUsageExit();

	if (argv[1] == NULL)
		PrintUsageExit();

	File_t file = LoadFile(argv[1]);
	if (!IsHeapFileValid(&file))
	{
		printf("file invalid\n");
		PrintUsageExit();
	}

	iHex_t iHex = iHexOpen(file.data, file.size);

	CloseFile(&file);
	
	PrintDisassembly(iHex.bytes, iHex.size);

	printf("\ndisassembly done\n\n\npress end to close");

	//while (!GetAsyncKeyState(VK_END)) { Sleep(100); }
	
	iHexClose(&iHex);
	
}