
// HTTP_COM.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CHTTP_COMApp:
// See HTTP_COM.cpp for the implementation of this class
//

class CHTTP_COMApp : public CWinApp
{
public:
	CHTTP_COMApp();

// Overrides
public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
};

extern CHTTP_COMApp theApp;