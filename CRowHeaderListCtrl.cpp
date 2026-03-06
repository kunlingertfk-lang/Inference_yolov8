#include "pch.h"
#include "CRowHeaderListCtrl.h"
#include "CInPlaceEdit.h"


CRowHeaderListCtrl::CRowHeaderListCtrl()
{
    m_editRow = -1;
    m_editCol = -1;
    m_headerHidden = false;

}

CRowHeaderListCtrl::~CRowHeaderListCtrl()
{
}


BEGIN_MESSAGE_MAP(CRowHeaderListCtrl, CListCtrl)
    //ON_NOTIFY_REFLECT(NM_CLICK, &CRowHeaderListCtrl::OnNMClick)
    // ON_EN_KILLFOCUS(2017,&CRowHeaderListCtrl::OnEditKillFocus)
    ON_WM_LBUTTONDBLCLK()
    ON_WM_KEYDOWN()

    ON_WM_DRAWITEM()
    ON_WM_CONTEXTMENU()
    ON_COMMAND(2001, OnMenuEditExplain)
    ON_COMMAND(2002, OnMenuAddRow)
    ON_COMMAND(2003, &CRowHeaderListCtrl::OnDeleteRow)
    ON_CONTROL(EN_KILLFOCUS, IDC_INPLACE_EDIT, &CRowHeaderListCtrl::OnEditKillFocus)
   
END_MESSAGE_MAP()

//初始化
BOOL CRowHeaderListCtrl::Init() {
    // 设置扩展风格
    SetExtendedStyle(GetExtendedStyle() | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    ModifyStyle(0, LVS_OWNERDRAWFIXED); //开启自绘

    SetBkColor(RGB(0, 120, 120)); //设置没有内容的背景颜色，已有内容的不会被覆盖哦
    SetTextBkColor(RGB(120, 120, 120)); //设置已有每行每列的编辑框背景颜色
    SetTextColor(RGB(0, 0, 0));//设置字体颜色

    //插入三行表头
    InsertColumn(0, L"类名", LVCFMT_CENTER, 200);
    InsertColumn(1, L"置信度", LVCFMT_CENTER, 200);
    InsertColumn(2, L"说明", LVCFMT_CENTER, 400);

    // 隐藏真实表头
    if (GetHeaderCtrl()->GetSafeHwnd()) {
        GetHeaderCtrl()->ShowWindow(SW_HIDE);
        m_headerHidden = true;
    }

    return TRUE;
}

//添加行
void CRowHeaderListCtrl::AddRow(LPCWSTR rowName, LPCWSTR value, LPCWSTR explain)
{
    int row = InsertItem(GetItemCount(), rowName);
    SetItemText(row, 1, value);
    SetItemText(row, 2, explain);
}


void CRowHeaderListCtrl::OnDeleteRow() {
    int row = GetSelectionMark();
    if (row > 0) {
        DeleteRow(row);

        // 若需要删除后重新保存INI 自动保存
       if (!m_iniFilePath.IsEmpty()) 
            SaveToIniFile(m_iniFilePath);
    }
}

void CRowHeaderListCtrl::DeleteFromIni(const CString& keyName) {
    if (m_iniFilePath.IsEmpty() || keyName.IsEmpty()) {
        return;
    }

    CString SelectionName = L"NewClassExplain";

    //先将INI中的newClassExplain都删除
    int count = GetItemCount() - m_classCount - 1;
    CString name,explain;
    for (int i = 0; i < count; i++) {
        int r = m_classCount + 1 + i;

        name = GetItemText(r, 0);
        //explain = GetItemText(r, 2);

        WritePrivateProfileString(SelectionName, name, NULL, m_iniFilePath);
    }
    
    //WritePrivateProfileString(SelectionName, keyName, NULL, m_iniFilePath);
}

void CRowHeaderListCtrl::DeleteRow(int row) {
    if (row <= m_classCount || row > GetItemCount())
        return;
    
    CString keyName = GetItemText(row, 0);

    //删除INI信息
    DeleteFromIni(keyName);
    //删除界面
    DeleteItem(row);

    //重新布局下标id，更新到界面
    int count = GetItemCount() - m_classCount - 1;
    CString name, explain;
    for (int i = 0; i < count; i++) {
        int r = m_classCount + 1 + i;
        name = GetItemText(r, 0);
     
        name.Format(L"newClassExplain_%d", i);
        SetItemText(r, 0, name);
    }
}

//设置置信度下限  也就是第2列
void CRowHeaderListCtrl::SetValue(int row, LPCWSTR value) {
    SetItemText(row, 1, value);
}

//获取类别置信度
CString CRowHeaderListCtrl::GetValue(int row) {
    return GetItemText(row, 1);
}

//void CRowHeaderListCtrl::OnEditKillFocus() {
//    if (!m_editCtrl.GetSafeHwnd()) {
//        return;
//    }
//
//    CString newText;
//    m_editCtrl.GetWindowText(newText);
//
//    //保存到 ListCtrl
//    if (m_editRow >= 0 && m_editCol >= 0)
//        SetItemText(m_editRow, m_editCol, newText);
//
//    //销毁编辑控件
//    m_editCtrl.DestroyWindow();
//}
//
//void CRowHeaderListCtrl::OnNMClick(NMHDR* pNMHDR, LRESULT* pResult) {
//    *pResult = 0;
//}

//鼠标左键点击
void CRowHeaderListCtrl::OnLButtonDblClk(UINT nFlags, CPoint point) {
    LVHITTESTINFO hitInfo = { 0 };
    hitInfo.pt = point;
    int row = SubItemHitTest(&hitInfo);
    if (row != -1 && hitInfo.iSubItem == 1) {
        EditCell(row, 1);
    }
    CListCtrl::OnLButtonDblClk(nFlags, point);
}

//右键菜单事件
void CRowHeaderListCtrl::OnContextMenu(CWnd* pWnd, CPoint point) {
    CMenu menu;
    menu.CreatePopupMenu();

    //获取当前选择行
    int row = GetSelectionMark();

    if (row > 0) {
        menu.AppendMenu(MF_STRING,2001,L"编辑说明");
        menu.AppendMenu(MF_STRING, 2003, L"删除该行");
    }
    menu.AppendMenuW(MF_STRING, 2002, L"添加新行");

    menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, this);


}

