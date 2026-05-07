#if !defined(AFX_CALCDLG_H__88930220_5F81_11D0_9C86_0020AF907373__INCLUDED_)
#define AFX_CALCDLG_H__88930220_5F81_11D0_9C86_0020AF907373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CalcDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CCalcDlg form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

UINT CalcThread(LPVOID pParam);

class CCalcDlg : public CFormView
{
protected:
	CCalcDlg();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CCalcDlg)

// Form Data
public:
	//{{AFX_DATA(CCalcDlg)
	enum { IDD = IDD_CALCDLG };
	CButton	Calc;
	CButton	Advanced;
	CSpinButtonCtrl	MinLengthVector;
	CButton	Average;
	CStatic	v3z;
	CStatic	v3y;
	CStatic	v3x;
	CStatic	v2z;
	CStatic	v2y;
	CStatic	v2x;
	CStatic	v1z;
	CStatic	v1y;
	CStatic	v1x;
	CStatic	gammaStar;
	CStatic	gamma;
	CStatic	cStarPix;
	CStatic	cStarA;
	CStatic	cA;
	CStatic	beta;
	CStatic	betaStar;
	CStatic	bStarPix;
	CStatic	bStarA;
	CStatic	bA;
	CStatic	alphaStar;
	CStatic	alpha;
	CStatic	aStarPix;
	CStatic	aStarA;
	CStatic	aA;
	CSpinButtonCtrl	LengthDev;
	CSpinButtonCtrl	AngleDev;
	CSpinButtonCtrl	Iterations;
	CButton	ShowUnitCell;
	CButton	FillSpace;
	CButton	DisplayAsBox;
	//}}AFX_DATA

// Attributes
protected:
  void DrawInv(int x, int y, CDC *dc);
  bool advanced;
  bool calculating;
  friend UINT CalcThread(LPVOID pParam);
  CWinThread *calcThread;

public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCalcDlg)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnDraw(CDC* pDC);
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	//}}AFX_VIRTUAL

// Implementation
protected:
  bool unInitialized;

  void ClearList();
  void PurgeList();
  void RunList();
  void SortList();
  void UpdateListItem(int nr);

  void DisplayList();
  void EmptyDisplay();

	virtual ~CCalcDlg();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CCalcDlg)
	afx_msg void OnCalc();
	afx_msg void OnChangeIterations();
	afx_msg void OnChangeAngleDev();
	afx_msg void OnChangeLengthDev();
	afx_msg void OnAverage();
	afx_msg void OnShowUnitCell();
	afx_msg void OnChangeMinLength();
	afx_msg void OnAdvanced();
	afx_msg void OnDel1();
	afx_msg void OnDel2();
	afx_msg void OnDel3();
	afx_msg void OnSwitch12();
	afx_msg void OnSwitch23();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CALCDLG_H__88930220_5F81_11D0_9C86_0020AF907373__INCLUDED_)
