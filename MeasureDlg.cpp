// MeasureDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Trice2.h"
#include "MeasureDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMeasureDlg

IMPLEMENT_DYNCREATE(CMeasureDlg, CFormView)

CMeasureDlg::CMeasureDlg()
	: CFormView(CMeasureDlg::IDD)
{
	//{{AFX_DATA_INIT(CMeasureDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

CMeasureDlg::~CMeasureDlg()
{
}

void CMeasureDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CMeasureDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CMeasureDlg, CFormView)
	//{{AFX_MSG_MAP(CMeasureDlg)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CMeasureDlg diagnostics

#ifdef _DEBUG
void CMeasureDlg::AssertValid() const
{
	CFormView::AssertValid();
}

void CMeasureDlg::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMeasureDlg message handlers

void CMeasureDlg::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
	ModifyStyle(WS_BORDER, 0);
  ModifyStyleEx(WS_EX_CLIENTEDGE, 0);
  
  UpdateWindow();
  ResizeParentToFit();
}
