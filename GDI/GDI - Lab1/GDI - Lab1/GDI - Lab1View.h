
// GDI - Lab1View.h : interface of the CGDILab1View class
//

#pragma once


class CGDILab1View : public CView
{
protected: // create from serialization only
	CGDILab1View() noexcept;
	DECLARE_DYNCREATE(CGDILab1View)

// Attributes
public:
	CGDILab1Doc* GetDocument() const;

// Operations
public:

// Overrides
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

	bool showGrid = false;

// Implementation
public:
	virtual ~CGDILab1View();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
};

#ifndef _DEBUG  // debug version in GDI - Lab1View.cpp
inline CGDILab1Doc* CGDILab1View::GetDocument() const
   { return reinterpret_cast<CGDILab1Doc*>(m_pDocument); }
#endif

