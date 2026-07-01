#include "address.h"

enum SAMPVersion
{
	VERSION_037R1,
	VERSION_037R3,
	VERSION_037R5_1,
	VERSION_UNKNOWN
};

SAMPVersion GetSAMPVersion()
{
	auto nt = ( IMAGE_NT_HEADERS* )( sampbase + ( ( IMAGE_DOS_HEADER* )sampbase )->e_lfanew );
	auto ep = nt->OptionalHeader.AddressOfEntryPoint;

	switch( ep )
	{
		case 0x31DF13: return VERSION_037R1;
		case 0xCC4D0: return VERSION_037R3;
		case 0xCBC90: return VERSION_037R5_1;
		default: return VERSION_UNKNOWN;
	}
}

namespace address
{
	DWORD CDXUTEditBox_MsgProc = 0;

	DWORD CDXUTEditBox_PlaceCaret = 0;

	DWORD CUniBuffer_GetPriorItemPos = 0;
	DWORD CUniBuffer_GetNextItemPos = 0;

	bool Init()
	{
		switch( GetSAMPVersion() )
		{
			case VERSION_037R1:
			{
				CDXUTEditBox_MsgProc = sampbase + 0x84D00;

				CDXUTEditBox_PlaceCaret = sampbase + 0x80E50;

				CUniBuffer_GetPriorItemPos = sampbase + 0x97770;
				CUniBuffer_GetNextItemPos = sampbase + 0x97800;

				return true;
			}
			case VERSION_037R3:
			{
				CDXUTEditBox_MsgProc = sampbase + 0x88C10;

				CDXUTEditBox_PlaceCaret = sampbase + 0x84D60;

				CUniBuffer_GetPriorItemPos = sampbase + 0x9B6B0;
				CUniBuffer_GetNextItemPos = sampbase + 0x9B740;

				return true;
			}
			case VERSION_037R5_1:
			{
				CDXUTEditBox_MsgProc = sampbase + 0x89320;

				CDXUTEditBox_PlaceCaret = sampbase + 0x85470;

				CUniBuffer_GetPriorItemPos = sampbase + 0x9BDC0;
				CUniBuffer_GetNextItemPos = sampbase + 0x9BE50;

				return true;
			}
			default: return false;
		}
	}
}