#include "main.h"
#include "MinHook.h"

DWORD sampbase = 0;

typedef bool( __thiscall* MsgProcFn )( void*, UINT, WPARAM, LPARAM );
MsgProcFn original_MsgProc = nullptr;

bool __fastcall hooked_CDXUTEditBox_MsgProc( CDXUTEditBox* editbox, void*, UINT uMsg, WPARAM wParam, LPARAM lParam )
{
	if( uMsg == WM_CHAR && wParam == 127 )
		return true;

	input::Update( uMsg, wParam, lParam );

	if( uMsg == WM_KEYDOWN && input::Process( editbox ) )
	{
		// trigger a string analysis ( CUniBuffer::Analyse() ), fix broken text selection and cursor position
		// looks hacky but DXUT itself does this in CDXUTIMEEditBox::SendCompString()
		original_MsgProc( editbox, WM_CHAR, '1', 0 );
		original_MsgProc( editbox, WM_CHAR, VK_BACK, 0 );

		return true;
	}

	return original_MsgProc( editbox, uMsg, wParam, lParam );
}

void Start( HINSTANCE mod )
{
	do
	{
		Sleep( 5000 );
	}
	while( !( sampbase = ( DWORD )GetModuleHandleW( L"samp.dll" ) ) );

	if( !address::Init() )
	{
		MessageBoxW( 0,
					 L"Failed to initialize addresses. Only 0.3.7 R1/R3/R5-1 versions of SA-MP are supported.",
					 L"ctrlinputfix.asi", MB_OK | MB_ICONERROR
		);

		FreeLibraryAndExitThread( mod, 0 );
		return;
	}

	if( MH_Initialize() != MH_OK )
	{
		FreeLibraryAndExitThread( mod, 0 );
		return;
	}

	auto hook = MH_CreateHook( ( LPVOID )address::CDXUTEditBox_MsgProc, hooked_CDXUTEditBox_MsgProc, ( LPVOID* )&original_MsgProc );
	if( hook != MH_OK )
	{
		MH_Uninitialize();
		FreeLibraryAndExitThread( mod, 0 );
		return;
	}

	if( MH_EnableHook( MH_ALL_HOOKS ) != MH_OK )
	{
		MH_Uninitialize();
		FreeLibraryAndExitThread( mod, 0 );
		return;
	}
}

BOOL WINAPI DllMain( HINSTANCE mod, DWORD reason, void* reserved )
{
	if( reason == DLL_PROCESS_ATTACH )
	{
		auto thread = CreateThread( 0, 0, ( LPTHREAD_START_ROUTINE )Start, mod, 0, 0 );
		if( thread )
			CloseHandle( ( HANDLE )thread );
	}

	return true;
}