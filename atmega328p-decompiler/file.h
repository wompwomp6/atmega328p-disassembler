#pragma once
#include <Windows.h>

typedef struct File_t
{
	HFILE handle;
	size_t size;
	BYTE* data;
}File_t;

BOOL IsHeapFileValid(File_t* file)
{
	if (!file)
		return FALSE;

	if (!file->handle)
		return FALSE;

	if (!file->size)
		return FALSE;

	if (!file->data)
		return FALSE;

	return TRUE;
}

void CloseFile(File_t* file)
{
	if (!file)
		return;

	if (file->handle != NULL || file->handle != INVALID_HANDLE_VALUE)
	{
		CloseHandle(file->handle);
		file->handle = NULL;
	}

	file->size = NULL;
	
	if (file->data)
	{
		free(file->data);
		file->data = NULL;
	}
}

File_t LoadFile(const char* filePath)
{
	File_t file = { NULL, NULL, NULL };

	OFSTRUCT of;
	file.handle = OpenFile(filePath, &of, OF_READ);
	if (!file.handle)
	{
		CloseFile(&file);
		return file;
	}

	if (!GetFileSizeEx(file.handle, &file.size))
	{
		CloseFile(&file);
		return file;
	}

	file.data = malloc(file.size);
	memset(file.data, NULL, file.size);
	if (!file.data)
	{
		CloseFile(&file);
		return file;
	}

	if (!ReadFile(file.handle, file.data, file.size, NULL, NULL))
	{
		CloseFile(&file);
		return file;
	}

	return file;
}