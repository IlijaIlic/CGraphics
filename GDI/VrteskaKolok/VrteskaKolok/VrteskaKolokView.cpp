
// VrteskaKolokView.cpp : implementation of the CVrteskaKolokView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "VrteskaKolok.h"
#endif


#include "DImage.h"
#include "VrteskaKolokDoc.h"
#include "VrteskaKolokView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif



IMPLEMENT_DYNCREATE(CVrteskaKolokView, CView)

BEGIN_MESSAGE_MAP(CVrteskaKolokView, CView)
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()


CVrteskaKolokView::CVrteskaKolokView() noexcept
{
	CString putanjaBck(L"C:\\Users\\ilici\\Desktop\\GitRepos\\CGraphics\\GDI\\VrteskaKolok\\Background.jpg");
	CString putanjaArm(L"C:\\Users\\ilici\\Desktop\\GitRepos\\CGraphics\\GDI\\VrteskaKolok\\Arm.png");
	CString putanjaBasket(L"C:\\Users\\ilici\\Desktop\\GitRepos\\CGraphics\\GDI\\VrteskaKolok\\Basket.png");

	this->imgBck->Load(putanjaBck);
	this->imgArm->Load(putanjaArm);
	this->imgBasket->Load(putanjaBasket);

	angle1 = 0;
}

CVrteskaKolokView::~CVrteskaKolokView()
{
	delete this->imgBck;
	delete this->imgArm;
	delete this->imgBasket;
}

BOOL CVrteskaKolokView::PreCreateWindow(CREATESTRUCT& cs)
{
	return CView::PreCreateWindow(cs);
}

/* MOJE FUNKCIJE */
/*		|		 */
/*		V		 */

void CVrteskaKolokView::OnDraw(CDC* pDC)
{
	CVrteskaKolokDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;


	CDC memDC;
	memDC.CreateCompatibleDC(pDC);

	memDC.SetGraphicsMode(GM_ADVANCED);

	CRect clientRect;
	GetClientRect(&clientRect);

	CBitmap memBitmap;
	memBitmap.CreateCompatibleBitmap(pDC, clientRect.Width(), clientRect.Height());

	CBitmap* oldBitmap = memDC.SelectObject(&memBitmap);


	memDC.FillSolidRect(0, 0, clientRect.Width(), clientRect.Height(), RGB(255, 255, 255));

	XFORM oldXForm;

	DrawBackground(&memDC);


	memDC.GetWorldTransform(&oldXForm);

	Translate(&memDC, 400, 400, false);
	DrawPlatform(&memDC, 182, 50, angle1);

	memDC.SetWorldTransform(&oldXForm);


	pDC->BitBlt(0, 0, clientRect.Width(), clientRect.Height(), &memDC, 0, 0, SRCCOPY);
	memDC.SelectObject(&oldBitmap);
}

void CVrteskaKolokView::DrawBackground(CDC* pDC) {

	CRect clientRect;
	GetClientRect(clientRect);

	int x = (clientRect.Width() - this->imgBck->Width()) / 2;
	int y = clientRect.Height() - this->imgBck->Height();

	CRect imgSize(0, 0, this->imgBck->Width(), this->imgBck->Height());
	CRect outputRect(x, y, x + this->imgBck->Width(), y + this->imgBck->Height());

	this->imgBck->Draw(pDC, imgSize, outputRect);
}

void CVrteskaKolokView::DrawImageTransparent(CDC* pDC, DImage* pImage) {

	CDC srcDC;
	srcDC.CreateCompatibleDC(pDC);

	CBitmap* bitmapa = pImage->GetBitmap();
	CBitmap* pOldBitmap = srcDC.SelectObject(bitmapa);

	COLORREF clr = srcDC.GetPixel(0, 0);

	srcDC.SelectObject(pOldBitmap);
	CRect rect(0, 0, pImage->Width(), pImage->Height());
	pImage->DrawTransparent(pDC, rect, rect, clr);
}

void CVrteskaKolokView::DrawArm(CDC* pDC) {

	int saved = pDC->SaveDC();

	Translate(pDC, -10, -10, false);
	DrawImageTransparent(pDC, this->imgArm);

	pDC->RestoreDC(saved);
}

void CVrteskaKolokView::DrawBasket(CDC* pDC, int r) {

	int saved = pDC->SaveDC();
	XFORM xFormOld;
	pDC->GetWorldTransform(&xFormOld);

	CFont rgFont;
	rgFont.CreateFont(0.9 * r, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, _T("Verdana"));

	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(RGB(0, 0, 255));
	CFont* oldFont = pDC->SelectObject(&rgFont);

	int imgWH = this->imgBasket->Width();

	Scale(pDC, 0.67, 0.67, false);
	Translate(pDC, -imgWH / 2, -imgWH / 2, false);

	DrawImageTransparent(pDC, this->imgBasket);

	pDC->SetWorldTransform(&xFormOld);

	Translate(pDC, 28, -10, false);
	Rotate(pDC, -30, false);
	Translate(pDC, -70, -30, false);
	pDC->TextOut(0, 0, _T("R_G"));

	pDC->SelectObject(oldFont);

	pDC->RestoreDC(saved);

}

