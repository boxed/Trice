// DataDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Trice2.h"
#include "DataDlg.h"
#include "trice2doc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDataDlg

IMPLEMENT_DYNCREATE(CDataDlg, CFormView)

CDataDlg::CDataDlg()
	: CFormView(CDataDlg::IDD)
{
	//{{AFX_DATA_INIT(CDataDlg)
	//}}AFX_DATA_INIT

  unInitialized = true;
}

CDataDlg::~CDataDlg()
{
}

void CDataDlg::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDataDlg)
	DDX_Control(pDX, IDC_SCALES, m_Scale);
	DDX_Control(pDX, IDC_TILTS, m_Tilt);
	DDX_Control(pDX, IDC_AXISKS, m_AxisK);
	DDX_Control(pDX, IDC_AXISK2S, m_AxisK2);
	DDX_Control(pDX, IDC_AXISHS, m_AxisH);
	DDX_Control(pDX, IDC_AXISHKES, m_AxisHKE);
	DDX_Control(pDX, IDC_AXISH2S, m_AxisH2);
	DDX_Control(pDX, IDC_DATASETLIST, m_DataSetList);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDataDlg, CFormView)
	//{{AFX_MSG_MAP(CDataDlg)
	ON_LBN_SELCHANGE(IDC_DATASETLIST, OnSelChangeList)
	ON_BN_CLICKED(IDC_INSERT, OnInsert)
	ON_BN_CLICKED(IDC_REMOVE, OnRemove)
	ON_BN_CLICKED(IDC_COLOR, OnColor)
	ON_EN_CHANGE(IDC_TILT, OnChangeTilt)
	ON_EN_CHANGE(IDC_SCALE, OnChangeScale)
	ON_EN_CHANGE(IDC_AXISH, OnChangeAxisH)
	ON_EN_CHANGE(IDC_AXISK, OnChangeAxisK)
	ON_EN_CHANGE(IDC_AXISHKE, OnChangeAxisHKE)
	ON_EN_CHANGE(IDC_AXISH2, OnChangeAxisH2)
	ON_EN_CHANGE(IDC_AXISK2, OnChangeAxisK2)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDataDlg diagnostics

#ifdef _DEBUG
void CDataDlg::AssertValid() const
{
	CFormView::AssertValid();
}

void CDataDlg::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CDataDlg message handlers

void CDataDlg::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();

  // -boc make a class derived from CSpinButtonCtrl and subclass the spinbuttons
  m_Tilt.SetRange(0, 3599);
	m_Scale.SetRange(0, 9999);
	m_AxisH.SetRange(-999, 999);
	m_AxisK.SetRange(-999, 999);
	m_AxisHKE.SetRange(0, 999);
	m_AxisK2.SetRange(-999, 999);
	m_AxisH2.SetRange(-999, 999);

  ModifyStyle(WS_BORDER, 0);
  ModifyStyleEx(WS_EX_CLIENTEDGE, 0);

  UpdateWindow();
  ResizeParentToFit();

  unInitialized = false;
}

