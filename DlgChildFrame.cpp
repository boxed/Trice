// DlgChildFrame.cpp : implementation file
//

#include "stdafx.h"
#include "Trice2.h"
#include "DlgChildFrame.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgChildFrame

IMPLEMENT_DYNCREATE(CDlgChildFrame, CMDIChildWnd)

BEGIN_MESSAGE_MAP(CDlgChildFrame, CMDIChildWnd)
	//{{AFX_MSG_MAP(CDlgChildFrame)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

CDlgChildFrame::CDlgChildFrame()
{
}

CDlgChildFrame::~CDlgChildFrame()
{
}



/////////////////////////////////////////////////////////////////////////////
// CDlgChildFrame message handlers

BOOL CDlgChildFrame::PreCreateWindow(CREATESTRUCT& cs) 
{
	if( !CMDIChildWnd::PreCreateWindow(cs) )
		return FALSE;

  cs.style &= ~WS_THICKFRAME;
  cs.dwExStyle |= WS_EX_TOOLWINDOW;

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CDlgChildFrame diagnostics

#ifdef _DEBUG
void CDlgChildFrame::AssertValid() const
{
	CMDIChildWnd::AssertValid();
}

void CDlgChildFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWnd::Dump(dc);
}

#endif //_DEBUG
