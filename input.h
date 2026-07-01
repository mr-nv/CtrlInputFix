#pragma once
#include "main.h"

namespace input
{
	void Update( UINT msg, WPARAM wparam, LPARAM lparam );
	bool Process( CDXUTEditBox* editbox );

	bool IsHoldingCtrl();
	bool IsPressingBackspace();
	bool IsPressingDelete();
}