// CalcDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Trice2.h"
#include "matrix.h"
#include "CalcDlg.h"
#include "Trice2Doc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const double degToRad = 180/3.14159265358979323846;
const double radToDeg = 3.14159265358979323846/180;

inline double volume(Vector &v1, Vector &v2, Vector &v3)
{
  return v3.dot(v1.cross(v2));
}

inline double squarevolume(Vector &v1, Vector &v2, Vector &v3)
{
  return v1.length()*v2.length()*v3.length();
}

inline double abs(const double bla)
{
  if (bla < 0)return -bla;
  return bla;
}

inline double angle(Vector &v1, Vector &v2)
{
  return degToRad*acos(v1.dot(v2)/(v1.length()*v2.length()));
}

inline double compAngle(Vector &v1, Vector &v2)
{
  double ang = abs(angle(v1, v2));
  if (ang > 90)ang-=180;
  return abs(ang);
}

extern CTrice2App theApp;

/////////////////////////////////////////////////////////////////////////////
// CCalcDlg

IMPLEMENT_DYNCREATE(CCalcDlg, CFormView)

CCalcDlg::CCalcDlg()
: CFormView(CCalcDlg::IDD)
{
  //{{AFX_DATA_INIT(CCalcDlg)
	//}}AFX_DATA_INIT
  
  unInitialized = true;
  calculating = false;
}

CCalcDlg::~CCalcDlg()
{
}

void CCalcDlg::DoDataExchange(CDataExchange* pDX)
{
  CFormView::DoDataExchange(pDX);
  //{{AFX_DATA_MAP(CCalcDlg)
	DDX_Control(pDX, IDC_CALC, Calc);
	DDX_Control(pDX, IDC_ADVANCED, Advanced);
	DDX_Control(pDX, IDC_MINLENGTHS, MinLengthVector);
	DDX_Control(pDX, IDC_AVERAGE, Average);
  DDX_Control(pDX, IDC_V3Z, v3z);
  DDX_Control(pDX, IDC_V3Y, v3y);
  DDX_Control(pDX, IDC_V3X, v3x);
  DDX_Control(pDX, IDC_V2Z, v2z);
  DDX_Control(pDX, IDC_V2Y, v2y);
  DDX_Control(pDX, IDC_V2X, v2x);
  DDX_Control(pDX, IDC_V1Z, v1z);
  DDX_Control(pDX, IDC_V1Y, v1y);
  DDX_Control(pDX, IDC_V1X, v1x);
  DDX_Control(pDX, IDC_GAMMA_S, gammaStar);
  DDX_Control(pDX, IDC_GAMMA, gamma);
  DDX_Control(pDX, IDC_C_S_PIX, cStarPix);
  DDX_Control(pDX, IDC_C_S_A, cStarA);
  DDX_Control(pDX, IDC_C_A, cA);
  DDX_Control(pDX, IDC_BETA, beta);
  DDX_Control(pDX, IDC_BETA_S, betaStar);
  DDX_Control(pDX, IDC_B_S_PIX, bStarPix);
  DDX_Control(pDX, IDC_B_S_A, bStarA);
  DDX_Control(pDX, IDC_B_A, bA);
  DDX_Control(pDX, IDC_ALPHA_S, alphaStar);
  DDX_Control(pDX, IDC_ALPHA, alpha);
  DDX_Control(pDX, IDC_A_S_PIX, aStarPix);
  DDX_Control(pDX, IDC_A_S_A, aStarA);
  DDX_Control(pDX, IDC_A_A, aA);
  DDX_Control(pDX, IDC_LENGHTDEVS, LengthDev);
  DDX_Control(pDX, IDC_ANGLEDEVS, AngleDev);
  DDX_Control(pDX, IDC_ITERATIONSS, Iterations);
  DDX_Control(pDX, IDC_SHOWUNITCELL, ShowUnitCell);
  DDX_Control(pDX, IDC_FILLSPACE, FillSpace);
  DDX_Control(pDX, IDC_DISPBOX, DisplayAsBox);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCalcDlg, CFormView)
