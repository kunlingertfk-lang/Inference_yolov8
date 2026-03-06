#pragma once
#include <afxwin.h>


class CRowHeaderListCtrl;//Ç°ÏîÉùÃ÷


class CInPlaceEdit : public CEdit
{
public:
	CInPlaceEdit(int row, int col, const CString& initText, CRowHeaderListCtrl* pList,
		int maxLen = 256, bool onlyNumber = false);

protected:
	int m_row;
	int m_col;
	CString m_initText;
	CRowHeaderListCtrl* m_pList;
	int m_maxLen;
	bool m_onlyNumber;
	
	BOOL PreTranslateMessage(MSG* pMsg) override;
	void PostNcDestroy() override;

	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);

	DECLARE_MESSAGE_MAP()
};

