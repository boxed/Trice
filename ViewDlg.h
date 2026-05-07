#if !defined(AFX_VIEWDLG_H__C3861480_37EF_11D0_9C86_002747C10001__INCLUDED_)
#define AFX_VIEWDLG_H__C3861480_37EF_11D0_9C86_002747C10001__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ViewDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CViewDlg form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CViewDlg : public CFormView
{
protected:
	CViewDlg();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CViewDlg)

// Form Data
public:
	//{{AFX_DATA(CViewDlg)
	enum { IDD = IDD_VIEWDLG };
	CButton	m_RotateShow;
	CButton	m_ShowZ;
	CButton	m_ShowY;
	CButton	m_ShowX;
	CButton	m_ShowA;
	CButton	m_Animate;
	CSpinButtonCtrl	m_Zoom;
	CSpinButtonCtrl	m_RotateZ;
	CSpinButtonCtrl	m_RotateY;
	CSpinButtonCtrl	m_RotateX;
	CSpinButtonCtrl	m_Rotate;
	CSpinButtonCtrl	m_ShowZSize;
	CSpinButtonCtrl	m_ShowYSize;
	CSpinButtonCtrl	m_ShowXSize;
	CSpinButtonCtrl	m_ShowASize;
	CSpinButtonCtrl	m_AnimateSpeed;
	//}}AFX_DATA

// Attributes
protected:
  bool unInitialized;
public:
  COLORREF m_BgColor;

// Operations
public:
  void OnView(CDocTemplate *docTemp);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CViewDlg)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	virtual void OnDraw(CDC* pDC);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CViewDlg();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CViewDlg)
	afx_msg void OnVectorA();
	afx_msg void OnBgColor();
	afx_msg void OnAnimate();
	afx_msg void OnRotateShow();
	afx_msg void OnChangeVRotate();
	afx_msg void OnChangeVRotateX();
	afx_msg void OnChangeVRotateY();
	afx_msg void OnChangeVRotateZ();
	afx_msg void OnChangeZoom();
	afx_msg void OnChangeAnimateSpeed();
	afx_msg void OnShowA();
	afx_msg void OnShowX();
	afx_msg void OnShowY();
	afx_msg void OnShowZ();
	afx_msg void OnChangeShowASize();
	afx_msg void OnChangeShowYSize();
	afx_msg void OnChangeShowZSize();
	afx_msg void OnChangeShowXSize();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_VIEWDLG_H__C3861480_37EF_11D0_9C86_002747C10001__INCLUDED_)
