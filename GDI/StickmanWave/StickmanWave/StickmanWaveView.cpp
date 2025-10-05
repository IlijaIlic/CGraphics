
// StickmanWaveView.cpp : implementation of the CStickmanWaveView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "StickmanWave.h"
#endif

#include "StickmanWaveDoc.h"
#include "StickmanWaveView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CStickmanWaveView

IMPLEMENT_DYNCREATE(CStickmanWaveView, CView)

BEGIN_MESSAGE_MAP(CStickmanWaveView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

// CStickmanWaveView construction/destruction

CStickmanWaveView::CStickmanWaveView() noexcept
{
	// TODO: add construction code here

}

CStickmanWaveView::~CStickmanWaveView()
{
}

BOOL CStickmanWaveView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CStickmanWaveView drawing

void CStickmanWaveView::Translate(CDC* pDC,float dX, float dY,  bool rightMultiply) {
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
void CStickmanWaveView::Rotate(CDC* pDC, float angle, bool rightMultiply ) {
	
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

void CStickmanWaveView::Scale(CDC* pDC,float sX, float sY, bool rightMultiply) {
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

void CStickmanWaveView::OnDraw(CDC* pDC)
{
	CStickmanWaveDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	CString cactus_part_path = CString(L"C:\\Users\\ilici\\Desktop\\GitRepos\\GDI\\StickmanWave\\cactus_part.emf");
	CString cactus_part_path_light = CString(L"C:\\Users\\ilici\\Desktop\\GitRepos\\GDI\\StickmanWave\\cactus_part_light.emf");

	HENHMETAFILE hCactusPart= GetEnhMetaFile(cactus_part_path);
	HENHMETAFILE hCactusPartLight = GetEnhMetaFile(cactus_part_path_light);

	pDC->SetGraphicsMode(GM_ADVANCED);

	XFORM xformOld;
	pDC->GetWorldTransform(&xformOld);

	CPen noOutline(PS_NULL, 0, RGB(0, 0, 0));
	CPen* oldPen = pDC->SelectObject(&noOutline);

	// ---------- NEBO ----------- //

	CBrush lBlueBrush(RGB(58, 112, 254));
	CBrush* oldBrush = pDC->SelectObject(&lBlueBrush);

	pDC->Rectangle(0, 0, 1000, 500);

	pDC->SelectObject(oldBrush);

	
	// --------- KAKTUS ----------- //

	pDC->PlayMetaFile(hCactusPart, CRect(690, 320, 750, 410));
	pDC->PlayMetaFile(hCactusPartLight, CRect(680, 255, 760, 345));
	pDC->PlayMetaFile(hCactusPart, CRect(690, 190, 750, 280));


	Translate(pDC, 780, 140, false);
	Rotate(pDC, 45, false);
	pDC->PlayMetaFile(hCactusPartLight, CRect(0, 0, 40, 90));

	pDC->SetWorldTransform(&xformOld);
	// -------- TRAVA ------- //


	CBrush lGreenBrush(RGB(84, 187, 100));
	oldBrush = pDC->SelectObject(&lGreenBrush);

	pDC->Rectangle(0, 400, 1000, 500);

	pDC->SelectObject(oldBrush);

	// -------- CICA GLISA ------ //

	CBrush dShadowGreenBrush(RGB(72, 201, 58));

	pDC->SelectObject(&dShadowGreenBrush);

			// RUKE //

	Translate(pDC, 170, 260, false);
	POINT ptsTelo[4] = { CPoint(40,0), CPoint(60,0), CPoint(100,150), CPoint(0,150)};
	pDC->Polygon(ptsTelo, 4); // TELO

	pDC->SetWorldTransform(&xformOld);

	Translate(pDC, 200, 290, false);
	pDC->Ellipse(-10,-20, 10, 0);   // RAME LEVO

	Translate(pDC, -6,-6, false);
	Rotate(pDC, 225, false);
	pDC->Rectangle(-5,-50,5,0);	// RUKA LEVA


	pDC->SetWorldTransform(&xformOld);

	pDC->Ellipse(0, 0, 20, 20);		// RAME DESNO
	//pDC->Rectangle(0, 0, 10, 50); // RUKA DESNA
	//pDC->Ellipse(0, 0, 20, 20); // ZGLOB DESNI
	//pDC->Rectangle(0, 0, 10, 90); // RUKA DESNAx2
	//pDC->Ellipse(0, 0, 30, 30); //SAKA
	//pDC->Ellipse(0, 0, 10, 10); // KRUZIC


	pDC->SetWorldTransform(&xformOld);


	pDC->SelectObject(oldBrush);

	
	CBrush dGreenBrush(RGB(72, 234, 74));
	
				//GLAVA//
	pDC->SelectObject(&dGreenBrush);


	Translate(pDC, 200, 200, false);
	pDC->Ellipse(0, 0, 40, 80);
	pDC->Ellipse(-10, -10, 50, 70);

	pDC->SetWorldTransform(&xformOld);
	
	pDC->SelectObject(oldBrush);

				// OCI //
	CBrush blackBrush(RGB(0, 0, 0));

	pDC->SelectObject(&blackBrush);


	Translate(pDC, 195, 220, false);
	Rotate(pDC, -15, false);
	pDC->Ellipse(0, 0, 15, 30);

	pDC->SetWorldTransform(&xformOld);


	Translate(pDC, 230, 215, false);
	Rotate(pDC, 15, false);
	pDC->Ellipse(0, 0, 15, 30);

	pDC->SetWorldTransform(&xformOld);

	pDC->SelectObject(oldBrush);

			// TELO //

	

	// ------------------------- //
	

	

	pDC->SelectObject(oldPen);
}


// CStickmanWaveView printing

BOOL CStickmanWaveView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CStickmanWaveView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CStickmanWaveView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CStickmanWaveView diagnostics

#ifdef _DEBUG
void CStickmanWaveView::AssertValid() const
{
	CView::AssertValid();
}

void CStickmanWaveView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CStickmanWaveDoc* CStickmanWaveView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CStickmanWaveDoc)));
	return (CStickmanWaveDoc*)m_pDocument;
}
#endif //_DEBUG


// CStickmanWaveView message handlers

void CStickmanWaveView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: Add your message handler code here and/or call default

	if (nChar == 'L') {
		rotateV += 5;
	}
	else if (nChar == 'J') {
		rotateV -= 5;
	}
	else if (nChar == 'O') {
		rotateM += 5;
	}
	else if (nChar == 'U') {
		rotateM -= 5;
	}
	else if (nChar == 'B') {
		rotateKrug += 5;
	}
	else if (nChar == 'M') {
		rotateKrug -= 5;
	}

	Invalidate(false);

	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}