//{{AFX_MSG_MAP(CCalcDlg)
ON_BN_CLICKED(IDC_CALC, OnCalc)
ON_EN_CHANGE(IDC_ITERATIONS, OnChangeIterations)
ON_EN_CHANGE(IDC_ANGLEDEV, OnChangeAngleDev)
ON_EN_CHANGE(IDC_LENGTHDEV, OnChangeLengthDev)
	ON_BN_CLICKED(IDC_AVERAGE, OnAverage)
	ON_BN_CLICKED(IDC_SHOWUNITCELL, OnShowUnitCell)
	ON_EN_CHANGE(IDC_MINLENGTH, OnChangeMinLength)
	ON_BN_CLICKED(IDC_ADVANCED, OnAdvanced)
	ON_BN_CLICKED(IDC_DEL1, OnDel1)
	ON_BN_CLICKED(IDC_DEL2, OnDel2)
	ON_BN_CLICKED(IDC_DEL3, OnDel3)
	ON_BN_CLICKED(IDC_SWITCH12, OnSwitch12)
	ON_BN_CLICKED(IDC_SWITCH23, OnSwitch23)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCalcDlg diagnostics

#ifdef _DEBUG
void CCalcDlg::AssertValid() const
{
  CFormView::AssertValid();
}

void CCalcDlg::Dump(CDumpContext& dc) const
{
  CFormView::Dump(dc);
}
#endif //_DEBUG

void CCalcDlg::DrawInv(int x, int y, CDC *dc)
{
  COLORREF color = dc->GetTextColor();
  
  dc->SetPixel(x, y+2, color);
  dc->SetPixel(x+1, y+2, color);
  dc->SetPixel(x+3, y+1, color);
  
  dc->MoveTo(x+4, y);
  dc->SelectObject(CPen(PS_SOLID, 1, color));
  dc->LineTo(x+4, y+4);
}

/////////////////////////////////////////////////////////////////////////////
// CCalcDlg message handlers

void CCalcDlg::OnInitialUpdate() 
{
  CFormView::OnInitialUpdate();
  
  ModifyStyle(WS_BORDER, 0);
  ModifyStyleEx(WS_EX_CLIENTEDGE, 0);
  SetWindowText("Calculate cell edge");
  
  UpdateWindow();
  SetScrollSizes(MM_TEXT, CSize(405, 203));
  ResizeParentToFit(true);
  
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  DisplayAsBox.SetCheck(d->CAsBox);
  
  Iterations.SetRange(1, 999);
  Iterations.SetPos(d->CIterations);
  
  AngleDev.SetRange(1, 359);
  AngleDev.SetPos(d->CAngleDev);
  
  LengthDev.SetRange(0, 999);
  LengthDev.SetPos(d->CLengthDev);

  Average.SetCheck(d->CAverage);

  ShowUnitCell.SetCheck(d->CShow);

  MinLengthVector.SetRange(0, 999);
  MinLengthVector.SetPos(d->CMinLengthVector);
  
  advanced = false;

  unInitialized = false;
}

void CCalcDlg::OnDraw(CDC* dc) 
{
  DrawInv(123, 84, dc);
  DrawInv(258, 84, dc);
  DrawInv(393, 84, dc);
}

void CCalcDlg::OnChangeAngleDev() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  d->CAngleDev = AngleDev.GetPos();
}

void CCalcDlg::OnChangeLengthDev() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  d->CLengthDev = LengthDev.GetPos();
}

void CCalcDlg::OnChangeIterations() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  d->CIterations = Iterations.GetPos();
}

void CCalcDlg::OnAverage() 
{
  if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  d->CAverage = Average.GetCheck();
}

void CCalcDlg::OnShowUnitCell() 
{
	if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  d->CShow = ShowUnitCell.GetCheck();

  d->UpdateAllViews(this);
}

void CCalcDlg::OnChangeMinLength() 
{
	if (unInitialized)return;
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  d->CMinLengthVector = MinLengthVector.GetPos();
}

void CCalcDlg::OnDel1() 
{
	// -boc delete or move to the bottom?
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  if (d->CVectorList.GetSize() < 1)return;
  UpdateListItem(0);
  DisplayList();
}

void CCalcDlg::OnDel2() 
{
	CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  if (d->CVectorList.GetSize() < 2)return;
  UpdateListItem(1);
  DisplayList();
}

void CCalcDlg::OnDel3() 
{
	CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  if (d->CVectorList.GetSize() < 3)return;
  UpdateListItem(2);
  DisplayList();
}

void CCalcDlg::OnSwitch12() 
{
	CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  Vector *tmp = d->CVectorList[0];
  d->CVectorList[0] = d->CVectorList[1];
  d->CVectorList[1] = tmp;
  DisplayList();
}