void CDataDlg::OnSelChangeList() 
{
  unInitialized = true;
  // update controls...
  int sel = m_DataSetList.GetCurSel();
  if (sel == LB_ERR || sel == 0)
  {
    GetDlgItem(IDC_SCALE)->EnableWindow(FALSE);
    m_Scale.EnableWindow(FALSE);
    GetDlgItem(IDC_TILT)->EnableWindow(FALSE);
    m_Tilt.EnableWindow(FALSE);
  
    GetDlgItem(IDC_AXISH)->EnableWindow(FALSE);
    m_AxisH.EnableWindow(FALSE);
    GetDlgItem(IDC_AXISK)->EnableWindow(FALSE);
    m_AxisK.EnableWindow(FALSE);
  
    GetDlgItem(IDC_AXISHKE)->EnableWindow(FALSE);
    m_AxisHKE.EnableWindow(FALSE);
    GetDlgItem(IDC_AXISH2)->EnableWindow(FALSE);
    m_AxisH2.EnableWindow(FALSE);
    GetDlgItem(IDC_AXISK2)->EnableWindow(FALSE);
    m_AxisK2.EnableWindow(FALSE);
  
    if (sel == LB_ERR)
    {
      GetDlgItem(IDC_REMOVE)->EnableWindow(FALSE);
      return;
    }
  }
  if (sel >= ((CTrice2Doc *)GetDocument())->DHke.GetSize())return;

  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  Hke *hke = (Hke *)d->DHke[sel];
  
  m_Scale.SetPos(hke->scaling);
  m_Tilt.SetPos(hke->tilt);
  
  m_AxisH.SetPos(hke->axisH);
  m_AxisK.SetPos(hke->axisK);
  
  m_AxisHKE.SetPos(hke->axisHke);
  m_AxisH2.SetPos(hke->axisH2);
  m_AxisK2.SetPos(hke->axisK2);

  CWnd *w = GetDlgItem(IDC_COLORDISP);
  if (w == NULL)return;
  CDC *dc = w->GetDC();
  if (dc == NULL)return;
  dc->FillSolidRect(0, 0, 22, 21, hke->color);	

  if (sel != 0)
  {
    GetDlgItem(IDC_SCALE)->EnableWindow();
    m_Scale.EnableWindow();
    GetDlgItem(IDC_TILT)->EnableWindow();
    m_Tilt.EnableWindow();
  
    GetDlgItem(IDC_AXISH)->EnableWindow();
    m_AxisH.EnableWindow();
    GetDlgItem(IDC_AXISK)->EnableWindow();
    m_AxisK.EnableWindow();
  
    GetDlgItem(IDC_AXISHKE)->EnableWindow();
    m_AxisHKE.EnableWindow();
    GetDlgItem(IDC_AXISH2)->EnableWindow();
    m_AxisH2.EnableWindow();
    GetDlgItem(IDC_AXISK2)->EnableWindow();
    m_AxisK2.EnableWindow();
  }

  GetDlgItem(IDC_COLOR)->EnableWindow();
  GetDlgItem(IDC_REMOVE)->EnableWindow();

  unInitialized = false;
  UpdateWindow();
}

void CDataDlg::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
  if (pSender == this)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();

  // clear list
  while (m_DataSetList.GetCount() > 0)
    m_DataSetList.DeleteString(0);
  // fill in updated strings
  if (d->DHke.GetSize() > 0)
  {
    for (int i = 0; i < d->DHke.GetSize(); i++)
    {
      m_DataSetList.InsertString(-1, d->DHke[i]->getName());
    }
  }
  // fill in rest of members...
  OnSelChangeList();
}

void CDataDlg::OnInsert() 
{
	// insert data set...
  OPENFILENAME file;
  static char filter[] = 
  {
    "Eld Diffraction files (*.hke)\0*.HKE\0"
    "All files (*.*)\0*.*\0"
  };

  static CHAR filename[_MAX_PATH];
  static CHAR filenameOnly[_MAX_FNAME];

  file.hInstance = NULL;
  file.lpstrCustomFilter = NULL; 
  file.nFilterIndex = NULL;
  file.nMaxFileTitle = _MAX_FNAME;
  file.nFileOffset = NULL;
  file.nFileExtension = NULL;
  file.lpstrDefExt = NULL;
  file.lCustData = NULL;
  file.lpfnHook = NULL;
  file.lpTemplateName = NULL;

  file.lStructSize = sizeof(OPENFILENAME);
  file.hwndOwner = m_hWnd;
  file.lpstrFilter = filter;
  file.nMaxCustFilter = NULL;
  file.nFilterIndex = 1;

  file.lpstrFile = filename;
  file.lpstrFileTitle = filenameOnly;
  file.nMaxFile = _MAX_PATH;
  file.lpstrInitialDir = NULL;
  file.lpstrTitle = "Select file to insert";
  // -boc add multiple file selection, if first film already added...
  file.Flags = OFN_EXPLORER;
  
  if (GetOpenFileName(&file))
  {
    Hke *hke = new Hke();
    if (readHKE(file.lpstrFile, hke) == 0) 
    {
      MessageBox("File format error");
      return;
    }
    hke->setName(file.lpstrFileTitle);
    ((CTrice2Doc *)GetDocument())->DHke.Add(hke);
  }

  GetDocument()->UpdateAllViews(NULL);
}

void CDataDlg::OnRemove() 
{
	int sel = m_DataSetList.GetCurSel();
  if (sel == LB_ERR)return;
  
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  if (d->DHke.GetSize() < sel)return;

  delete (Hke *)d->DHke[sel];
  d->DHke.RemoveAt(sel);

  GetDocument()->UpdateAllViews(NULL);
}

