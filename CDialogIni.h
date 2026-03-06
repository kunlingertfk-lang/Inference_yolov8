#pragma once
#include "afxdialogex.h"

#include "CRowHeaderListCtrl.h"


// CDialogIni 对话框

class CDialogIni : public CDialogEx
{
	DECLARE_DYNAMIC(CDialogIni)

public:
	CDialogIni(CString iniFilePath, CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CDialogIni();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_INI };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()


private:
	CRowHeaderListCtrl m_paramList;

public:
	int ShowParamter();
	int SaveParamter();

	void AddRow(CString col0, CString col1, CString col2);

public:
	afx_msg void OnBnClickedButton1();
private:
	CListCtrl m_ListCtrl;
	CString m_iniFilePath;
};
