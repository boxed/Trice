// ViewDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Trice2.h"
#include "ViewDlg.h"
#include "Trice2Doc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CViewDlg

IMPLEMENT_DYNCREATE(CViewDlg, CFormView)

CViewDlg::CViewDlg()
	: CFormView(CViewDlg::IDD)
{
	//{{AFX_DATA_INIT(CViewDlg)
	//}}AFX_DATA_INIT

  unInitialized = true;

  m_BgColor = 0x000000;
}

CViewDlg::~CViewDlg()
{
}

void CViewDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CViewDlg)
	DDX_Control(pDX, IDC_ROTATESHOW, m_RotateShow);
	DDX_Control(pDX, IDC_SHOWZ, m_ShowZ);
	DDX_Control(pDX, IDC_SHOWY, m_ShowY);
	DDX_Control(pDX, IDC_SHOWX, m_ShowX);
	DDX_Control(pDX, IDC_SHOWA, m_ShowA);
	DDX_Control(pDX, IDC_ANIMATE, m_Animate);
	DDX_Control(pDX, IDC_ZOOMS, m_Zoom);
	DDX_Control(pDX, IDC_VROTATEZS, m_RotateZ);
	DDX_Control(pDX, IDC_VROTATEYS, m_RotateY);
	DDX_Control(pDX, IDC_VROTATEXS, m_RotateX);
	DDX_Control(pDX, IDC_VROTATES, m_Rotate);
	DDX_Control(pDX, IDC_SHOWZSIZES, m_ShowZSize);
	DDX_Control(pDX, IDC_SHOWYSIZES, m_ShowYSize);
	DDX_Control(pDX, IDC_SHOWXSIZES, m_ShowXSize);
	DDX_Control(pDX, IDC_SHOWASIZES, m_ShowASize);
	DDX_Control(pDX, IDC_ANIMATESPEEDS, m_AnimateSpeed);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CViewDlg, CFormView)
	//{{AFX_MSG_MAP(CViewDlg)
	ON_BN_CLICKED(IDC_VECTORA, OnVectorA)
	ON_BN_CLICKED(IDC_BGCOLOR, OnBgColor)
	ON_BN_CLICKED(IDC_ANIMATE, OnAnimate)
	ON_BN_CLICKED(IDC_ROTATESHOW, OnRotateShow)
	ON_EN_CHANGE(IDC_VROTATE, OnChangeVRotate)
	ON_EN_CHANGE(IDC_VROTATEX, OnChangeVRotateX)
	ON_EN_CHANGE(IDC_VROTATEY, OnChangeVRotateY)
	ON_EN_CHANGE(IDC_VROTATEZ, OnChangeVRotateZ)
	ON_EN_CHANGE(IDC_ZOOM, OnChangeZoom)
	ON_EN_CHANGE(IDC_ANIMATESPEED, OnChangeAnimateSpeed)
	ON_BN_CLICKED(IDC_SHOWA, OnShowA)
	ON_BN_CLICKED(IDC_SHOWX, OnShowX)
	ON_BN_CLICKED(IDC_SHOWY, OnShowY)
	ON_BN_CLICKED(IDC_SHOWZ, OnShowZ)
	ON_EN_CHANGE(IDC_SHOWASIZE, OnChangeShowASize)
	ON_EN_CHANGE(IDC_SHOWYSIZE, OnChangeShowYSize)
	ON_EN_CHANGE(IDC_SHOWZSIZE, OnChangeShowZSize)
	ON_EN_CHANGE(IDC_SHOWXSIZE, OnChangeShowXSize)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CViewDlg diagnostics

#ifdef _DEBUG
void CViewDlg::AssertValid() const
{
	CFormView::AssertValid();
}

void CViewDlg::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CViewDlg message handlers

void CViewDlg::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
	ModifyStyle(WS_BORDER, 0);
  ModifyStyleEx(WS_EX_CLIENTEDGE, 0);

 	m_Zoom.SetRange(1, 999);
	m_RotateZ.SetRange(-999, 999);
	m_RotateY.SetRange(-999, 999);
	m_RotateX.SetRange(-999, 999);
	m_Rotate.SetRange(0, 359);
	m_ShowZSize.SetRange(0, 9999);
	m_ShowYSize.SetRange(0, 9999);
	m_ShowXSize.SetRange(0, 9999);
	m_ShowASize.SetRange(0, 9999);
	m_AnimateSpeed.SetRange(0, 9999);

  UpdateWindow();
  ResizeParentToFit();

  unInitialized = false;
}

void CViewDlg::OnVectorA() 
{
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  Hke *hke0 = d->DHke[0];
  if (hke0 == NULL)return;
  m_RotateX.SetPos(int(double(hke0->a1)*10));
  m_RotateY.SetPos(int(double(hke0->a2)*10));
  m_RotateZ.SetPos(0);

  UpdateWindow();
}

