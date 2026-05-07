// Trice2Doc.cpp : implementation of the CTrice2Doc class
//

#include "stdafx.h"
#include "Trice2.h"

#include "Trice2Doc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTrice2Doc

IMPLEMENT_DYNCREATE(CTrice2Doc, CDocument)

BEGIN_MESSAGE_MAP(CTrice2Doc, CDocument)
	//{{AFX_MSG_MAP(CTrice2Doc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTrice2Doc construction/destruction

CTrice2Doc::CTrice2Doc()
{
  VRotateDeg  = 0;
  VRotateX    = 1;
  VRotateY    = 1;
  VRotateZ    = 1;
  VRotateShow = 0;
  VZoom       = 100;
  VAnimate    = 0; // !save
  VAnimateSpeed = 1;
  VShowA      = 0;
  VShowASize  = 100;
  VShowX      = 0;
  VShowXSize  = 1;
  VShowY      = 0;
  VShowYSize  = 1;
  VShowZ      = 0;
  VShowZSize  = 1;
  MShow       = 0;
  CShow       = 0;
  CAsBox      = 1;
  CFillSpace  = 0;
  CIterations = 1;
  CAngleDev   = 5;
  CLengthDev  = 5;
  CAverage    = 1;
  CMinLengthVector = 5;

  VBgColor = 0x000000;
}

CTrice2Doc::~CTrice2Doc()
{
  for (int i = 0; i < DHke.GetSize(); i++)
  {
    if (DHke[i] != NULL)
    {
      delete DHke[i];
      DHke.SetAt(i, NULL);
    }
  }

  // clean up CVectorList
  int size = CVectorList.GetSize();
  for (i = 0; i < size; i++)
  {
    if (CVectorList[i] == NULL)continue;
    delete CVectorList[i];
    CVectorList[i] = NULL;
  }
}

BOOL CTrice2Doc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CTrice2Doc serialization

void CTrice2Doc::Serialize(CArchive& ar)
{
  /* 
  to be stored and loaded:
  view information
  each hke object, make a serialize function for them
  */

  if (ar.IsStoring())
	{
    // storing
    ar
      << CString("Trice 0.36\n");
    //** View Dialog ***

    //int degrees;
    ar << VRotateDeg;
    //int x, y, z;
    ar << VRotateX
       << VRotateY
       << VRotateZ
    
       << VRotateShow
    //int percent;
       << VZoom
       << VAnimateSpeed
    //int axyz; // bitmasked bools
       << (VShowA*8 |
         VShowX*4 |
         VShowY*2 |
         VShowZ*1)
    //int a, x, y, z; // a is in percent
       << VShowASize
       << VShowXSize
       << VShowYSize
       << VShowZSize
    //COLORREF bgcolor;
       << VBgColor;

    //*** HKE stuff ***
    ar << DHke.GetSize();

    Hke *hke = NULL;
        
    // store core data
    for (int i = 0; i < DHke.GetSize(); i++)
    {      
      hke = (Hke*)DHke[i];

      ar // string
        << CString(hke->getName());
      ar // double
        << hke->o1
        << hke->o2
        << hke->a1
        << hke->a2
        << hke->b1
        << hke->b2
        << hke->a
        << hke->b
        << hke->gamma;
      ar // COLORREF
        << hke->color;
      ar // int
        << hke->tilt
        << hke->scaling;
      
      ar 
        << hke->axisH
        << hke->axisK
        << hke->axisHke
        << hke->axisH2
        << hke->axisK2;            
      
      int size = hke->IList.GetSize();
      
      ar << size-1;
      
      Intensity *I;
      for (int i = 0; i < size; i++)
      {
        I = hke->IList[i];
        
        ar // int
          << I->h
          << I->k;
        ar // double
          << I->I;
      }
    }
	}
	else
	{
    // loading
    CString s;
    ar >> s;
    if (s != CString("Trice 0.36\n"))
    {
      AfxMessageBox("Wrong file type");
      return;
    }
    
    //** View Dialog ***

    //int degrees;
    ar >> VRotateDeg;
    //int x, y, z;
    ar >> VRotateX
       >> VRotateY
       >> VRotateZ
    
       >> VRotateShow
    //int percent;
       >> VZoom
       >> VAnimateSpeed;
    //int axyz; // bitmasked bools
    int value;
    ar >> value;
    // a
    VShowA = value & 8;
    // x
    VShowX = value & 4;
    // y
    VShowY = value & 2;
    // z
    VShowZ = value & 1;
    //int a, x, y, z; // a is in percent
    ar >> VShowASize
       >> VShowXSize
       >> VShowYSize
       >> VShowZSize;
    //COLORREF bgcolor;
    ar >> VBgColor;

    //*** HKE stuff ***
    int 
      nrI = 0,
      nrHke = 0;
    ar >> nrHke;
    Hke *hke;
    CString name;
        
    // load core data
    for (int iHke = 0; iHke != nrHke; iHke++)
    {       
      // make a new Hke...
      hke = new Hke();

      ar // string
        >> name;
      hke->setName((LPCTSTR)name);
      ar // double
        >> hke->o1
        >> hke->o2
        >> hke->a1
        >> hke->a2
        >> hke->b1
        >> hke->b2
        >> hke->a
        >> hke->b
        >> hke->gamma;
      ar // COLORREF
        >> hke->color;
      ar // int
        >> hke->tilt
        >> hke->scaling;
      ar 
        >> hke->axisH
        >> hke->axisK
        >> hke->axisHke
        >> hke->axisH2
        >> hke->axisK2;            
      
      ar >> nrI;
      for (int iI = 0; ; iI++)
      {
        int _h, _k;
        double _I;
        
        ar // int
          >> _h
          >> _k;
        ar // double
          >> _I;

        //hke->addIntensity(new Intensity(_h, _k, _I));
        hke->IList.Add(new Intensity(_h, _k, _I));
        if (iI == nrI)break;
      }
      // add to list
      DHke.Add(hke);
    }
    
    UpdateAllViews(NULL);
	}
}

/////////////////////////////////////////////////////////////////////////////
// CTrice2Doc diagnostics

#ifdef _DEBUG
void CTrice2Doc::AssertValid() const
{
	CDocument::AssertValid();
}

void CTrice2Doc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTrice2Doc commands

Hke *CTrice2Doc::GetNrHke(int nr)
{
  return (Hke *)DHke[nr];
}
