// Trice2Doc.h : interface of the CTrice2Doc class
//
/////////////////////////////////////////////////////////////////////////////

#include "hke.h"
#include "matrix.h"

#if !defined(AFX_TRICE2DOC_H__29A6E314_2F4B_11D0_9C86_20384BC10000__INCLUDED_)
#define AFX_TRICE2DOC_H__29A6E314_2F4B_11D0_9C86_20384BC10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CTrice2Doc : public CDocument
{
protected: // create from serialization only
	CTrice2Doc();
	DECLARE_DYNCREATE(CTrice2Doc)

// Attributes
public:
  /*coding convention: 
	D = dataDlg
	V = viewDlg
	M = measureDlg
	C = calculateDlg*/

  int 
    VRotateDeg,
    VRotateX,
    VRotateY,
    VRotateZ,
    VRotateShow,
    VZoom,
    VAnimate, // !save
    VAnimateSpeed,
    VShowA,
    VShowASize,
    VShowX,
    VShowXSize,
    VShowY,
    VShowYSize,
    VShowZ,
    VShowZSize;
  COLORREF 
    VBgColor;
  CArray<Hke*, Hke*> DHke;
  //CObList DHke; // name of film = DHke->name
  Vector
    MVertex1,
    MVertex2,
    MVertex3;
  int 
    MShow;
  int
    CShow,
    CAsBox,
    CFillSpace, // -boc implement in saving...
    CIterations, // -boc implement in saving...
    CAngleDev, // -boc implement in saving...
    CLengthDev, // -boc implement in saving...
    CAverage, // -boc implement in saving...
    CMinLengthVector; // -boc implement in saving...
  CArray<Vector*, Vector*> CVectorList; // -boc implement in saving...

// Operations
public:
  Hke *GetNrHke(int nr);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTrice2Doc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CTrice2Doc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CTrice2Doc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TRICE2DOC_H__29A6E314_2F4B_11D0_9C86_20384BC10000__INCLUDED_)
