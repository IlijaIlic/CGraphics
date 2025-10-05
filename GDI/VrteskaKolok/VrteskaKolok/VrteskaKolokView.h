
// VrteskaKolokView.h : interface of the CVrteskaKolokView class
//

#pragma once
#include "DImage.h"


class CVrteskaKolokView : public CView
{
protected: // create from serialization only
	CVrteskaKolokView() noexcept;
	DECLARE_DYNCREATE(CVrteskaKolokView)

// Attributes
public:
	CVrteskaKolokDoc* GetDocument() const;

// Operations
public:

// Overrides
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	void DrawBackground(CDC* pDC);
	void DrawImageTransparent(CDC* pDC, DImage* pImage);
	void DrawArm(CDC* pDC);
	void DrawBasket(CDC* pDC, int r);
	void DrawPlatform(CDC* pDC, int l, int r, double angle);
	void DrawBasketCouple(CDC* pDC, int l, int r, float angle);
	void Translate(CDC* pDC, double dx, double dy, bool rightMultiply);
	void Rotate(CDC* pDC, double angle, bool rightMultiply);
	void Scale(CDC* pDC, double sx, double sy, bool rightMultiply);
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

	DImage* imgBck = new DImage();
	DImage* imgArm = new DImage();
	DImage* imgBasket = new DImage();

	float angle1;

// Implementation
public:
	virtual ~CVrteskaKolokView();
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

#ifndef _DEBUG  // debug version in VrteskaKolokView.cpp
inline CVrteskaKolokDoc* CVrteskaKolokView::GetDocument() const
   { return reinterpret_cast<CVrteskaKolokDoc*>(m_pDocument); }
#endif

