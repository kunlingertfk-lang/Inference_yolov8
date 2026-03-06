// DlgBigPicture.cpp: 实现文件
//

#include "pch.h"
#include "Capture_Img_Inference_Modle.h"
#include "afxdialogex.h"
#include "DlgBigPicture.h"

#include "Capture_Img_Inference_ModleDlg.h"


// DlgBigPicture 对话框

IMPLEMENT_DYNAMIC(DlgBigPicture, CDialogEx)

DlgBigPicture::DlgBigPicture(CCaptureImgInferenceModleDlg* parentDlg, CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_BIG, pParent)
{
	m_parentDlg = parentDlg;
}

DlgBigPicture::~DlgBigPicture()
{
}

void DlgBigPicture::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_CHILD, m_pictureChild);
}


BEGIN_MESSAGE_MAP(DlgBigPicture, CDialogEx)
	ON_BN_CLICKED(IDCANCEL, &DlgBigPicture::OnBnClickedCancel)
	ON_WM_MOUSEWHEEL()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()

	ON_WM_TIMER()
	ON_WM_PAINT()
	
END_MESSAGE_MAP()


// DlgBigPicture 消息处理程序

//执行
BOOL DlgBigPicture::OnInitDialog() {
	CDialogEx::OnInitDialog();
	m_pictureChild.ModifyStyle(0, SS_NOTIFY);
	SetTimer(2, 30, NULL);// 30ms刷新大图
	
	return true;
}

//画图
void DlgBigPicture::OnPaint() {
	CPaintDC dc(this);
	DrawImage();
}

//定时器
void DlgBigPicture::OnTimer(UINT_PTR nIDEvent) {
	if (nIDEvent == 2) {
		Invalidate(FALSE); //请求重绘，不闪烁
	}
	CDialogEx::OnTimer(nIDEvent);
}

void DlgBigPicture::myDestroy() {
	KillTimer(2);
}

//画图函数
void DlgBigPicture::DrawImage() {
	if (!IsWindow(m_hWnd)) return; //当前窗口必须存在

	if (!m_parentDlg) return;	//父窗口也必须存在
	if (m_parentDlg->m_modleState) {
		std::lock_guard<std::mutex> lock(m_parentDlg->m_resultMtx);
		img = m_parentDlg->m_frameImg.clone();//推理图
	}
	else {
		img = m_parentDlg->m_frameImg.clone();//原图
	}

	if (img.empty()) return; //图像必须有效

	
	CStatic* pWnd = (CStatic*)GetDlgItem(IDC_STATIC_CHILD); //控件句柄
	if (!pWnd) return;

	CRect rect;
	pWnd->GetClientRect(&rect); //控件尺寸

	//进行更改之后的图
	cv::resize(img, m_imgC, cv::Size(), m_zoomScale, m_zoomScale, cv::INTER_LINEAR);
	
	int dstW = rect.Width();
	int dstH = rect.Height();

	int dx = (dstW - m_imgC.cols) / 2 + m_offset.x;
	int dy = (dstH - m_imgC.rows) / 2 + m_offset.y;

	CImage image;
	image.Create(m_imgC.cols, m_imgC.rows, 24);
	for (int y = 0; y < m_imgC.rows; y++)
		memcpy(image.GetPixelAddress(0, y), m_imgC.ptr(y), m_imgC.cols * 3);

	CDC* pDC = pWnd->GetDC();      // 控件 DC
	CDC memDC;                     // 内存 DC
	memDC.CreateCompatibleDC(pDC);

	CBitmap bmp;
	bmp.CreateCompatibleBitmap(pDC, dstW, dstH); // 创建缓冲图层与控件同大小
	CBitmap* oldBmp = memDC.SelectObject(&bmp);

	// 先把背景刷成黑色（避免白色背景）
	memDC.FillSolidRect(&rect, RGB(255, 255, 255));
	image.Draw(memDC, dx, dy);

	// 再一次性贴到控件（避免闪烁）
	pDC->BitBlt(0, 0, dstW, dstH, &memDC, 0, 0, SRCCOPY);

	// 释放资源
	

	memDC.SelectObject(oldBmp);
	bmp.DeleteObject();
	memDC.DeleteDC();
	pWnd->ReleaseDC(pDC);


	/*HDC hdc = ::GetDC(pWnd->m_hWnd);
	image.Draw(hdc, 0, 0);
	::ReleaseDC(pWnd->m_hWnd, hdc);*/
}

//退出
void DlgBigPicture::OnBnClickedCancel()
{
	// TODO: 在此添加控件通知处理程序代码
	CDialogEx::OnCancel();
}

//滚轮缩放
BOOL DlgBigPicture::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt) {
	if (zDelta > 0) 
		m_zoomScale *= 1.1; //放大
	else 
		m_zoomScale /= 1.1; //缩小

	if (m_zoomScale < 0.1) m_zoomScale = 0.1;
	if (m_zoomScale > 10) m_zoomScale = 10;

	DrawImage();
	return true;
}


//鼠标移动
void DlgBigPicture::OnMouseMove(UINT nFlags, CPoint point) {
	if (m_dragging) {
		CPoint delta = point - m_lastPoint;
		m_offset += delta;
		m_lastPoint = point;
		DrawImage();
	}
}

//左键按下
void DlgBigPicture::OnLButtonDown(UINT nFlags, CPoint point) {
	m_dragging = true;
	m_lastPoint = point;
	SetCapture();
	//cout << "左键按下" << endl;
}

//左键抬起
void DlgBigPicture::OnLButtonUp(UINT nFlags, CPoint point) {
	m_dragging = false;
	ReleaseCapture();
	//cout << "左键抬起" << endl;
}