void CDataDlg::OnColor() 
{
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
	int sel = m_DataSetList.GetCurSel();
  
  if (sel == LB_ERR)return;

  // iterate to sel
  Hke *hke = (Hke *)d->DHke[sel];
  
  COLORREF bla[16];

  CHOOSECOLOR clr;
  clr.hwndOwner = NULL;
  clr.hInstance = NULL;
  clr.rgbResult = hke->color;
  clr.lpCustColors = bla;
  clr.Flags = CC_FULLOPEN | CC_RGBINIT;
  clr.lCustData = NULL;
  clr.lpfnHook = NULL;
  clr.lpTemplateName = "Choose color\0";
  clr.lStructSize = sizeof(clr);

  ChooseColor(&clr);

  hke->color = clr.rgbResult;
  
  GetDocument()->UpdateAllViews(this);
  OnDraw(GetDC());
}

void CDataDlg::OnDraw(CDC* pDC) 
{
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  int sel = m_DataSetList.GetCurSel();
  
  if (sel == LB_ERR)return;
  // iterate to sel
  Hke *hke = (Hke *)d->DHke[sel];
  
  CWnd *w = GetDlgItem(IDC_COLORDISP);
  if (w == NULL)return;
  CDC *dc = w->GetDC();
  if (dc == NULL)return;
  dc->FillSolidRect(0, 0, 22, 21, hke->color);	
}

void CDataDlg::OnChangeTilt() 
{
  if (unInitialized)return;

  int sel = m_DataSetList.GetCurSel();
  if (sel == LB_ERR)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  if (d->DHke.GetSize() <= sel)return;

  Hke *hke = (Hke *)d->DHke[sel];
    
  hke->tilt = m_Tilt.GetPos(); 

  d->UpdateAllViews(this);
}

void CDataDlg::OnChangeScale() 
{
  if (unInitialized)return;

  int sel = m_DataSetList.GetCurSel();
  if (sel == LB_ERR)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  if (d->DHke.GetSize() <= sel)return;

  Hke *hke = (Hke *)d->DHke[sel];
  
  hke->scaling = m_Scale.GetPos(); 

  d->UpdateAllViews(this);
}

void CDataDlg::OnChangeAxisH() 
{
  if (unInitialized)return;

  int sel = m_DataSetList.GetCurSel();
  if (sel == LB_ERR)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  if (d->DHke.GetSize() < sel)return;

  Hke *hke = (Hke *)d->DHke[sel];
  
  hke->axisH = m_AxisH.GetPos(); 

  // make OnDrawGL recalculate these
  hke->compRotate = 0;
  hke->compScale = 0;

  d->UpdateAllViews(this);
}

void CDataDlg::OnChangeAxisK() 
{
  if (unInitialized)return;

  int sel = m_DataSetList.GetCurSel();
  if (sel == LB_ERR)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  if (d->DHke.GetSize() < sel)return;

  Hke *hke = (Hke *)d->DHke[sel];
  
  hke->axisK = m_AxisK.GetPos(); 

  // make OnDrawGL recalculate these
  hke->compRotate = 0;
  hke->compScale = 0;

  d->UpdateAllViews(this);
}

void CDataDlg::OnChangeAxisHKE() 
{
  if (unInitialized)return;

  int sel = m_DataSetList.GetCurSel();
  if (sel == LB_ERR)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  if (d->DHke.GetSize() < sel)return;

  Hke *hke = (Hke *)d->DHke[sel];
  
  hke->axisHke = m_AxisHKE.GetPos(); 
   
  // make OnDrawGL recalculate these
  hke->compRotate = 0;
  hke->compScale = 0;

  d->UpdateAllViews(this);
}

void CDataDlg::OnChangeAxisH2() 
{
  if (unInitialized)return;

  int sel = m_DataSetList.GetCurSel();
  if (sel == LB_ERR)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  if (d->DHke.GetSize() < sel)return;

  Hke *hke = (Hke *)d->DHke[sel];
  
  hke->axisH2 = m_AxisH2.GetPos(); 
   
  // make OnDrawGL recalculate these
  hke->compRotate = 0;
  hke->compScale = 0;

  d->UpdateAllViews(this);
}

void CDataDlg::OnChangeAxisK2() 
{
  if (unInitialized)return;

  int sel = m_DataSetList.GetCurSel();
  if (sel == LB_ERR)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  if (d->DHke.GetSize() < sel)return;

  Hke *hke = (Hke *)d->DHke[sel];
  
  hke->axisK2 = m_AxisK2.GetPos(); 
   
  // make OnDrawGL recalculate these
  hke->compRotate = 0;
  hke->compScale = 0;

  d->UpdateAllViews(this);
}
