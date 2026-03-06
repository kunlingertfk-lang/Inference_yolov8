#pragma once
#include "afxdialogex.h"
#include <opencv2/opencv.hpp>

// DlgBigPicture 对话框

class CCaptureImgInferenceModleDlg;//前向声明主窗口类


class DlgBigPicture : public CDialogEx
{
	DECLARE_DYNAMIC(DlgBigPicture)

public:
	DlgBigPicture(CCaptureImgInferenceModleDlg *parentDlg = nullptr,CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~DlgBigPicture();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_BIG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();

	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);



	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedCancel();
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);//鼠标滚轮放大缩小
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);//鼠标移动
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);//左键按下
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);//左键抬起



	void DrawImage();
	void myDestroy();
public:
	cv::Mat img;//原图
	cv::Mat m_imgC;//进行改变之后的图
	CCaptureImgInferenceModleDlg* m_parentDlg = nullptr;//用来访问主窗口
	CStatic m_pictureChild;

	double m_zoomScale = 1.0;//初始缩放比例
	CPoint m_offset = { 0,0 }; // 平移偏移量
	CPoint m_lastPoint; // 拖拽记录
	bool m_dragging = false;
};
