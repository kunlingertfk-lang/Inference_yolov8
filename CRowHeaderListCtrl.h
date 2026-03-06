#pragma once
#include <afxcmn.h>
#include <vector>
#include <map>
#include <iostream>


class CInPlaceEdit;

#define IDC_INPLACE_EDIT	2000

class CRowHeaderListCtrl : public CListCtrl
{
public:
	CRowHeaderListCtrl();
	virtual ~CRowHeaderListCtrl();

	BOOL Init(); //初始化

	/*
		@ rowName：推理的类别名
		@ value：  推理的类别置信度
		@ explain：说明
	*/
	void AddRow(LPCWSTR rowName,LPCWSTR value, LPCWSTR explain);//添加行

	
	void DeleteFromIni(const CString& keyName);

	/*
		@ row：		第几行
		@ value：  推理的类别置信度
	*/
	void SetValue(int row, LPCWSTR value);//设置置信度下限

	/*
		@ row：		第几行
	*/
	CString GetValue(int row);//获取类别置信度

	/*
		@ iniPath：	ini文件路径
	*/
	void LoadFromIniFile(LPCWSTR iniPath);
	void SaveToIniFile(LPCWSTR iniPath);


	//void EditCell(int row, int col);
	void EditCell(int row, int col, int maxLen = 256,bool onlyNumber = false);
	
	//由编辑框回调
	void FinishEdit(bool save, const CString& text, int row, int col);


	//方向导航
	void MoveToCell(int row, int col);

	//cell color
	void SetCellColor(int row, int col, COLORREF textColor, COLORREF bkColor);

	void SetRowColor(int row, COLORREF bkColor); //设置每行背景颜色
	void SetColColor(int col, COLORREF bkColor); //设置每列背景颜色
	void SetCellColor(int row, int col, COLORREF bkColor); //设置每个单元格背景颜色
	void DeleteRow(int row);


protected:
	struct CellColor {
		COLORREF text; //文本字体颜色
		COLORREF bk;	//单元格背景颜色
	};
	std::map<CString, CellColor> m_colorMap;

	COLORREF m_defaultBKColor = RGB(120,140,120);

	std::map<int, COLORREF> m_rowBKColor; //一行的背景颜色
	std::map<int, COLORREF> m_colBKColor; //一列的背景颜色
	std::map<CString, COLORREF> m_cellBKColor; //单元格背景颜色


	DECLARE_MESSAGE_MAP()
	/*afx_msg void OnEditKillFocus();
	afx_msg void OnNMClick(NMHDR* pNMHDR, LRESULT* pResult);*/
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void DrawItem(LPDRAWITEMSTRUCT ds);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnMenuAddRow();
	afx_msg void OnMenuEditExplain();
	afx_msg void OnEditKillFocus();
	afx_msg void OnDeleteRow();

private:
	CEdit m_editCtrl;		//编辑框
	int m_editRow;			//行编辑框号
	int m_editCol;			//列编辑框号
	CString m_iniFilePath;	//ini文件路径

	int m_classCount;
	int m_newclassCount = 0;
	int m_newIndex = 0;

	bool m_headerHidden;	//是否隐藏头列表
};

