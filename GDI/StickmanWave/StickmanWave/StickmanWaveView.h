
// StickmanWaveView.h : interface of the CStickmanWaveView class
//

#pragma once


class CStickmanWaveView : public CView
{
protected: // create from serialization only
	CStickmanWaveView() noexcept;
	DECLARE_DYNCREATE(CStickmanWaveView)

// Attributes
public:
	CStickmanWaveDoc* GetDocument() const;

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
	virtual ~CStickmanWaveView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	void Scale(CDC* pDC, float sX, float sY, bool rightMultiply);
	void Rotate(CDC* pDC, float angle, bool rightMultiply);
	void Translate(CDC* pDC, float dX, float dY, bool rightMultiply);

	float rotateV = 0.0f;
	float rotateM = -180.0f;
	float rotateKrug = 0.0f;
// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
};

#ifndef _DEBUG  // debug version in StickmanWaveView.cpp
inline CStickmanWaveDoc* CStickmanWaveView::GetDocument() const
   { return reinterpret_cast<CStickmanWaveDoc*>(m_pDocument); }
#endif

