
// HTTP_COMDlg.cpp : implementation file
//Hello. This is test edition
// I add second line

#include "stdafx.h"
#include "HTTP_COM.h"
#include "HTTP_COMDlg.h"
#include "afxdialogex.h"
#include <winhttp.h>
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CHTTP_COMDlg dialog



CHTTP_COMDlg::CHTTP_COMDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CHTTP_COMDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CHTTP_COMDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CHTTP_COMDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BTN_SEND, &CHTTP_COMDlg::OnBnClickedBtnSend)
END_MESSAGE_MAP()


// CHTTP_COMDlg message handlers

BOOL CHTTP_COMDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CHTTP_COMDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CHTTP_COMDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CHTTP_COMDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void CHTTP_COMDlg::OnBnClickedBtnSend()
{
	// TODO: Add your control notification handler code here
	CString url;
	//Get IP Address from the Edit Control
	GetDlgItemText(IDC_EDIT_URL, url);
	if (url.IsEmpty())
	{
		AfxMessageBox(_T("Please Enter a URL"));
		return;
	}

	//Parse the URL
	URL_COMPONENTS urlComponents = {};

	urlComponents.dwStructSize = sizeof(urlComponents);

	urlComponents.dwSchemeLength = (DWORD)-1;
	urlComponents.dwHostNameLength = (DWORD)-1;
	urlComponents.dwUrlPathLength = (DWORD)-1;
	urlComponents.dwExtraInfoLength = (DWORD)-1;

	if (!WinHttpCrackUrl(
		url.GetString(),
		0,
		0,
		&urlComponents))
	{
		AfxMessageBox(L"Invalid URL!");
		return;
	}

	CString hostName(
		urlComponents.lpszHostName,
		urlComponents.dwHostNameLength
		);

	CString urlPath(
		urlComponents.lpszUrlPath,
		urlComponents.dwUrlPathLength
		);

	CString extraInfo(
		urlComponents.lpszExtraInfo,
		urlComponents.dwExtraInfoLength
		);

	INTERNET_PORT port = urlComponents.nPort;

	DWORD scheme = urlComponents.nScheme;

	// Windows API handles
	HINTERNET hSession = NULL;
	HINTERNET hConnect = NULL;
	HINTERNET hRequest = NULL;

	DWORD errorCode = ERROR_SUCCESS;

	CString response;

	//1.Initialize Win HTTP
	hSession = WinHttpOpen(
		L"MyHttpClient",
		WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
		WINHTTP_NO_PROXY_NAME,
		WINHTTP_NO_PROXY_BYPASS,
		0
		);
	if (!hSession)
		goto Error;

	//2. Connect to HTTP Server
	hConnect = WinHttpConnect(
		hSession,
		hostName,
		port, 0
		);
	if (!hConnect)
		goto Error;

	//3.Create HTTP Get Request

	{
		CString requestPath = urlPath + extraInfo;
		if (requestPath.IsEmpty())
			requestPath = "/";

		DWORD requestFlags = 0;
		if (scheme == INTERNET_SCHEME_HTTPS)
			requestFlags = WINHTTP_FLAG_SECURE;

		hRequest = WinHttpOpenRequest(
			hConnect,
			L"GET",
			requestPath,
			NULL,
			WINHTTP_NO_REFERER,
			WINHTTP_DEFAULT_ACCEPT_TYPES,
			requestFlags
			);
	}
	if (!hRequest)
		goto Error;
	//4. Send HTTP Request
	if (!WinHttpSendRequest(
		hRequest,
		WINHTTP_NO_ADDITIONAL_HEADERS,
		0,
		WINHTTP_NO_REQUEST_DATA,
		0, 0, 0))
	{
		goto Error;
	}
	// 5. Receive server response
	if (!WinHttpReceiveResponse(hRequest, NULL))
		goto Error;

	//6. Read Response
	while (true)
	{
		DWORD bytesAvailable = 0;

		if (!WinHttpQueryDataAvailable(
			hRequest, &bytesAvailable))
		{
			goto Error;
		}
		if (bytesAvailable == 0)
			break;

		char *buffer = new char[bytesAvailable];

		DWORD bytesRead = 0;
		BOOL result = WinHttpReadData(hRequest, buffer, bytesAvailable, &bytesRead);

		if (!result){
			delete[] buffer;
			goto Error;
		}

		response.Append(CString(buffer), bytesRead);
		delete[] buffer;
	}
	// 7. Display response in Edit Control
	SetDlgItemText(IDC_EDIT_RESPONSE, response);
	goto Cleanup;
	//7. Display Response In Edit Control

Error:
	errorCode = GetLastError();
	{
		CString errorText;
		errorText.Format(_T("HTTP request failed. Error Code %lu", errorCode));
		SetDlgItemText(IDC_EDIT_RESPONSE, errorText);
	}

Cleanup:
	// 8. Release Windows API handles
	if (hRequest)
		WinHttpCloseHandle(hRequest);

	if (hConnect)
		WinHttpCloseHandle(hConnect);

	if (hSession)
		WinHttpCloseHandle(hSession);
}
