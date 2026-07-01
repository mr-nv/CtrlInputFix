#include "input.h"

namespace input
{
	// 0 -> holding ctrl
	// 1 -> pressing backspace
	// 2 -> pressing delete
	bool states[] = { false, false, false };

	void Update( UINT msg, WPARAM wparam, LPARAM lparam )
	{
		// reset backspace and delete states for this call
		states[ 1 ] = states[ 2 ] = false;

		if( msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN )
		{
			switch( wparam )
			{
				case VK_CONTROL:
				{
					states[ 0 ] = true;
					break;
				}
				case VK_BACK:
				{
					states[ 1 ] = true;
					break;
				}
				case VK_DELETE:
				{
					states[ 2 ] = true;
					break;
				}
				default: break;
			}
		}
		else if( msg == WM_KEYUP || msg == WM_SYSKEYUP )
		{
			switch( wparam )
			{
				case VK_CONTROL:
				{
					states[ 0 ] = false;
					break;
				}
				case VK_BACK:
				{
					states[ 1 ] = false;
					break;
				}
				case VK_DELETE:
				{
					states[ 2 ] = false;
					break;
				}
				default: break;
			}
		}
	}

	bool Process( CDXUTEditBox* editbox )
	{
		if( !editbox->m_Buffer.m_pwszBuffer )
			return false;

		if( IsHoldingCtrl() )
		{
			int pos = editbox->m_nCaret;
			wchar_t* buffer = editbox->m_Buffer.m_pwszBuffer;

			if( IsPressingBackspace() )
			{
				// are we at the start?
				if( pos == 0 ) return false;

				typedef void( __thiscall* GetPriorItemPosFn )( CUniBuffer*, int nCP, int* pPrior );
				static auto GetPriorItemPos = ( GetPriorItemPosFn )address::CUniBuffer_GetPriorItemPos;

				int caret = pos;
				GetPriorItemPos( &editbox->m_Buffer, caret, &caret );

				if( caret != pos )
				{
					wchar_t* dst = buffer + caret;
					wchar_t* src = buffer + pos;

					while( ( *dst++ = *src++ ) );

					typedef void( __thiscall* PlaceCaretFn )( CDXUTEditBox*, int nCP );
					static auto PlaceCaret = ( PlaceCaretFn )address::CDXUTEditBox_PlaceCaret;

					PlaceCaret( editbox, caret );

					editbox->m_nSelStart = caret;

					return true;
				}
			}
			else if( IsPressingDelete() )
			{
				// are we at the end?
				if( buffer[ pos ] == ( wchar_t )0 ) return false;

				typedef void( __thiscall* GetNextItemPosFn )( CUniBuffer*, int nCP, int* pPrior );
				static auto GetNextItemPos = ( GetNextItemPosFn )address::CUniBuffer_GetNextItemPos;

				int caret = pos;
				GetNextItemPos( &editbox->m_Buffer, caret, &caret );

				if( caret != pos )
				{
					wchar_t* dst = buffer + pos;
					wchar_t* src = buffer + caret;

					while( ( *dst++ = *src++ ) );

					return true;
				}
			}
		}

		return false;
	}

	bool IsHoldingCtrl()
	{
		return states[ 0 ];
	}

	bool IsPressingBackspace()
	{
		return states[ 1 ];
	}

	bool IsPressingDelete()
	{
		return states[ 2 ];
	}
}