void CCalcDlg::OnSwitch23() 
{
	CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  Vector *tmp = d->CVectorList[1];
  d->CVectorList[1] = d->CVectorList[2];
  d->CVectorList[2] = tmp;
  DisplayList();
}

void CCalcDlg::OnAdvanced() 
{
  if (unInitialized)return;

  if (!advanced)
  {
    // set to advanced
    SetScrollSizes(MM_TEXT, CSize(585, 203));
    ResizeParentToFit(false);
    Advanced.SetWindowText("<< Simple");
    advanced = true;
  }
  else
  {
    SetScrollSizes(MM_TEXT, CSize(405, 203));
    ResizeParentToFit(true);
    Advanced.SetWindowText("Advanced >>");
    advanced = false;
  }
}

void CCalcDlg::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint) 
{
  return;
}

void CCalcDlg::ClearList()
{
  // 1) remove vectors that are smaller than MinLengthVector.GetPos()
  // 2) remove vectors that are larger than 0xFFFFFFFFFF
  // 3) remove duplicates
  // 4) remove vectors that are simply multiples of shorter vectors
  
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  
  double angleDeviation = d->CAngleDev;
  double lengthDeviation = double(d->CLengthDev)/100;
  double minLength = double(MinLengthVector.GetPos());
  double maxLength = 100000; // -boc
  
  int size = d->CVectorList.GetSize();
  int shortest, longest;
  double shortestLength, longestLength;
  double iLength, jLength;
  for (int i = 0; i < size; i++)
  {
    for (int j = 0; j < size; j++)
    {
      // we don't want to check a vector against itself
      if (d->CVectorList[i] == d->CVectorList[j])continue;
      // check if any of the vectors are deleted
      if (d->CVectorList[i] == NULL || d->CVectorList[j] == NULL)continue;
      
      iLength = d->CVectorList[i]->length();
      jLength = d->CVectorList[j]->length();
      // 1) remove vectors that are smaller than MinLengthVector.GetPos()
      if (iLength < minLength)
      {
        delete d->CVectorList.GetAt(i);
        d->CVectorList.SetAt(i, NULL);
        continue;
      }
      if (jLength < minLength)
      {
        delete d->CVectorList.GetAt(j);
        d->CVectorList.SetAt(j, NULL);
        continue;
      }
      // 2) remove vectors that are larger than 0xFFFFFFFFFF
      if (iLength > maxLength)
      {
        delete d->CVectorList.GetAt(i);
        d->CVectorList.SetAt(i, NULL);
        continue;
      }
      if (jLength > maxLength)
      {
        delete d->CVectorList.GetAt(j);
        d->CVectorList.SetAt(j, NULL);
        continue;
      }
  
      // start the real calculating
      if (iLength < jLength)
      {
        shortest = i;
        longest = j;
      }
      else
      {
        shortest = j;
        longest = i;
      }
      
      shortestLength = d->CVectorList[shortest]->length();
      longestLength = d->CVectorList[longest]->length();
      
      if (compAngle(*d->CVectorList[i], *d->CVectorList[j]) < angleDeviation)
      {
        if (abs(shortestLength - longestLength) < shortestLength*lengthDeviation)
        {
          // 3) remove duplicates
          if (Average.GetCheck())
          {
            // avarage
            *d->CVectorList.GetAt(i) = *d->CVectorList.GetAt(i) + *d->CVectorList.GetAt(j);
            *d->CVectorList.GetAt(i) *= 0.5;

            delete d->CVectorList.GetAt(j);
            d->CVectorList.SetAt(j, NULL);
          }
          else
          {
            delete d->CVectorList.GetAt(i); // we don't want to remove the longest vector, since these two vectors are the same. Deleting random vector (ie. always d->CVectorList.GetAt(i))
            d->CVectorList.SetAt(i, NULL);
          }
        }
        else
        {
          // 4) remove vectors that are simply multiples of shorter vectors
          // duplicate, remove longest
          delete d->CVectorList.GetAt(longest);
          d->CVectorList.SetAt(longest, NULL);
        }
      }
    }
  }
  
  // remove NULL pointers
  for (i = 0; i < d->CVectorList.GetSize(); i++)
  {
    if (d->CVectorList[i] == NULL)
    {
      d->CVectorList.RemoveAt(i);
      i--;
    }
  }
}

