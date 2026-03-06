#pragma once
#include <afxwin.h>



class CTransparentPromptWnd :
    public CWnd
{
    DECLARE_DYNAMIC(CTransparentPromptWnd)

public:
    CTransparentPromptWnd();
    virtual ~CTransparentPromptWnd();

    // 显示成功提示：显示2秒，然后逐渐透明退出
    void ShowPrompt(CWnd* pParentWnd, const CString& strMsg, int x, int y);

    // 停止动画
    void StopAnimation();

    // 检查窗口是否存在
    BOOL IsWindowExist();

protected:
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
    afx_msg void OnPaint();
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg void OnTimer(UINT_PTR nIDEvent);
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnDestroy();
    DECLARE_MESSAGE_MAP()

private:
    CString m_strMessage;
    int m_nOpacity;          // 透明度 0-255
    int m_nShowTime;         // 已显示时间（毫秒）
    int m_nTotalShowTime;    // 总显示时间：2秒 = 2000ms
    int m_nFadeOutTime;      // 淡出时间：1秒 = 1000ms
    UINT_PTR m_nTimerId;
    BOOL m_bIsAnimating;     // 是否正在动画中

};

