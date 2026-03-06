#include "pch.h"
#include "CInPlaceEdit.h"
#include "CRowHeaderListCtrl.h"


BEGIN_MESSAGE_MAP(CInPlaceEdit,CEdit)
	ON_WM_KILLFOCUS()
	ON_WM_CHAR()
END_MESSAGE_MAP()


CInPlaceEdit::CInPlaceEdit(int row, int col, const CString& initText,
	CRowHeaderListCtrl* pList, int maxLen, bool onlyNumber)
	:m_row(row), m_col(col), m_initText(initText), m_pList(pList),
	m_maxLen(maxLen), m_onlyNumber(onlyNumber)
{
}

BOOL CInPlaceEdit::PreTranslateMessage(MSG* pMsg) {
	if (pMsg->message == WM_KEYDOWN) {
		if (pMsg->wParam == VK_RETURN) {//保存
			CString text;
			GetWindowText(text);

			m_pList->FinishEdit(true, text, m_row, m_col);
			DestroyWindow();

			return TRUE;
		}
		if (pMsg->wParam == VK_ESCAPE) {//取消s
			m_pList->FinishEdit(false, m_initText, m_row, m_col);
			DestroyWindow();
			return TRUE;
		}
	}
	return CEdit::PreTranslateMessage(pMsg);
}

void CInPlaceEdit::OnKillFocus(CWnd* pNewWnd) {
	CEdit::OnKillFocus(pNewWnd);

	CString text;
	GetWindowText(text);
	m_pList->FinishEdit(true, text, m_row, m_col);

	DestroyWindow();
}


void CInPlaceEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) {
	if (m_onlyNumber) {
		if (!(nChar >= '0' && nChar <= '9') && nChar != VK_BACK && nChar != VK_ESCAPE) {
			return;//阻止非数字输入
		}
	}

	CString text;
	GetWindowText(text);
	if (text.GetLength() >= m_maxLen && nChar != VK_BACK) {
		return; //限制长度
	}

	CEdit::OnChar(nChar, nRepCnt, nFlags);
}

void CInPlaceEdit::PostNcDestroy() {
	delete this;
}