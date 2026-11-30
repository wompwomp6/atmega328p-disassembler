#pragma once
#ifndef BYTE
typedef unsigned char BYTE;
#endif
#ifndef WORD
typedef unsigned short WORD;
#endif

#define PTR_ADD(ptr, size) ((void*)((size_t)(ptr) + (size_t)(size)))

#define DIVISIBLE(number, divider) (((number) % (divider))==0)

#define READ_MASK(value, mask) ((value) & (mask))
#define IS_MASK_SET(value, mask) (READ_MASK(value, mask) == (mask))

#define CREATE_MASK(bit) (1 << (bit))

#define IS_BIT_SET(value, bit) (IS_MASK_SET(value, CREATE_MASK(bit)))

#define SET_BIT(value, bit) ((value) |= CREATE_MASK(bit))

#define ARRAY_SIZE(array) (sizeof(array) / sizeof(array[0]))

#define StrCmp(str, subStr) (!memcmp(str, subStr, strlen(subStr)))

BYTE aton8(const char* str)
{
	BYTE result = 0;

	for (BYTE i = 0; i < 2; i++)
	{
		if (str[i] < '0' || str[i] > '9')
			break;

		result = (result * 10) + (str[i] - '0');
	}

	return result;
}

BYTE atoh8(const char* str)
{
	BYTE result = 0;

	for (BYTE i = 0; i < 2; i++)
	{
		BYTE digit = str[i];

		if (digit >= '0' && digit <= '9')
			digit -= '0';
		else if (digit >= 'A' && digit <= 'F')
			digit = digit - 'A' + 10;
		else if (digit >= 'a' && digit <= 'f')
			digit = digit - 'a' + 10;
		else
			break;

		result = (result << 4) | digit;
	}

	return result;
}

WORD atoh16(const char* str)
{
	WORD result = 0;

	for (BYTE i = 0; i < 4; i++)
	{
		BYTE digit = str[i];

		if (digit >= '0' && digit <= '9')
			digit -= '0';
		else if (digit >= 'A' && digit <= 'F')
			digit = digit - 'A' + 10;
		else if (digit >= 'a' && digit <= 'f')
			digit = digit - 'a' + 10;
		else
			break;

		result = (result << 4) | digit;
	}

	return result;
}