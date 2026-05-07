// Trice2View.h : interface of the CTrice2View class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_TRICE2VIEW_H__29A6E316_2F4B_11D0_9C86_20384BC10000__INCLUDED_)
#define AFX_TRICE2VIEW_H__29A6E316_2F4B_11D0_9C86_20384BC10000__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "GLEnabledView.h"

class CTrice2View : public CGLEnabledView
{
protected: // create from serialization only
	CTrice2View();
	DECLARE_DYNCREATE(CTrice2View)

// Attributes
public:
	CTrice2Doc* GetDocument();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTrice2View)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CTrice2View();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
  void OnView(CDocTemplate *docTemp);
  int timerRunning;

  void OnDrawGL(void);
  void OnDrawGL(bool select, CPoint *point);
  
// Generated message map functions
protected:
	//{{AFX_MSG(CTrice2View)
	afx_msg void OnViewDataDlg();
	afx_msg void OnViewViewDlg();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnViewCalcDlg();
	afx_msg void OnViewMeasureDlg();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in Trice2View.cpp
inline CTrice2Doc* CTrice2View::GetDocument()
   { return (CTrice2Doc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TRICE2VIEW_H__29A6E316_2F4B_11D0_9C86_20384BC10000__INCLUDED_)