//添加新的说明行
void CRowHeaderListCtrl::OnMenuAddRow() {
    int index = GetItemCount();
    CString new_index;
    new_index.Format(L"newClassExplain_%d", m_newclassCount++);

    int newRow = InsertItem(index, new_index);
    SetItemText(newRow, 1, L"");
    SetItemText(newRow, 2, L"");

    //允许编辑说明列
    EditCell(newRow, 2);
}

void CRowHeaderListCtrl::OnMenuEditExplain() {
    int row = GetSelectionMark();

    if (row < 0) {
        return;
    }

    // 说明列是第2列
    EditCell(row, 2);
}

//上下左右 tab 按键按下事件
void CRowHeaderListCtrl::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) {
    int row = GetSelectionMark();
    if (row < 0) { CListCtrl::OnKeyDown(nChar, 0, 0); return; }

    int col = 1; //默认只编辑第 1、2 列

    switch (nChar) {
    case VK_LEFT:  if (col > 0) MoveToCell(row, col - 1); return;
    case VK_RIGHT: if(col + 1 < GetHeaderCtrl()->GetItemCount()) MoveToCell(row, col + 1); return;
    case VK_UP:    if(row > 0) MoveToCell(row - 1, col); return;
    case VK_DOWN:  if (row + 1 < GetItemCount()) MoveToCell(row + 1, col); return;
    case VK_TAB:   MoveToCell(row ,col + 1); return;
    }
    CListCtrl::OnKeyDown(nChar, 0, 0);
}