void CCalcDlg::PurgeList()
{
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  int size = d->CVectorList.GetSize();
  for (int i = 0; i < size; i++)
  {
    if (d->CVectorList[i] == NULL)continue;
    delete d->CVectorList[i];
    d->CVectorList[i] = NULL;
  }
}

UINT CalcThread(LPVOID pParam)
{
  // 1) make a list with all a and b vectors
  // 2) run it through ClearList() and RunList() d->CIterations times
  // 3) run list through SortList()
  // 4) display the data in the dialog

  CCalcDlg *dlg = (CCalcDlg*)pParam;
  HWND hwnd = dlg->GetSafeHwnd();
  dlg->BeginWaitCursor();
  dlg->calculating = true;

  CTrice2Doc *d = (CTrice2Doc *)dlg->GetDocument();
  
  // 1) make a list with all a and b vectors
  CArray<Vector*, Vector*> *list = &d->CVectorList;
  if (list->GetSize() > 0)dlg->PurgeList();
  list->SetSize(d->DHke.GetSize()*2+128);
  
  Hke *hke = NULL;
  Matrix m;
  for (int i = 0; i < d->DHke.GetSize(); i++)
  {
    m.I();
    
    hke = (Hke*)d->DHke[i];
    
    // calculate xyz coordinates of the points
    
    // order: compRotate, compScale, rotation, scaling
    if (hke->compRotate != 0)m.rotate(-(hke->compRotate), Vector(0, 0, 1));
    if (hke->compScale != 0)m = m*hke->compScale;
    m.rotate(hke->tilt/10, Vector(hke->a1, hke->a2, 0));
    m = m*(hke->scaling/1000);
    
    Vector *a = new Vector(hke->a1, hke->a2, 0);
    Vector *b = new Vector(hke->b1, hke->b2, 0);
    
    *a = m*(*a);
    *b = m*(*b);
    
    list->Add(a);
    list->Add(b);
  }
  
  // 2) run it through ClearList() and RunList() d->CIterations times
  for (i = 0; i < d->CIterations; i++)
  {
    dlg->ClearList(); 
    dlg->RunList();
  }

  dlg->ClearList();
  
  // 3) run list through SortList()
  dlg->SortList();
  
  // 4) display the data in the dialog
  dlg->DisplayList();

  dlg->EndWaitCursor();
  dlg->calculating = false;
  EnableWindow(GetDlgItem(hwnd, IDC_CALC), true);

  return 0;
}

void CCalcDlg::OnCalc() 
{
  // start the calculating thread...
  Calc.EnableWindow(false);

  EmptyDisplay();

  calcThread = AfxBeginThread(&CalcThread, (void*)this, THREAD_PRIORITY_ABOVE_NORMAL);
}

void CCalcDlg::RunList()
{
  // check all combinations to see if we can make a shorter vector
  
  // temp = i;
  // add and subtract j from temp until the shortest distance is found
  // add this vector to list
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  Vector tmp;
  double oldLength = 99999999;
  
  int listSize = d->CVectorList.GetSize();
  for (int i = 0; i < listSize; i++)
  {
    for (int j = 0; j < listSize; j++)
    {
      if (i == j)continue;
      bool adding = true;
      tmp = *d->CVectorList[i];
      while(1)
      {
        oldLength = tmp.length();
        if (adding)
        {
          tmp = tmp + *d->CVectorList[j];
          if (tmp.length() > oldLength)
            adding = false;
        }
        else
        {
          tmp = tmp - *d->CVectorList[j];
          if (tmp.length() > oldLength)
          {
            tmp = tmp + *d->CVectorList[j];
            d->CVectorList.Add(new Vector(tmp));
            break;
          }
        }
      }
    }
  }
}

// qsort stuff
int compare(const void *arg1, const void *arg2)
{
  double 
    l1 = (*(Vector**)arg1)->length(),
    l2 = (*(Vector**)arg2)->length();
  if (l1 == l2)return 0;
  return l1 > l2;
}