void CViewDlg::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  m_Zoom.SetPos(d->VZoom);
  m_RotateZ.SetPos(d->VRotateZ);
  m_RotateY.SetPos(d->VRotateY);
  m_RotateX.SetPos(d->VRotateX);
  m_Rotate.SetPos(d->VRotateDeg);
  m_ShowZSize.SetPos(d->VShowZSize);
  m_ShowYSize.SetPos(d->VShowYSize);
  m_ShowXSize.SetPos(d->VShowXSize);
  m_ShowASize.SetPos(d->VShowASize);
  m_AnimateSpeed.SetPos(d->VAnimateSpeed);

  m_ShowA.SetCheck(d->VShowA);
	m_ShowX.SetCheck(d->VShowX);
	m_ShowY.SetCheck(d->VShowY);
	m_ShowZ.SetCheck(d->VShowZ);
  m_RotateShow.SetCheck(d->VRotateShow);

  m_BgColor = d->VBgColor;

  CWnd *w = GetDlgItem(IDC_BGCOLORDISP);
  if (w == NULL)return;
  CDC *dc = w->GetDC();
  if (dc == NULL)return;
  dc->FillSolidRect(0, 0, 22, 21, m_BgColor);
}

void CViewDlg::OnDraw(CDC* pDC) 
{
  CWnd *w = GetDlgItem(IDC_BGCOLORDISP);
  if (w == NULL)return;
  CDC *dc = w->GetDC();
  if (dc == NULL)return;
  dc->FillSolidRect(0, 0, 22, 21, m_BgColor);
}

void CViewDlg::OnBgColor() 
{
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
	static COLORREF bla[16];

  CHOOSECOLOR clr;
  clr.hwndOwner = NULL;
  clr.hInstance = NULL;
  clr.rgbResult = m_BgColor;
  clr.lpCustColors = bla;
  clr.Flags = CC_FULLOPEN | CC_RGBINIT;
  clr.lCustData = NULL;
  clr.lpfnHook = NULL;
  clr.lpTemplateName = "Choose background color\0";
  clr.lStructSize = sizeof(clr);

  ChooseColor(&clr);

  d->VBgColor = clr.rgbResult;
  
  d->UpdateAllViews(NULL);
}

void CViewDlg::OnAnimate() 
{
	CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VAnimate = m_Animate.GetCheck();

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnView(CDocTemplate *docTemp)
{
	ASSERT_VALID(docTemp);
  CMDIChildWnd *active = ((CMDIFrameWnd *)AfxGetMainWnd())->MDIGetActive();
  if (active == NULL)
  {
    AfxMessageBox(AFX_IDP_COMMAND_FAILURE);
    return;
  }
  CFrameWnd *frame = docTemp->CreateNewFrame(GetDocument(), active);
  if (frame == NULL)
  {
    AfxMessageBox(AFX_IDP_COMMAND_FAILURE);
    return;
  }

  docTemp->InitialUpdateFrame(frame, GetDocument());
}

/*
// -boc how should this be done anyhow?
void CViewDlg::OnViewDataDlg() 
{
	CDocTemplate *docTemp = ((CTrice2App *)AfxGetApp())->m_pViewDlgTemplate;

  OnView(docTemp);
}*/

void CViewDlg::OnRotateShow() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VRotateShow = m_RotateShow.GetCheck();

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnChangeVRotate() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VRotateDeg = m_Rotate.GetPos();

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnChangeVRotateX() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VRotateX = m_RotateX.GetPos();

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnChangeVRotateY() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VRotateY = m_RotateY.GetPos();

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnChangeVRotateZ() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VRotateZ = m_RotateZ.GetPos();

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnChangeZoom() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VZoom = m_Zoom.GetPos();

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnChangeAnimateSpeed() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VAnimateSpeed = m_AnimateSpeed.GetPos();

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnShowA() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VShowA = m_ShowA.GetCheck();
  if (m_ShowA.GetCheck())
    GetDlgItem(IDC_SHOWASIZE)->EnableWindow(TRUE);
  else
    GetDlgItem(IDC_SHOWASIZE)->EnableWindow(FALSE);
  
  d->UpdateAllViews(NULL);
}

void CViewDlg::OnShowX() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VShowX = m_ShowX.GetCheck();
  if (m_ShowX.GetCheck())
    GetDlgItem(IDC_SHOWXSIZE)->EnableWindow(TRUE);
  else
    GetDlgItem(IDC_SHOWXSIZE)->EnableWindow(FALSE);

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnShowY() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VShowY = m_ShowY.GetCheck();
  if (m_ShowY.GetCheck())
    GetDlgItem(IDC_SHOWYSIZE)->EnableWindow(TRUE);
  else
    GetDlgItem(IDC_SHOWYSIZE)->EnableWindow(FALSE);

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnShowZ() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VShowZ = m_ShowZ.GetCheck();
  if (m_ShowZ.GetCheck())
    GetDlgItem(IDC_SHOWZSIZE)->EnableWindow(TRUE);
  else
    GetDlgItem(IDC_SHOWZSIZE)->EnableWindow(FALSE);

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnChangeShowASize() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VShowASize = m_ShowASize.GetPos();

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnChangeShowZSize() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VShowZSize = m_ShowZSize.GetPos();

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnChangeShowYSize() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VShowYSize = m_ShowYSize.GetPos();

  d->UpdateAllViews(NULL);
}

void CViewDlg::OnChangeShowXSize() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  d->VShowXSize = m_ShowXSize.GetPos();

  d->UpdateAllViews(NULL);
}
