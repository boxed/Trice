#if !defined(AFX_DLGCHILDFRAME_H__4CCB9481_31BB_11D0_9C86_0020AF907373__INCLUDED_)
#define AFX_DLGCHILDFRAME_H__4CCB9481_31BB_11D0_9C86_0020AF907373__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgChildFrame.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDlgChildFrame frame

class CDlgChildFrame : public CMDIChildWnd
{
	DECLARE_DYNCREATE(CDlgChildFrame)
public:
	CDlgChildFrame();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgChildFrame)
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CDlgChildFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Generated message map functions
protected:
	//{{AFX_MSG(CChildFrame)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGCHILDFRAME_H__4CCB9481_31BB_11D0_9C86_0020AF907373__INCLUDED_)
