#pragma once
#include <afxwin.h>
#include <vector>
#include <map>
#include <iostream>



class AutoLayoutManager
{
public:
    AutoLayoutManager();
    ~AutoLayoutManager();

    /// <summary>
    /// 初始化自动布局
    /// </summary>
    /// <param name="pDlg">对话框指针</param>
    /// <param name="nStaticCtrlID">STATIC控件ID</param>
    /// <param name="nListBoxCtrlID">ListBox控件ID</param>
    void Initialize(CWnd* pDlg, UINT nStaticCtrlID, UINT nListBoxCtrlID, UINT nStaticRCtrlID);

    /// <summary>
    /// 更新布局（在对话框OnSize中调用）
    /// </summary>
    /// <param name="pDlg">对话框指针</param>
    /// <param name="nWidth">新的对话框宽度</param>
    /// <param name="nHeight">新的对话框高度</param>
    void UpdateLayout(CWnd* pDlg, int nWidth, int nHeight);

    /// <summary>
    /// 获取推荐的最小窗口大小
    /// </summary>
    CSize GetMinimumSize();

    /// <summary>
    /// 设置 ListBox 为多列模式并配置列宽
    /// </summary>
    /// <param name="pDlg">对话框指针</param>
    /// <param name="nColumnWidth">每列宽度（像素）</param>
    //void SetListBoxMultiColumn(CWnd* pDlg, int nColumnWidth);

private:
    struct ControlInfo
    {
        UINT nID;                   // 控件ID
        CRect rcInitial;             // 初始位置
        bool bIsListBox;            // 是否为ListBox
        bool bIsStatic;             // 是否为STATIC
    };

    CRect m_rcDlgInitial;           // 对话框初始大小
    CRect m_rcStaticInitial;        // STATIC初始位置和大小
    int m_nStaticCtrlID;            // STATIC控件ID
    int m_nStaticRCtrlID;           // STATICR控件ID
    int m_nListBoxCtrlID;           // ListBox控件ID

    std::vector<ControlInfo> m_controls;  // 其他控件信息
    int m_nStaticListGapX;          // STATIC和ListBox的X距离
    int m_ListWidth;
    int m_nStaticOtherGapY;         // STATIC底部到其他控件顶部的Y距离
    BOOL m_bInitialized;
    CRect m_rcLastStatic;   //上一次STATIC位置

    int m_nColumnWidth;  // 每列宽度

    //最小尺寸限制
    int m_nMinStaticWidth;
    int m_nMinStaticHeight;
    int m_nMinDlgWidth;
    int m_nMinDlgHeight;
};