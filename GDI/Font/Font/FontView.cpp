
// FontView.cpp : implementation of the CFontView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "Font.h"
#endif

#include "FontDoc.h"
#include "FontView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CFontView

IMPLEMENT_DYNCREATE(CFontView, CView)

BEGIN_MESSAGE_MAP(CFontView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
END_MESSAGE_MAP()

// CFontView construction/destruction

CFontView::CFontView() noexcept
{
	// TODO: add construction code here

}

CFontView::~CFontView()
{
}

BOOL CFontView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

void CFontView::Translate(CDC* pDC, float dX, float dY, bool rightMultiply) {
	XFORM translateForm;
	translateForm.eM11 = 1.0f;
	translateForm.eM12 = 0.0f;
	translateForm.eM21 = 0.0f;
	translateForm.eM22 = 1.0f;
	translateForm.eDx = dX;
	translateForm.eDy = dY;

	if (rightMultiply) {
		pDC->ModifyWorldTransform(&translateForm, MWT_RIGHTMULTIPLY);
	}
	else {
		pDC->ModifyWorldTransform(&translateForm, MWT_LEFTMULTIPLY);
	}
}
void CFontView::Rotate(CDC* pDC, float angle, bool rightMultiply) {

	float radians = angle * 3.14159f / 180.0f;
	XFORM rotateForm;
	rotateForm.eM11 = cos(radians);
	rotateForm.eM12 = sin(radians);
	rotateForm.eM21 = -sin(radians);
	rotateForm.eM22 = cos(radians);
	rotateForm.eDx = 0.0f;
	rotateForm.eDy = 0.0f;

	if (rightMultiply) {
		pDC->ModifyWorldTransform(&rotateForm, MWT_RIGHTMULTIPLY);
	}
	else {
		pDC->ModifyWorldTransform(&rotateForm, MWT_LEFTMULTIPLY);
	}
}

void CFontView::Scale(CDC* pDC, float sX, float sY, bool rightMultiply) {
	XFORM scaleForm;
	scaleForm.eM11 = sX;
	scaleForm.eM12 = 0.0f;
	scaleForm.eM21 = 0.0f;
	scaleForm.eM22 = sY;
	scaleForm.eDx = 0.0f;
	scaleForm.eDy = 0.0f;

	if (rightMultiply) {
		pDC->ModifyWorldTransform(&scaleForm, MWT_RIGHTMULTIPLY);

	}
	else {
		pDC->ModifyWorldTransform(&scaleForm, MWT_LEFTMULTIPLY);

	}
}




// CFontView drawing

void CFontView::OnDraw(CDC* pDC)
{
	CFontDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;


	CBrush grayBrush(RGB(100, 100, 100));
	CPen noPen(PS_NULL, 1, RGB(0, 0, 0));
	CBrush* pOldBrush = pDC->SelectObject(&grayBrush);
	CPen* pOldPen = pDC->SelectObject(&noPen);

	XFORM pOldXform;


	pDC->Rectangle(0, 0, 1000, 500);



	pDC->SetTextColor(RGB(0, 255, 150));
	pDC->SetBkColor(RGB(0, 100, 0));


	for (int i = 0; i < 3600; i += 200) {
		CFont font;
		font.CreateFont(50, 20, i, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, _T("Arial"));
		
		CFont* pOldFont = pDC->SelectObject(&font);
		
		pDC->TextOut(100, 100, CString(_T("Proba za font")));
		
		pDC->SelectObject(pOldFont);
	}

	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);
}

// CFontView printing

BOOL CFontView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CFontView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CFontView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CFontView diagnostics

#ifdef _DEBUG
void CFontView::AssertValid() const
{
	CView::AssertValid();
}

void CFontView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CFontDoc* CFontView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CFontDoc)));
	return (CFontDoc*)m_pDocument;
}
#endif //_DEBUG


// CFontView message handlers
