#pragma once
#include <afxwin.h>
#include <string>


class CFileEdit :
    public CEdit
{

    DECLARE_DYNAMIC(CFileEdit)
public:
    CFileEdit();
    virtual ~CFileEdit();

protected:
    DECLARE_MESSAGE_MAP()

    afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);

    CString GetExePath();
    bool MakeDirs(const std::wstring& path);
};

