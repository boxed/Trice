#if !defined(AFX_MEASUREDLG_H__88930221_5F81_11D0_9C86_0020AF907373__INCLUDED_)
#define AFX_MEASUREDLG_H__88930221_5F81_11D0_9C86_0020AF907373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MeasureDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMeasureDlg form view

#ifndef __AFXEXT_H__
#include <afxext.h>
#endif

class CMeasureDlg : public CFormView
{
protected:
	CMeasureDlg();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CMeasureDlg)

// Form Data
public:
	//{{AFX_DATA(CMeasureDlg)
	enum { IDD = IDD_MEASUREDLG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMeasureDlg)
	public:
	virtual void OnInitialUpdate();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CMeasureDlg();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	// Generated message map functions
	//{{AFX_MSG(CMeasureDlg)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MEASUREDLG_H__88930221_5F81_11D0_9C86_0020AF907373__INCLUDED_)
