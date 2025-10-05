
// MonalizaView.h : interface of the CMonalizaView class
//

#pragma once


class CMonalizaView : public CView
{
protected: // create from serialization only
	CMonalizaView() noexcept;
	DECLARE_DYNCREATE(CMonalizaView)

// Attributes
public:
	CMonalizaDoc* GetDocument() const;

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

// Implementation
public:
	virtual ~CMonalizaView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in MonalizaView.cpp
inline CMonalizaDoc* CMonalizaView::GetDocument() const
   { return reinterpret_cast<CMonalizaDoc*>(m_pDocument); }
#endif

