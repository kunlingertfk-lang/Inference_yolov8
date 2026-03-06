#include "pch.h"
#include "AutoLayout.h"

AutoLayoutManager::AutoLayoutManager()
    : m_nStaticCtrlID(0)
    , m_nListBoxCtrlID(0)
    , m_nStaticListGapX(0)
    , m_nStaticOtherGapY(0)
    , m_ListWidth(0)
    , m_bInitialized(FALSE)
{
}

AutoLayoutManager::~AutoLayoutManager()
{
}

void AutoLayoutManager::Initialize(CWnd* pDlg, UINT nStaticCtrlID, UINT nListBoxCtrlID, UINT nStaticRCtrlID)
{
    m_nStaticCtrlID = nStaticCtrlID;
    m_nStaticRCtrlID = nStaticRCtrlID;
    m_nListBoxCtrlID = nListBoxCtrlID;

    // 获取对话框初始大小
    pDlg->GetClientRect(&m_rcDlgInitial);

    // 获取STATIC控件初始位置
    CWnd* pStatic = pDlg->GetDlgItem(nStaticCtrlID);
    if (pStatic)
    {
        pStatic->GetWindowRect(&m_rcStaticInitial);
        pDlg->ScreenToClient(&m_rcStaticInitial);
    }

    // 获取ListBox控件初始位置，计算与STATIC的距离
    CWnd* pListBox = pDlg->GetDlgItem(nListBoxCtrlID);
    if (pListBox)
    {
        CRect rcListBox;
        pListBox->GetWindowRect(&rcListBox);
        pDlg->ScreenToClient(&rcListBox);
        m_nStaticListGapX = rcListBox.left - m_rcStaticInitial.right;//两者的距离
        m_ListWidth = rcListBox.right - rcListBox.left;//获取宽

        std::cout << "ListBox初始: 宽度 = " << m_ListWidth << " , 间隙 = " <<  m_nStaticListGapX << std::endl;
    }

    CWnd* pStaticR = pDlg->GetDlgItem(m_nStaticRCtrlID);
    if (pStaticR) {
        CRect rcStaticR;
        pStaticR->GetWindowRect(&rcStaticR);
        pDlg->ScreenToClient(&rcStaticR);

    }

    // 遍历所有子控件，记录其他控件的信息
    CWnd* pChild = pDlg->GetWindow(GW_CHILD);
    while (pChild)
    {
        UINT nCtrlID = pChild->GetDlgCtrlID();

        // 跳过STATIC和ListBox
        if (nCtrlID != nStaticCtrlID && nCtrlID != nListBoxCtrlID && nCtrlID != 0)
        {
            CRect rcCtrl;
            pChild->GetWindowRect(&rcCtrl);
            pDlg->ScreenToClient(&rcCtrl);

            // 计算其他控件与STATIC的距离
            if (m_nStaticOtherGapY == 0)
            {
                m_nStaticOtherGapY = rcCtrl.top - m_rcStaticInitial.bottom;
            }

            ControlInfo info;
            info.nID = nCtrlID;
            info.rcInitial = rcCtrl;
            info.bIsListBox = false;
            info.bIsStatic = false;

            m_controls.push_back(info);
        }

        pChild = pChild->GetNextWindow(GW_HWNDNEXT);
    }
    m_bInitialized = true;
}