void CCalcDlg::SortList()
{
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();

  // -boc why the hell do I need to use, qsort, my algorithm and then on top of that still switch the three vectors?
  Vector **l = d->CVectorList.GetData();
  qsort((void*)l, (size_t)d->CVectorList.GetSize(), sizeof(Vector*), compare);
  
  int size = d->CVectorList.GetSize();
  int i1 = 0, i2 = 1, i3 = 2;
  double 
    len1 = d->CVectorList[i1]->length(),
    len2 = d->CVectorList[i2]->length(),
    len3 = d->CVectorList[i3]->length(),
    curLen;
  
  for (int i = 0; i < size; i++)
  {
    curLen = d->CVectorList[i]->length();
    if (curLen < len3)
    {
      len1 = d->CVectorList[i1]->length();
      len2 = d->CVectorList[i1]->length();
      len3 = d->CVectorList[i1]->length();

      if (curLen < len2)
      {
        if (curLen < len1)
        {
          if (i == i1)continue;
          i3 = i2;
          i2 = i1;
          i1 = i;
          
          continue;
        }
        // move l[i] to position 1, set len2, len3
        if (i == i2)continue;
        i3 = i2;
        i2 = i;
        continue;
      }
      // move l[i] to position 2, set len3
      if (i == i3)continue;
      i3 = i;
      continue;
    }
  }

  Vector *tmp;
  if (i1 != 0)
  {
    tmp = d->CVectorList[0];
    d->CVectorList[0] = d->CVectorList[i1];
    d->CVectorList[i1] = tmp;
  }
  if (i2 != 1)
  {
    tmp = d->CVectorList[1];
    d->CVectorList[1] = d->CVectorList[i2];
    d->CVectorList[i2] = tmp;
  }
  if (i3 != 2)
  {
    tmp = d->CVectorList[2];
    d->CVectorList[2] = d->CVectorList[i3];
    d->CVectorList[i3] = tmp;
  }

  if (d->CVectorList[1]->length() < d->CVectorList[0]->length())
    OnSwitch12();
  if (d->CVectorList[2]->length() < d->CVectorList[1]->length())
    OnSwitch23();
  if (d->CVectorList[1]->length() < d->CVectorList[0]->length())
    OnSwitch12();

  // -boc check volume
  while (volume(*d->CVectorList[0], *d->CVectorList[1], *d->CVectorList[2]) < squarevolume(*d->CVectorList[0], *d->CVectorList[1], *d->CVectorList[2])/10) // -boc 10 should be exchanged for lengthTolerance or something like that
  {
    if (d->CVectorList.GetSize() < 3)break;
    // find next shortest vector
    int index = 3;
    double bla, oldbla = d->CVectorList[index]->length();
    for (int i = 3; i < d->CVectorList.GetSize(); i++)
    {
      bla = d->CVectorList[i]->length();
      if (bla < oldbla)
      {
        index = i;
        oldbla = bla;
      }
    }

    delete d->CVectorList[2];
    d->CVectorList[2] = d->CVectorList[index];
    d->CVectorList.RemoveAt(index);
  }
}

void CCalcDlg::UpdateListItem(int nr)
{
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();
  int size = d->CVectorList.GetSize();
  int shortVec = 3;
  double 
    len = d->CVectorList[shortVec]->length(),
    curLen;
  for (int i = 4; i < size; i++)
  {
    curLen = d->CVectorList[i]->length();
    if (curLen < len)
    {
      // switch d->CVectorList[i] and d->CVectorList[nr]
      shortVec = i;

      len = d->CVectorList[shortVec]->length();
    }
  }
  
  Vector *tmp = d->CVectorList[nr];
  d->CVectorList[nr] = d->CVectorList[shortVec];
  d->CVectorList[shortVec] = tmp;

  // now shortVec and nr has changed places, so the vector we wanna delete is at [shortVec]
  delete d->CVectorList[shortVec];
  d->CVectorList.RemoveAt(shortVec);
}