//老版本
//void CRowHeaderListCtrl::EditCell(int row, int col) {
//    CRect rect;
//    GetSubItemRect(row, col, LVIR_LABEL, rect);
//
//    m_editRow = row;
//    m_editCol = col;
//
//    CString txt = GetItemText(row, col);
//  
//    m_editCtrl.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | ES_LEFT | ES_AUTOHSCROLL, rect, this, 2017);
//    m_editCtrl.SetFont(GetFont());
//    m_editCtrl.SetWindowTextW(txt);
//
//    m_editCtrl.SetFocus();
//    m_editCtrl.SetSel(0, -1);
//}z

//在单元格中创建编辑框
void CRowHeaderListCtrl::EditCell(int row, int col, int maxLen, bool onlyNumber) {
    // 禁止修改列 0（行名）
    if (col == 0)   return;

    CRect rect;
    GetSubItemRect(row, col, LVIR_LABEL, rect);
    CString txt = GetItemText(row, col);
    SetCellColor(row, col,RGB(255,0,0),RGB(0,0,255));
        
    //创建编辑框
    CInPlaceEdit* pEdit = new CInPlaceEdit(row, col, txt, this, maxLen, onlyNumber);
    pEdit->Create(WS_CHILD | WS_VISIBLE | ES_LEFT | ES_AUTOHSCROLL, rect, this, 2017);

    //继承字体
    CFont* pFont = GetFont();   //获取原本字体
    pEdit->SetFont(pFont);  //设置字体

    pEdit->SetWindowTextW(txt);//设置文本内容
    pEdit->SetSel(0, -1);
    pEdit->SetFocus();
}

void CRowHeaderListCtrl::OnEditKillFocus()
{
    // 编辑框失去焦点时，保存并销毁编辑框
    if (!m_editCtrl.GetSafeHwnd()) return;

    CString txt;
    m_editCtrl.GetWindowText(txt);

    int row = m_editRow;
    int col = m_editCol;

    // 保存修改
    FinishEdit(true, txt, row, col);
}

