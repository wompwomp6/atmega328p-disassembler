#pragma once
#include <Windows.h>
#include "common.h"

typedef struct iHex_t
{
	size_t size;
	BYTE* bytes;
}iHex_t;

typedef enum RecordType_t
{
	Data,
	EndOfFile,
	ExtendedSegmentAddress,
	StartSegmentAddress,
	ExtendedLinearAddress,
	StartLinearAddress,
}RecordType_t;


#define MAX_BYTE_COUNT UCHAR_MAX
typedef struct iHexLine_t
{
	BYTE byteCount;
	WORD address;
	BYTE recordType;
	BYTE data[MAX_BYTE_COUNT];
	BYTE checkSum;
}iHexLine_t;

#pragma pack(push, 1)
typedef struct iHexLineRaw_t
{
	BYTE startCode;
	WORD byteCount;
	DWORD address;
	WORD recordType;
	WORD data[0];
	//checkSum is after the last data byte
}iHexLineRaw_t;
#pragma pack(pop)
#undef iHexLineRaw_t

BYTE IsCheckSumValid(iHexLine_t* iHexLine)
{
	if (!iHexLine)
		return FALSE;

	BYTE checkSum = NULL;

	checkSum += iHexLine->byteCount;
	checkSum += iHexLine->address;
	checkSum += iHexLine->recordType;

	for (size_t i = 0; i < iHexLine->byteCount; i++)
	{
		checkSum += iHexLine->data[i];
	}

	//two's complement
	checkSum = ~checkSum;//flip all bits
	checkSum++;// add one

	return checkSum == iHexLine->checkSum;
}


BYTE iHexPharseLine(BYTE* lineStart, iHexLine_t* iHexLine)
{
	if (!lineStart || !iHexLine)
		return FALSE;

	iHexLineRaw_t* rawLine = (iHexLineRaw_t*)lineStart;

	iHexLine->byteCount = atoh8(&rawLine->byteCount);
	iHexLine->address = atoh16(&rawLine->address);
	iHexLine->recordType = aton8(&rawLine->recordType);
	for (size_t i = 0; i < iHexLine->byteCount; i++)
	{
		iHexLine->data[i] = atoh8(&rawLine->data[i]);
	}
	iHexLine->checkSum = atoh8(&rawLine->data[iHexLine->byteCount]);//get last byte of data for checksum

#ifdef VALID_CHECKSUM
	if (!IsCheckSumValid(iHexLine))
	{
		printf("<FATAL ERROR> checkSum Invalid For Address %p\n", iHexLine->address);
		exit(EXIT_FAILURE);
		return FALSE;
	}
#endif

	return TRUE;
}

size_t iHexStartCodeCount(BYTE* fileBytes, size_t fileSize)
{
	if (!fileBytes || !fileSize)
		return NULL;

	size_t lines = NULL;
	for (size_t i = 0; i < fileSize; i++)
	{
		if (*(BYTE*)PTR_ADD(fileBytes, i) == ':')
		{
			lines++;
		}
	}
	return lines;
}

size_t iHexMaxSize(iHexLine_t* lines, size_t lineCount)
{
	if (!lines || !lineCount)
		return NULL;

	iHexLine_t* highestAddressLine = lines;
	for (size_t i = 0; i < lineCount; i++)
	{
		iHexLine_t* line = &lines[i];
		if (line->recordType == EndOfFile)
			break;

		if (line->address > highestAddressLine->address)
		{
			highestAddressLine = line;
		}
	}

	return highestAddressLine->address + highestAddressLine->byteCount;
}

BYTE iHexFillData(BYTE* dataBytes, iHexLine_t* lines, size_t lineCount)
{
	if (!dataBytes || !lines || !lineCount)
		return FALSE;

	for (size_t i = 0; i < lineCount; i++)
	{
		iHexLine_t* line = &lines[i];
		if (line->recordType == EndOfFile || !line->byteCount)
			break;

		memcpy(PTR_ADD(dataBytes, line->address), line->data, line->byteCount);
	}

	return TRUE;
}

iHex_t iHexOpen(BYTE* fileBytes, size_t fileSize)
{
	iHex_t iHex = { NULL, NULL };
	if (!fileBytes || !fileSize)
		return iHex;

	size_t startCodeCount = iHexStartCodeCount(fileBytes, fileSize);
	if (!startCodeCount)
		return iHex;

	iHexLine_t* lines = (iHexLine_t*)malloc(sizeof(iHexLine_t) * startCodeCount);
	if (!lines)
		return iHex;

	size_t lineCount = NULL;
	for (size_t i = 0; i < fileSize; i++)
	{
		BYTE* currentByte = (BYTE*)PTR_ADD(fileBytes, i);
		if (*currentByte == ':')
		{
			iHexLine_t* line = &lines[lineCount];
			iHexPharseLine(currentByte, line);
			lineCount++;

			if (line->recordType == EndOfFile)
				break;
		}
	}

	size_t maxSize = iHexMaxSize(lines, lineCount);
	if (!maxSize)
	{
		free(lines);
		return iHex;
	}

	if (!DIVISIBLE(maxSize, 2))
	{
		maxSize++;
	}

	BYTE* bytes = (BYTE*)malloc(maxSize);
	if (!bytes)
	{
		free(lines);
		return iHex;
	}

	memset(bytes, NULL, maxSize);

	iHexFillData(bytes, lines, lineCount);

	iHex.bytes = bytes;
	iHex.size = maxSize;

	free(lines);
	return iHex;
}

void iHexClose(iHex_t* ihex)
{
	if (!ihex)
		return;

	free(ihex->bytes);

	ihex->bytes = NULL;
	ihex->size = NULL;
}
