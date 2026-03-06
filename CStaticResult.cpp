#include "pch.h"
#include "CStaticResult.h"

CStaticResult::CStaticResult()
{
    m_bmpTEST = Gdiplus::Bitmap::FromResource(AfxGetResourceHandle(),MAKEINTRESOURCE(IDB_BITMAP_TEST));
    m_bmpOK = Gdiplus::Bitmap::FromResource(AfxGetResourceHandle(), MAKEINTRESOURCE(IDB_BITMAP_OK));
    m_bmpNG = Gdiplus::Bitmap::FromResource(AfxGetResourceHandle(), MAKEINTRESOURCE(IDB_BITMAP_NG));

    m_curBmp = m_bmpTEST;
}

CStaticResult::~CStaticResult()
{
    delete m_bmpTEST;
    delete m_bmpOK;
    delete m_bmpNG;

    m_bmpTEST = nullptr;
    m_bmpOK = nullptr;
    m_bmpNG = nullptr;
    m_curBmp = nullptr;
}

//void CStaticResult::SetBitmap(Gdiplus::Bitmap* pBmp)
//{
//    if (m_pBmp) {
//        delete m_pBmp;
//        m_pBmp = nullptr;
//    }
//    m_pBmp = pBmp;
//    Invalidate();   // 重绘
//}


BEGIN_MESSAGE_MAP(CStaticResult, CStatic)
    ON_WM_PAINT()
    ON_WM_ERASEBKGND()
    ON_WM_SIZE()
END_MESSAGE_MAP()

BOOL CStaticResult::OnEraseBkgnd(CDC* pDC)
{
    return TRUE; // 防闪烁
}

void CStaticResult::OnPaint()
{
    CPaintDC dc(this);

    if (!m_curBmp) return;

    Graphics g(dc.m_hDC);
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);

    CRect rc;
    GetClientRect(&rc);

    // 直接铺满整个控件
    g.DrawImage(m_curBmp, rc.left, rc.top, rc.Width(), rc.Height());
} 

//让控件改变的同时，bitmap填满控件
void CStaticResult::OnSize(UINT nType, int cs, int cy) {
    CStatic::OnSize(nType, cs, cy);
    Invalidate();// 触发重绘，防止残影
}


//void CStaticResult::destroyVariablePoint() {
//    if (m_pBmp) {
//        m_pBmp = nullptr;
//    }
//}


void CStaticResult::show(ResultState type) {
    switch (type)
    {
    case ResultState::TEST: m_curBmp = m_bmpTEST; break;
    case ResultState::OK:   m_curBmp = m_bmpOK;   break;
    case ResultState::NG:   m_curBmp = m_bmpNG;   break;
    }

    Invalidate();
}