void CVrteskaKolokView::DrawPlatform(CDC* pDC, int l, int r, double angle) {

	int save = pDC->SaveDC();
	XFORM wrldTransf;

	Rotate(pDC, angle, false);
	DrawBasket(pDC, r);

	pDC->GetWorldTransform(&wrldTransf);


	for (int i = 0; i < 360; i += 60) {
		pDC->SetWorldTransform(&wrldTransf);
		Rotate(pDC, i, false);
		Translate(pDC, 100, 0, false);
		DrawBasketCouple(pDC, l, r, -angle);
	}

	pDC->RestoreDC(save);
}

void CVrteskaKolokView::DrawBasketCouple(CDC* pDC, int l, int r, float angle) {

	int saved = pDC->SaveDC();
	XFORM wrldTransf;
	pDC->GetWorldTransform(&wrldTransf);

	Rotate(pDC, angle, false);
	DrawBasket(pDC, r);

	pDC->SetWorldTransform(&wrldTransf);

	Translate(pDC, l, 0, false);
	Rotate(pDC, angle, false);
	DrawBasket(pDC, r);

	pDC->SetWorldTransform(&wrldTransf);

	Translate(pDC, 0.8 * r, 0, false);
	Rotate(pDC, -90, false);
	DrawArm(pDC);



	pDC->SetWorldTransform(&wrldTransf);

	pDC->RestoreDC(saved);
}


void CVrteskaKolokView::Translate(CDC* pDC, double dx, double dy, bool rightMultiply) {
	XFORM xForm;
	xForm.eM11 = 1.0f;
	xForm.eM12 = 0.0f;
	xForm.eM21 = 0.0f;
	xForm.eM22 = 1.0f;
	xForm.eDx = dx;
	xForm.eDy = dy;

	if (rightMultiply) {
		pDC->ModifyWorldTransform(&xForm, MWT_RIGHTMULTIPLY);
	}
	else {
		pDC->ModifyWorldTransform(&xForm, MWT_LEFTMULTIPLY);
	}
}


void CVrteskaKolokView::Rotate(CDC* pDC, double angle, bool rightMultiply) {

	double rad = angle * 3.1415926535897932f / 180.0f;

	XFORM xForm;
	xForm.eM11 = cos(rad);
	xForm.eM12 = sin(rad);
	xForm.eM21 = -sin(rad);
	xForm.eM22 = cos(rad);
	xForm.eDx = 0.0f;
	xForm.eDy = 0.0f;

	if (rightMultiply) {
		pDC->ModifyWorldTransform(&xForm, MWT_RIGHTMULTIPLY);
	}
	else {
		pDC->ModifyWorldTransform(&xForm, MWT_LEFTMULTIPLY);
	}
}


void CVrteskaKolokView::Scale(CDC* pDC, double sx, double sy, bool rightMultiply) {
	XFORM xForm;
	xForm.eM11 = sx;
	xForm.eM12 = 0.0f;
	xForm.eM21 = 0.0f;
	xForm.eM22 = sy;
	xForm.eDx = 0.0f;
	xForm.eDy = 0.0f;

	if (rightMultiply) {
		pDC->ModifyWorldTransform(&xForm, MWT_RIGHTMULTIPLY);
	}
	else {
		pDC->ModifyWorldTransform(&xForm, MWT_LEFTMULTIPLY);
	}
}



/*	   / \		 */
/*	    |		 */
/* MOJE FUNKCIJE */

BOOL CVrteskaKolokView::OnPreparePrinting(CPrintInfo* pInfo)
{
	return DoPreparePrinting(pInfo);
}

void CVrteskaKolokView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
}

void CVrteskaKolokView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
}



#ifdef _DEBUG
void CVrteskaKolokView::AssertValid() const
{
	CView::AssertValid();
}

void CVrteskaKolokView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CVrteskaKolokDoc* CVrteskaKolokView::GetDocument() const {
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CVrteskaKolokDoc)));
	return (CVrteskaKolokDoc*)m_pDocument;
}
#endif 

void CVrteskaKolokView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if (nChar == 'A') {
		angle1 += 3;
	}
	else if (nChar == 'S') {
		angle1 -= 3;
	}

	Invalidate(FALSE);

	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}
