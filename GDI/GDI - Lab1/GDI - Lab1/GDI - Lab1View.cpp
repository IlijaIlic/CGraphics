
// GDI - Lab1View.cpp : implementation of the CGDILab1View class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "GDI - Lab1.h"
#endif

#include "GDI - Lab1Doc.h"
#include "GDI - Lab1View.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CGDILab1View

IMPLEMENT_DYNCREATE(CGDILab1View, CView)

BEGIN_MESSAGE_MAP(CGDILab1View, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CGDILab1View construction/destruction

CGDILab1View::CGDILab1View() noexcept
{
	// TODO: add construction code here

}

CGDILab1View::~CGDILab1View()
{
}

BOOL CGDILab1View::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CGDILab1View drawing



void CGDILab1View::OnDraw(CDC* pDC)
{
	CGDILab1Doc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: add draw code for native data here

	CPen blackPen(PS_SOLID, 1, RGB(150, 150, 150));
	CPen* oldPen = pDC->SelectObject(&blackPen);

	pDC->Rectangle(0, 0, 500, 500);

	pDC->SelectObject(oldPen);

	CPen bluePen(PS_SOLID, 4, RGB(0, 0, 255));
	oldPen = pDC->SelectObject(&bluePen);

	//Narandzasti trougao

	CBrush orangeBrush(HS_CROSS,RGB(255, 153, 51));
	CBrush* oldBrush = pDC->SelectObject(&orangeBrush);

	POINT ptsOrngTriangle[3] = { CPoint(250,25), CPoint(250,125) ,CPoint(150,125) };
	pDC->Polygon(ptsOrngTriangle, 3);

	pDC->SelectObject(oldBrush);

	//Roze romb

	CBrush pinkBrush(RGB(255, 153, 204));
	oldBrush = pDC->SelectObject(&pinkBrush);

	POINT ptsPinkRomb[4] = { CPoint(250,25), CPoint(250,125) ,CPoint(350,225),CPoint(350,125) };

	pDC->Polygon(ptsPinkRomb, 4);
	pDC->SelectObject(oldBrush);

	//Purple triangle

	CBrush purpleBrush(RGB(153, 0, 204));
	oldBrush = pDC->SelectObject(&purpleBrush);

	POINT ptsPurpleTriangle[3] = { CPoint(250,125), CPoint(350,225) ,CPoint(250,225) };
	pDC->Polygon(ptsPurpleTriangle, 3);

	pDC->SelectObject(oldPen);
	//Grid
	oldPen = pDC->SelectObject(&blackPen);

	if (showGrid) {
		for (int i = 0; i < 20; i++) {
			pDC->MoveTo(i * 25, 0);
			pDC->LineTo(i * 25, 499);
			pDC->MoveTo(0, i * 25);
			pDC->LineTo(499, i * 25);
		}

	}
	
	pDC->SelectObject(oldPen);



}


// CGDILab1View printing

BOOL CGDILab1View::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CGDILab1View::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CGDILab1View::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CGDILab1View diagnostics

#ifdef _DEBUG
void CGDILab1View::AssertValid() const
{
	CView::AssertValid();
}

void CGDILab1View::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CGDILab1Doc* CGDILab1View::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CGDILab1Doc)));
	return (CGDILab1Doc*)m_pDocument;
}
#endif //_DEBUG


// CGDILab1View message handlers

void CGDILab1View::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default

	if(nChar == 'M'){
		showGrid = !showGrid;
	}
	Invalidate(false);

	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
