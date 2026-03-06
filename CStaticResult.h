#pragma once
#include <gdiplus.h>
#include "resource.h"
using namespace Gdiplus;



enum class ResultState {
    TEST = 0,
    OK,
    NG
};



class CStaticResult : public CStatic
{
public:
    CStaticResult();
    CStaticResult(const CStaticResult&) = delete;
    CStaticResult& operator=(const CStaticResult&) = delete;
    virtual ~CStaticResult();

    //// 自定义 GDI+ 图片设置函数
    //void SetBitmap(Bitmap* pBmp);
    //void destroyVariablePoint();

    void show(ResultState type);


private:
    // 资源只加载一次
    Bitmap* m_bmpTEST = nullptr;
    Bitmap* m_bmpOK = nullptr;
    Bitmap* m_bmpNG = nullptr;

    Bitmap* m_curBmp = nullptr;

protected:

    afx_msg void OnPaint();
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg void OnSize(UINT nType,int cs,int cy);
    DECLARE_MESSAGE_MAP()
};