void AutoLayoutManager::UpdateLayout(CWnd* pDlg, int nWidth, int nHeight)
{
    if (!m_bInitialized || m_rcDlgInitial.Width() == 0 || m_rcDlgInitial.Height() == 0)
        return;

    // 禁用重绘以避免闪烁
    //pDlg->SetRedraw(FALSE);
    //pDlg->LockWindowUpdate();

    try
    {
        //===================================================================
        // 1. 计算STATIC的新大小（按比例缩放）
        //===================================================================
        double scaleX = (double)nWidth / m_rcDlgInitial.Width();
        double scaleY = (double)nHeight / m_rcDlgInitial.Height();
        double scale = min(scaleX, scaleY) * 1.28;  // 保持纵横比

        CRect rcStaticNew = m_rcStaticInitial;
        rcStaticNew.right = rcStaticNew.left + (LONG)(m_rcStaticInitial.Width() * scale);
        rcStaticNew.bottom = rcStaticNew.top + (LONG)(m_rcStaticInitial.Height() * scale);

        /*CWnd* pStatic = pDlg->GetDlgItem(m_nStaticCtrlID);
        if (pStatic)
        {
            pStatic->MoveWindow(&rcStaticNew, FALSE);
        }*/

        if (rcStaticNew.EqualRect(&m_rcLastStatic))
        {
            return;  // 位置没变，直接返回，不更新
        }

        m_rcLastStatic = rcStaticNew;  // 记录新位置

        //===================================================================
        //关键改进 - 不使用 SetRedraw/LockWindowUpdate
        //直接使用 DeferWindowPos 批量更新（原子操作，避免闪烁）
        //===================================================================
        HDWP hDWP = BeginDeferWindowPos(m_controls.size() + 2);  // +2 for STATIC and LISTBOX

        if (hDWP)
        {
            // 更新 STATIC
            CWnd* pStatic = pDlg->GetDlgItem(m_nStaticCtrlID);
            if (pStatic){
                hDWP = DeferWindowPos(hDWP, pStatic->m_hWnd, NULL,
                    rcStaticNew.left, rcStaticNew.top,
                    rcStaticNew.Width(), rcStaticNew.Height(),
                    SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);
            }

            //===================================================================
            //调整ListBox（在STATIC右边，等高，宽度不变）
            //===================================================================
            CWnd* pListBox = pDlg->GetDlgItem(m_nListBoxCtrlID);
            if (pListBox){
                CRect rcListBoxNew;
                rcListBoxNew.left = rcStaticNew.right + 20 /*m_nStaticListGapX*/;
                rcListBoxNew.top = rcStaticNew.bottom/2 + rcStaticNew.top;
                rcListBoxNew.bottom = rcStaticNew.bottom;
                rcListBoxNew.right = rcListBoxNew.left + m_ListWidth;

                // 防止超出对话框右边界
                if (rcListBoxNew.right > nWidth - 4){
                    rcListBoxNew.right = nWidth - 4;
                }

                //修复：确保ListBox有最小宽度
                int nMinListBoxWidth = 100;
                if (rcListBoxNew.Width() < nMinListBoxWidth){
                    rcListBoxNew.left = max(rcListBoxNew.left, nWidth - nMinListBoxWidth - 4);
                    rcListBoxNew.right = nWidth - 4;
                }

                hDWP = DeferWindowPos(hDWP, pListBox->m_hWnd, NULL,
                    rcListBoxNew.left, rcListBoxNew.top,
                    rcListBoxNew.Width(), rcListBoxNew.Height(),
                    SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);

                pListBox->MoveWindow(&rcListBoxNew, FALSE);
            }

            //===================================================================
            //调整CStaticR（在STATIC右边，等高，宽度不变）
            //===================================================================
            CWnd* pStaticR = pDlg->GetDlgItem(m_nStaticRCtrlID);
            if (pStaticR) {
                CRect rcListBoxNew;
                rcListBoxNew.left = rcStaticNew.right + 20 /*m_nStaticListGapX*/;
                rcListBoxNew.top = rcStaticNew.top;
                rcListBoxNew.bottom = rcStaticNew.bottom/2;
                rcListBoxNew.right = rcListBoxNew.left + m_ListWidth;

                // 防止超出对话框右边界
                if (rcListBoxNew.right > nWidth - 4) {
                    rcListBoxNew.right = nWidth - 4;
                }

                //修复：确保ListBox有最小宽度
                int nMinListBoxWidth = 100;
                if (rcListBoxNew.Width() < nMinListBoxWidth) {
                    rcListBoxNew.left = max(rcListBoxNew.left, nWidth - nMinListBoxWidth - 4);
                    rcListBoxNew.right = nWidth - 4;
                }

                hDWP = DeferWindowPos(hDWP, pStaticR->m_hWnd, NULL,
                    rcListBoxNew.left, rcListBoxNew.top,
                    rcListBoxNew.Width(), rcListBoxNew.Height(),
                    SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);

                pStaticR->MoveWindow(&rcListBoxNew, FALSE);
            }

            //===================================================================
            // 3. 调整其他控件（位于STATIC左下方，与STATIC下框等距）
            //===================================================================
            for (const auto& ctrl : m_controls){
                CWnd* pCtrl = pDlg->GetDlgItem(ctrl.nID);
                if (pCtrl){
                    CRect rcCtrlNew = ctrl.rcInitial;

                    // Y轴：相对于STATIC底部下移
                    int nOffsetY = rcStaticNew.bottom - m_rcStaticInitial.bottom;
                    rcCtrlNew.top += nOffsetY;
                    rcCtrlNew.bottom += nOffsetY;

                    // X轴：保持相对于STATIC左边的距离
                    int nOffsetX = ctrl.rcInitial.left - m_rcStaticInitial.left;
                    rcCtrlNew.left = rcStaticNew.left + nOffsetX;
                    rcCtrlNew.right = rcCtrlNew.left + (ctrl.rcInitial.right - ctrl.rcInitial.left);

                    pCtrl->MoveWindow(&rcCtrlNew, FALSE);
                }
            }
        
        }
        //关键4：一次性提交所有窗口位置更新（原子操作）
        EndDeferWindowPos(hDWP);
    }
    catch (...)
    {
        // 异常处理
    }

    // 重新启用重绘
    //pDlg->UnlockWindowUpdate();
   // pDlg->SetRedraw(TRUE);

    // 关键：完全刷新整个对话框

    pDlg->InvalidateRect(NULL, TRUE);
   // pDlg->UpdateWindow();
}

#if 0
void AutoLayoutManager::SetListBoxMultiColumn(CWnd* pDlg, int nColumnWidth) {
    CListBox* pListBox = (CListBox*)pDlg->GetDlgItem(m_nListBoxCtrlID);
    if (!pListBox)
        return;
    m_nColumnWidth = nColumnWidth;

    //启用多列模式
    pListBox->ModifyStyle(0, LBS_MULTICOLUMN, SWP_FRAMECHANGED);

    pListBox->SendMessage(LB_SETCOLUMNWIDTH, (WPARAM)m_nColumnWidth, 0);
   std::cout << "设置ListBox列宽:" << m_nColumnWidth << std::endl;
}
#endif