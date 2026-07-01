#pragma once
#include <Windows.h>

#pragma pack( push, 1 )

struct CUniBuffer
{
public:
	wchar_t* m_pwszBuffer;
};

struct CDXUTEditBox
{
private:
	char pad1[ 0x4D ];
public:
	CUniBuffer m_Buffer;
private:
	char pad2[ 0xC8 ];
public:
	int m_nCaret;
private:
	char pad3[ 1 ];
public:
	int m_nSelStart;
};

#pragma pack( pop )