void CCalcDlg::DisplayList()
{
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();

  // -boc is this really right? this is what is used in Trice1.0 but does that work?
  Hke *hke0 = d->DHke[0];
  double ratio = Vector(hke0->a1, hke0->a2, 0).length()*sin(radToDeg*hke0->gamma)*hke0->a;
  
  char buf[256];
  // -boc IMPLEMENT
  // sprintf(buf, "%2.3f", );


  // suffix S = star, P = pixels, none = Å
  
  Vector 
    aSP = *d->CVectorList[0],
    bSP = *d->CVectorList[1],
    cSP = *d->CVectorList[2],

    aS = aSP/ratio,
    bS = bSP/ratio,
    cS = cSP/ratio;

  double 
    volSP = volume(aSP, bSP, cSP),
    volS = volume(aS, bS, cS);

  Vector
    aP = bSP.cross(cSP)/volSP,
    bP = cSP.cross(aSP)/volSP,
    cP = aSP.cross(bSP)/volSP,

    a = bS.cross(cS)/volS,
    b = cS.cross(aS)/volS,
    c = aS.cross(bS)/volS;
  
  /* 
   *  v1
   */

  // reciprocal space
  sprintf(buf, "%2.3f", aSP.x);
  v1x.SetWindowText(buf);
  
  sprintf(buf, "%2.3f", aSP.y);
  v1y.SetWindowText(buf);
  
  sprintf(buf, "%2.3f", aSP.z);
  v1z.SetWindowText(buf);

  sprintf(buf, "%2.3f pix", aSP.length());
  aStarPix.SetWindowText(buf);

  sprintf(buf, "%2.3f Å", aS.length());
  aStarA.SetWindowText(buf);

  sprintf(buf, "%2.3f deg", angle(bSP, cSP));
  alphaStar.SetWindowText(buf);

  // real space
  sprintf(buf, "%2.3f Å", a.length());
  aA.SetWindowText(buf);

  sprintf(buf, "%2.3f deg", angle(b, c));
  alpha.SetWindowText(buf);

  /* 
   *  v2
   */

  // reciprocal space
  sprintf(buf, "%2.3f", bSP.x);
  v2x.SetWindowText(buf);
  
  sprintf(buf, "%2.3f", bSP.y);
  v2y.SetWindowText(buf);

  sprintf(buf, "%2.3f", bSP.z);
  v2z.SetWindowText(buf);

  sprintf(buf, "%2.3f pix", bSP.length());
  bStarPix.SetWindowText(buf);

  sprintf(buf, "%2.3f Å", bS.length());
  bStarA.SetWindowText(buf);

  sprintf(buf, "%2.3f deg", angle(aSP, cSP));
  betaStar.SetWindowText(buf);

  // real space
  sprintf(buf, "%2.3f Å", b.length());
  bA.SetWindowText(buf);

  sprintf(buf, "%2.3f deg", angle(a, c));
  beta.SetWindowText(buf);

  /* 
   *  v3
   */

  // reciprocal space
  sprintf(buf, "%2.3f", cSP.x);
  v3x.SetWindowText(buf);
  
  sprintf(buf, "%2.3f", cSP.y);
  v3y.SetWindowText(buf);
  
  sprintf(buf, "%2.3f", cSP.z);
  v3z.SetWindowText(buf);

  sprintf(buf, "%2.3f pix", cSP.length());
  cStarPix.SetWindowText(buf);

  sprintf(buf, "%2.3f Å", cS.length());
  cStarA.SetWindowText(buf);

  sprintf(buf, "%2.3f deg", angle(aSP, bSP));
  gammaStar.SetWindowText(buf);

  // real space
  sprintf(buf, "%2.3f Å", c.length());
  cA.SetWindowText(buf);

  sprintf(buf, "%2.3f deg", angle(a, b));
  gamma.SetWindowText(buf);
}

void CCalcDlg::EmptyDisplay()
{
  CTrice2Doc *d = (CTrice2Doc *)GetDocument();

  char buf[256];
  
  sprintf(buf, "0");
  v1x.SetWindowText(buf);
  v1y.SetWindowText(buf);
  v1z.SetWindowText(buf);
  v2x.SetWindowText(buf);
  v2y.SetWindowText(buf);
  v2z.SetWindowText(buf);
  v3x.SetWindowText(buf);
  v3y.SetWindowText(buf);
  v3z.SetWindowText(buf);

  sprintf(buf, "0 pix");
  aStarPix.SetWindowText(buf);
  bStarPix.SetWindowText(buf);
  cStarPix.SetWindowText(buf);

  sprintf(buf, "0 Å");
  aStarA.SetWindowText(buf);
  aA.SetWindowText(buf);
  bStarA.SetWindowText(buf);
  bA.SetWindowText(buf);
  cStarA.SetWindowText(buf);
  cA.SetWindowText(buf);

  sprintf(buf, "0 deg");
  alphaStar.SetWindowText(buf);
  alpha.SetWindowText(buf);
  betaStar.SetWindowText(buf);
  beta.SetWindowText(buf);
  gammaStar.SetWindowText(buf);
  gamma.SetWindowText(buf);
}