//方向导航 方向键导航核心代码
void CRowHeaderListCtrl::MoveToCell(int row, int col) {
    EditCell(row, col);
    SetItemState(row, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
}

//cell color 单元格颜色/字体高亮
void CRowHeaderListCtrl::SetCellColor(int row, int col, COLORREF textColor, COLORREF bkColor) {
    CString key;
    key.Format(L"%d-%d", row, col);

    m_colorMap[key] = { textColor ,bkColor };
    RedrawItems(row, row);
}

//设置每行背景颜色
void CRowHeaderListCtrl::SetRowColor(int row, COLORREF bkColor) {
    m_rowBKColor[row] = bkColor;
    RedrawItems(row, row);
}

//设置每列背景颜色
void CRowHeaderListCtrl::SetColColor(int col, COLORREF bkColor) {
    m_colBKColor[col] = bkColor;
    Invalidate();
}

//设置每个单元格背景颜色
void CRowHeaderListCtrl::SetCellColor(int row, int col, COLORREF bkColor) {
    CString key;
    key.Format(L"%d-%d", row, col);

    m_cellBKColor[key] = bkColor;
    RedrawItems(row, row);
}

void CRowHeaderListCtrl::DrawItem(LPDRAWITEMSTRUCT ds){
    CDC* dc = CDC::FromHandle(ds->hDC);


    int row = ds->itemID;
    int cols = GetHeaderCtrl()->GetItemCount();

    for (int col = 0; col < cols; col++) {
        
        COLORREF text = RGB(0, 0, 0);
        COLORREF bk = m_defaultBKColor;
    
        CString key;
        key.Format(L"%d-%d", row, col);
        if (m_cellBKColor.count(key)) {//1.单元格颜色
            bk = m_cellBKColor[key];
        } 
        else if (m_rowBKColor.count(row)) {//2.行颜色
            bk = m_rowBKColor[row];
        }
        else if (m_colBKColor.count(col)) {//3.列颜色
            bk = m_colBKColor[col];
        }
        //************绘制************
        CRect rc;
        if(col == 0)
            GetSubItemRect(row, col, LVIR_BOUNDS, rc);
        else
            GetSubItemRect(row, col, LVIR_LABEL, rc);
        dc->FillSolidRect(rc, bk);//填充背景

        CString txt = GetItemText(row, col);
        dc->SetBkMode(TRANSPARENT); //设置文本
        dc->SetTextColor(text);
        if(col == 0)
            dc->DrawText(txt, rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        else
            dc->DrawText(txt, rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    }

}

//-----------------------INI文件加载----------------------------------

//加载ini文件信息
void CRowHeaderListCtrl::LoadFromIniFile(LPCWSTR iniPath) {
    m_iniFilePath = iniPath;

    WCHAR buf_val[256] = { 0 };
    WCHAR buf_explain[256] = { 0 };
    CString rowName = L"time";
    CString explain = L"time_explain";

    int row = InsertItem(GetItemCount(), L"time");//插入时间行
    GetPrivateProfileStringW(L"Time", rowName, L"", buf_val, 256, iniPath); //获取值
    GetPrivateProfileStringW(L"Time_explain", explain, L"", buf_explain, 256, iniPath); //获取说明
    SetItemText(row, 1, buf_val);     SetItemText(row, 2, buf_explain);//设置值和说明

    rowName.Format(L"class_count");//获取类别数
    GetPrivateProfileStringW(L"ClassConfidence", rowName, L"", buf_val, 256, iniPath);
    m_classCount = _wtoi(buf_val);

    for (int i = 0; i < m_classCount; i++) {
        rowName.Format(L"class_%d", i);
        explain.Format(L"class_explain_%d", i);
        GetPrivateProfileStringW(L"ClassConfidence", rowName, L"", buf_val, 256, iniPath);
        GetPrivateProfileStringW(L"ClassExplain", explain, L"", buf_explain, 256, iniPath);

        row = InsertItem(GetItemCount(), rowName);
        SetItemText(row, 1, buf_val);
        SetItemText(row, 2, buf_explain);
    }

    rowName.Format(L"newclass_count");//获取类别数
    GetPrivateProfileStringW(L"NewClassExplain", rowName, L"", buf_val, 256, iniPath);
    m_newclassCount = _wtoi(buf_val);

    for (int i = 0; i < m_newclassCount; i++) {
        explain.Format(L"newClassExplain_%d", i);
        GetPrivateProfileStringW(L"NewClassExplain", explain, L"", buf_explain, 256, iniPath);

        row = InsertItem(GetItemCount(), explain);
        SetItemText(row, 1, L"");
        SetItemText(row, 2, buf_explain);
    }

}

void CRowHeaderListCtrl::FinishEdit(bool save, const CString& text, int row, int col) {
    if (save) {
        SetItemText(row, col, text);
    }
}

void CRowHeaderListCtrl::SaveToIniFile(LPCWSTR iniPath) {

    CString rowName = GetItemText(0, 0);
    CString value = GetItemText(0, 1);
    CString explain = GetItemText(0, 2);
    WritePrivateProfileStringW(L"Time", rowName, value, iniPath);

    m_newclassCount = 0;
    int rowCount = GetItemCount();
    for (int i = 1; i < rowCount; i++) {
        rowName = GetItemText(i, 0);
        value = GetItemText(i, 1);
        explain = GetItemText(i, 2);

        if (rowName.Left(3) == L"new") {
            WritePrivateProfileStringW(L"NewClassExplain", rowName, explain, iniPath);
            m_newclassCount++;
        }
        else {
            CString explain_name;
            explain_name.Format(L"class_explain_%d", i-1);
          
            WritePrivateProfileStringW(L"ClassExplain", explain_name, explain, iniPath);
            WritePrivateProfileStringW(L"ClassConfidence", rowName, value, iniPath);
        }   
    }

    rowName.Format(L"newclass_count");//写入新增个数
    value.Format(L"%d", m_newclassCount);
    WritePrivateProfileStringW(L"NewClassExplain", rowName, value, iniPath);
}



