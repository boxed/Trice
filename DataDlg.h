#if !defined(AFX_DATADLG_H__C26442B8_3111_11D0_9C86_0020AF907373__INCLUDED_)
#define AFX_DATADLG_H__C26442B8_3111_11D0_9C86_0020AF907373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DataDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDataDlg form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CDataDlg : public CFormView
{
protected:
	CDataDlg();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CDataDlg)

// Form Data
public:
	//{{AFX_DATA(CDataDlg)
	enum { IDD = IDD_DATADLG };
	CSpinButtonCtrl	m_Tilt;
	CSpinButtonCtrl	m_Scale;
	CSpinButtonCtrl	m_AxisH;
	CSpinButtonCtrl	m_AxisK;
	CSpinButtonCtrl	m_AxisHKE;
	CSpinButtonCtrl	m_AxisK2;
	CSpinButtonCtrl	m_AxisH2;
	CListBox	m_DataSetList;
	//}}AFX_DATA

// Attributes
protected:
  bool unInitialized;
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDataDlg)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	virtual void OnDraw(CDC* pDC);
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CDataDlg();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CDataDlg)
	afx_msg void OnSelChangeList();
	afx_msg void OnInsert();
	afx_msg void OnRemove();
	afx_msg void OnColor();
	afx_msg void OnChangeTilt();
	afx_msg void OnChangeScale();
	afx_msg void OnChangeAxisH();
	afx_msg void OnChangeAxisK();
	afx_msg void OnChangeAxisHKE();
	afx_msg void OnChangeAxisH2();
	afx_msg void OnChangeAxisK2();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DATADLG_H__C26442B8_3111_11D0_9C86_0020AF907373__INCLUDED_)
