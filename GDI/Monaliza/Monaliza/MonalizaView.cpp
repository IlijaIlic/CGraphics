
// MonalizaView.cpp : implementation of the CMonalizaView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "Monaliza.h"
#endif

#include "MonalizaDoc.h"
#include "MonalizaView.h"
#include "DImage.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMonalizaView

IMPLEMENT_DYNCREATE(CMonalizaView, CView)

BEGIN_MESSAGE_MAP(CMonalizaView, CView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CView::OnFilePrintPreview)
END_MESSAGE_MAP()

// CMonalizaView construction/destruction

CMonalizaView::CMonalizaView() noexcept
{
	// TODO: add construction code here

}

CMonalizaView::~CMonalizaView()
{
}

BOOL CMonalizaView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

// CMonalizaView drawing

void RemoveBck(CDC* pDC, CBitmap* bitmapa, int w, int h) {
	
	CBitmap bmpMask;

	bmpMask.CreateBitmap(w, h, 1, 1, NULL);

	CDC SrcDC;
	CDC DstDC;
	CDC MemDC;

	SrcDC.CreateCompatibleDC(pDC);
	DstDC.CreateCompatibleDC(pDC);
	MemDC.CreateCompatibleDC(pDC);

	CBitmap* pOldSrcBmp = SrcDC.SelectObject(bitmapa);
	CBitmap* pOldDstBmp = DstDC.SelectObject(&bmpMask);

	COLORREF clrTopLeft = SrcDC.GetPixel(0, 0);
	COLORREF clrSaveBK = SrcDC.SetBkColor(clrTopLeft);

	DstDC.BitBlt(0, 0, w, h, &SrcDC, 0, 0, SRCCOPY);

	COLORREF clrSaveDstText = SrcDC.SetTextColor(RGB(255, 255, 255));
	SrcDC.SetBkColor(RGB(0, 0, 0));
	SrcDC.BitBlt(0, 0, w, h, &DstDC, 0, 0, SRCAND);

	SrcDC.SetBkColor(clrSaveBK);
	SrcDC.SelectObject(pOldSrcBmp);
	DstDC.SelectObject(pOldDstBmp);

	CBitmap* bmpOldT = MemDC.SelectObject(&bmpMask);
	pDC->BitBlt(0, 0, w, h, &MemDC, 0, 0, SRCAND);

	MemDC.SelectObject(bitmapa);
	pDC->BitBlt(0, 0, w, h, &MemDC, 0, 0, SRCPAINT);
	MemDC.SelectObject(bmpOldT);

	/*
	* CBitmap bmpMask;
bmpMask.CreateBitmap(w,h,1, 1, NULL);

CDC srcDC, destDC, memDC;
srcDC.CreateCompatibleDC(pDC);
destDC.CreateCompatibleDC(pDC);
memDC.CreateCompatibleDC(pDC);

CBitmap* oldsrc = srcDC.SelectObject(bmpImage);
CBitmap* olddest = destDC.SelectObject(&bmpMask);

//KREIRANJE MASKE
COLORREF zelena = srcDC.GetPixel(0,0);
COLORREF SavePozadina = srcDC.SetBkColor(zelena);

destDC.BitBlt(0, 0, bm.bmWidth, bm.bmHeight, &srcDC, 0, 0, SRCCOPY);

srcDC.SetTextColor(RGB(255, 255, 255));
srcDC.SetBkColor(RGB(0, 0, 0));
srcDC.BitBlt(0, 0, bm.bmWidth, bm.bmHeight, &destDC, 0, 0, SRCAND);

//destDC.SetTextColor(destcolor);
srcDC.SetBkColor(SavePozadina);

srcDC.SelectObject(oldsrc);
destDC.SelectObject(olddest);

CBitmap* oldmask = memDC.SelectObject(&bmpMask);
pDC->BitBlt(0, 0, bm.bmWidth, bm.bmHeight, &memDC, 0, 0, SRCAND);

memDC.SelectObject(&bmpImage);
pDC->BitBlt(0, 0, bm.bmWidth, bm.bmHeight, &memDC, 0, 0, SRCPAINT);
memDC.SelectObject(oldmask);
	*/
}

void CMonalizaView::OnDraw(CDC* pDC)
{
	CMonalizaDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

					/* GRID */
	CPen grayPen(PS_SOLID, 2, RGB(200, 200, 200));
	CPen* oldPen = pDC->SelectObject(&grayPen);

	CRect clientRect ;
	GetClientRect(&clientRect);

	CDC MemDC;
	MemDC.CreateCompatibleDC(pDC);

	CBitmap memBitmap;
	memBitmap.CreateCompatibleBitmap(pDC, clientRect.Width(), clientRect.Height());

	CBitmap* pOldBitMap = MemDC.SelectObject(&memBitmap);

	MemDC.FillSolidRect(clientRect, RGB(255, 255, 255));
	MemDC.SetGraphicsMode(GM_ADVANCED);

	for (int i = 0; i <= 20; i++) {
		MemDC.MoveTo(i * 25, 0);
		MemDC.LineTo(i * 25, 500);

		MemDC.MoveTo(0,i * 25);
		MemDC.LineTo(500,i * 25);
	}

	MemDC.SelectObject(oldPen);
	
	CString putanjaGlava = CString(L"C:\\Users\\ilici\\Desktop\\GitRepos\\GDI\\Monaliza\\glava.dib");
	CString putanjaTelo = CString(L"C:\\Users\\ilici\\Desktop\\GitRepos\\GDI\\Monaliza\\telo.dib");
	DImage slikaGlava, slikaTelo;

	slikaGlava.Load(putanjaGlava);
	CBitmap* bitmapaGlava = slikaGlava.GetBitmap();
	RemoveBck(&MemDC, bitmapaGlava, slikaGlava.Width(), slikaGlava.Height());


	slikaTelo.Load(putanjaTelo);
	CBitmap* bitmapaTelo = slikaTelo.GetBitmap();
	RemoveBck(&MemDC, bitmapaTelo, slikaTelo.Width(), slikaTelo.Height());


	pDC->BitBlt(0, 0, clientRect.Width(), clientRect.Height(), &MemDC, 0, 0, SRCCOPY);
	MemDC.SelectObject(pOldBitMap);

}


// CMonalizaView printing

BOOL CMonalizaView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CMonalizaView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CMonalizaView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CMonalizaView diagnostics

#ifdef _DEBUG
void CMonalizaView::AssertValid() const
{
	CView::AssertValid();
}

void CMonalizaView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CMonalizaDoc* CMonalizaView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CMonalizaDoc)));
	return (CMonalizaDoc*)m_pDocument;
}
#endif //_DEBUG


// CMonalizaView message handlers
