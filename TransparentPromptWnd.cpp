#include "pch.h"
#include "TransparentPromptWnd.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif

IMPLEMENT_DYNAMIC(CTransparentPromptWnd, CWnd)

CTransparentPromptWnd::CTransparentPromptWnd()
    : m_nOpacity(255)
    , m_nShowTime(0)
    , m_nTotalShowTime(2000)  // 2秒
    , m_nFadeOutTime(1000)    // 1秒淡出
    , m_nTimerId(0)
    , m_bIsAnimating(FALSE)
{
}

CTransparentPromptWnd::~CTransparentPromptWnd()
{
    StopAnimation();
}

BOOL CTransparentPromptWnd::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CWnd::PreCreateWindow(cs))
        return FALSE;

    cs.style = WS_POPUP | WS_VISIBLE;   // 弹出式窗口，可见
    cs.dwExStyle = WS_EX_TOPMOST |      // 总在最前面
                    WS_EX_LAYERED |     // 支持分层（透明度）
                    WS_EX_NOACTIVATE;   // 不获得焦点

    return TRUE;
}

int CTransparentPromptWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CWnd::OnCreate(lpCreateStruct) == -1)
        return -1;

    // 设置窗口透明度
    SetLayeredWindowAttributes(0, 255, LWA_ALPHA);
    //                        ↑   ↑    ↑
    //                        │   │    └─ 只应用Alpha透明度
    //                        │   └────── 初始透明度255（不透明）
    //                        └────────── ColorKey（不使用）
    return 0;
}

BOOL CTransparentPromptWnd::IsWindowExist()
{
    return (m_hWnd != NULL && ::IsWindow(m_hWnd));
}

void CTransparentPromptWnd::ShowPrompt(CWnd* pParentWnd, const CString& strMsg, int x, int y)
{
    // 如果窗口已存在，先销毁它
    if (IsWindowExist())
    {
        StopAnimation();
        // 给窗口销毁一点时间
        ::Sleep(50);
    }

    m_strMessage = strMsg;
    m_nOpacity = 255;
    m_nShowTime = 0;
    m_bIsAnimating = TRUE;

    // 计算窗口大小
    CClientDC dc(pParentWnd);
    CFont font;
    font.CreatePointFont(120, _T("微软雅黑")); // 12pt
    CFont* pOldFont = dc.SelectObject(&font);

    CSize textSize = dc.GetTextExtent(m_strMessage);
    dc.SelectObject(pOldFont);
    font.DeleteObject();

    int nWidth = textSize.cx + 50;
    int nHeight = textSize.cy + 30;

    // 确保坐标有效
    if (nWidth < 100) nWidth = 100;
    if (nHeight < 40) nHeight = 40;

    // 创建窗口
    BOOL bCreated = CreateEx(WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_NOACTIVATE,
        AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW),
        _T("PromptWnd"),
        WS_POPUP | WS_VISIBLE,
        CRect(x - nWidth / 2, y - nHeight / 2, x + nWidth / 2, y + nHeight / 2),
        pParentWnd, 0);

    if (bCreated)
    {
        // 启动定时器，每50ms更新一次（更稳定）
        m_nTimerId = SetTimer(2, 50, nullptr);
    }
}

void CTransparentPromptWnd::StopAnimation()
{
    if (m_nTimerId != 0)
    {
        KillTimer(m_nTimerId);
        m_nTimerId = 0;
    }

    m_bIsAnimating = FALSE;

    if (m_hWnd && ::IsWindow(m_hWnd))
    {
        DestroyWindow();
    }
}

void CTransparentPromptWnd::OnTimer(UINT_PTR nIDEvent)
{
    if (nIDEvent != 2 || !m_bIsAnimating)
    {
        CWnd::OnTimer(nIDEvent);
        return;
    }

    m_nShowTime += 50;  // 对应50ms的定时器

    // 如果已显示时间超过总时间，开始淡出
    if (m_nShowTime > m_nTotalShowTime)
    {
        int nElapsed = m_nShowTime - m_nTotalShowTime;
        if (nElapsed >= m_nFadeOutTime)
        {
            // 淡出完成，销毁窗口
            StopAnimation();
            return;
        }
        else
        {
            // 计算透明度：从255逐渐降低到0
            m_nOpacity = 255 - (255 * nElapsed / m_nFadeOutTime);
            m_nOpacity = max(0, m_nOpacity);  // 确保不低于0

            // 设置窗口透明度
            SetLayeredWindowAttributes(0, (BYTE)m_nOpacity, LWA_ALPHA);
        }
    }

    CWnd::OnTimer(nIDEvent);
}

void CTransparentPromptWnd::OnPaint()
{
    CPaintDC dc(this);

    CRect rect;
    GetClientRect(&rect);

    // 填充背景（浅绿色表示成功）
    dc.FillSolidRect(rect, RGB(76, 175, 80)); // Material Green

    // 绘制圆角矩形边框（可选）
    CPen pen(PS_SOLID, 2, RGB(56, 142, 60));
    CPen* pOldPen = dc.SelectObject(&pen);
    CBrush brush(RGB(76, 175, 80));
    CBrush* pOldBrush = dc.SelectObject(&brush);
    dc.RoundRect(rect, CPoint(10, 10));
    dc.SelectObject(pOldPen);
    dc.SelectObject(pOldBrush);

    // 绘制文本
    dc.SetBkMode(TRANSPARENT);
    dc.SetTextColor(RGB(255, 255, 255));

    CFont font;
    font.CreatePointFont(120, _T("微软雅黑"));
    CFont* pOldFont = dc.SelectObject(&font);

    dc.DrawText(m_strMessage, rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    dc.SelectObject(pOldFont);
    font.DeleteObject();
}

BOOL CTransparentPromptWnd::OnEraseBkgnd(CDC* pDC)
{
    return FALSE; // 由OnPaint处理
}

void CTransparentPromptWnd::OnDestroy()
{
    if (m_nTimerId != 0)
    {
        KillTimer(m_nTimerId);
        m_nTimerId = 0;
    }
    m_bIsAnimating = FALSE;

    CWnd::OnDestroy();
}

BEGIN_MESSAGE_MAP(CTransparentPromptWnd, CWnd)
    ON_WM_PAINT()
    ON_WM_ERASEBKGND()
    ON_WM_TIMER()
    ON_WM_CREATE()
    ON_WM_DESTROY()
END_MESSAGE_MAP()