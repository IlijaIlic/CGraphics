
// VrteskaKolok.h : main header file for the VrteskaKolok application
//
#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols


// CVrteskaKolokApp:
// See VrteskaKolok.cpp for the implementation of this class
//

class CVrteskaKolokApp : public CWinApp
{
public:
	CVrteskaKolokApp() noexcept;


// Overrides
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Implementation
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CVrteskaKolokApp theApp;
