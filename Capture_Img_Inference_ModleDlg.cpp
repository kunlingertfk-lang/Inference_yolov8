
// Capture_Img_Inference_ModleDlg.cpp: 实现文件
//


#include "pch.h"
#include "framework.h"
#include "Capture_Img_Inference_Modle.h"
#include "Capture_Img_Inference_ModleDlg.h"
#include "afxdialogex.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CCaptureImgInferenceModleDlg 对话框



CCaptureImgInferenceModleDlg::CCaptureImgInferenceModleDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_CAPTURE_IMG_INFERENCE_MODLE_DIALOG, pParent)
	, m_modleName(_T(""))
	, m_iniPath(_T(""))
	, m_bInLayout(FALSE)
{
	m_hIcon = AfxGetApp()->LoadIcon(/*IDR_MAINFRAME*/IDI_ICON_LTY2);
}

//析构，销毁线程
CCaptureImgInferenceModleDlg::~CCaptureImgInferenceModleDlg()
{
	destoryThread();
}

void CCaptureImgInferenceModleDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_PIC, m_picture);
	DDX_Control(pDX, IDC_COMBO_VIDEO, m_video);
	DDX_Control(pDX, IDC_LIST_INFO, m_videoInfo);
	DDX_Text(pDX, IDC_EDIT_MOLDE, m_modleName);
	DDX_Text(pDX, IDC_EDIT_INIP, m_iniPath);
	DDX_Control(pDX, IDC_EDIT_INIP, m_fileEditIni);
	DDX_Control(pDX, IDC_EDIT_MOLDE, m_modleCtrl);
	DDX_Control(pDX, IDC_COMBO_RES, m_ResType);

	//DDX_Control(pDX, IDC_STATIC_RESULT, m_StaticResult);
}

BEGIN_MESSAGE_MAP(CCaptureImgInferenceModleDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_QUERYDRAGICON()
	ON_MESSAGE(WM_NEW_INFER_FRAME, &CCaptureImgInferenceModleDlg::OnNewInferFrame)
	ON_WM_CTLCOLOR()
	ON_COMMAND(ID_SAVE_PICTURE, &CCaptureImgInferenceModleDlg::OnSaveImageAccelerator)
	
	ON_WM_SIZE()
	ON_WM_PAINT()
	//ON_WM_ERASEBKGND()  // 添加背景擦除消息
	 
	ON_BN_CLICKED(IDOK, &CCaptureImgInferenceModleDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CCaptureImgInferenceModleDlg::OnBnClickedCancel)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_BIGPIC, &CCaptureImgInferenceModleDlg::OnBnClickedButtonBigpic)
	ON_BN_CLICKED(IDC_BUTTON_MODLE, &CCaptureImgInferenceModleDlg::OnBnClickedButtonModle)
	ON_BN_CLICKED(IDC_BUTTON_FILE, &CCaptureImgInferenceModleDlg::OnBnClickedButtonFile)
	ON_BN_CLICKED(IDC_BUTTON_MODLE2, &CCaptureImgInferenceModleDlg::OnBnClickedButtonModle2)
	ON_BN_CLICKED(IDC_BUTTON1, &CCaptureImgInferenceModleDlg::OnBnClickedButton1)
	//ON_WM_DEVICECHANGE()
	ON_BN_CLICKED(IDCANCEL2, &CCaptureImgInferenceModleDlg::OnBnClickedCancel2)
	ON_BN_CLICKED(IDC_BUTTON_MODLE3, &CCaptureImgInferenceModleDlg::OnBnClickedButtonModle3)
	ON_BN_CLICKED(IDC_BUTTON2, &CCaptureImgInferenceModleDlg::OnBnClickedButton2)
	ON_BN_CLICKED(IDC_BUTTON3, &CCaptureImgInferenceModleDlg::OnBnClickedButton3)
	
	//ON_STN_DBLCLK(IDC_STATIC_PIC, &CCaptureImgInferenceModleDlg::OnStnDblclickStaticPic)
	
	ON_COMMAND(ID_HELP_EXPLAIN, &CCaptureImgInferenceModleDlg::OnHelpExplain)
	ON_COMMAND(ID_EXE_ABOUT, &CCaptureImgInferenceModleDlg::OnHelpAbout)
	ON_COMMAND(ID_EXE_EXIT, &CCaptureImgInferenceModleDlg::OnFileExit)
	ON_COMMAND(ID_SAVE_PICTURE, &CCaptureImgInferenceModleDlg::OnAccelSave) // 如果你之前设置了快捷键
	
	ON_WM_DRAWITEM()
	ON_BN_CLICKED(IDC_BUTTON4, &CCaptureImgInferenceModleDlg::OnBnClickedButton4)
	ON_BN_CLICKED(IDC_BUTTON5, &CCaptureImgInferenceModleDlg::OnBnClickedButton5)
	ON_BN_CLICKED(IDC_BUTTON_INI, &CCaptureImgInferenceModleDlg::OnBnClickedButtonIni)
	ON_BN_CLICKED(IDC_BUTTON_INI2, &CCaptureImgInferenceModleDlg::OnBnClickedButtonIni2)
END_MESSAGE_MAP()


// CCaptureImgInferenceModleDlg 消息处理程序

//初始化对话框
BOOL CCaptureImgInferenceModleDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
#if 1
	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	
	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	// 执行此操作
	// 设置图标
	SetIcon(m_hIcon, TRUE);
	//m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON_LTY);
	SetIcon(m_hIcon, FALSE);

	SetWindowText(L"手动外观检测试");

	// TODO: 在此添加额外的初始化代码
	CMenu menu;
	if (menu.LoadMenu(IDR_MENU1))
	{
		SetMenu(&menu);
		m_hMenu = menu.Detach(); // 保存菜单句柄，防止局部变量被释放
	}

		/*暖白（柔和明亮）	250, 245, 235
		淡米黄（最护眼）	245, 235, 220
		暖灰（专业又温和）	235, 225, 215
		浅杏色（更暖一些）	255, 240, 225*/
	m_bgbrush.CreateSolidBrush(RGB(245, 235, 220));//背景颜色
		
	LONG style = GetWindowLong(m_hWnd, GWL_STYLE);
	style |= WS_SYSMENU;         // 系统菜单（包含关闭按钮）
	style |= WS_MINIMIZEBOX;     // 显示最小化按钮
	style |= WS_MAXIMIZEBOX;     // 显示最大化按钮
	style |= WS_THICKFRAME;      // ⭐ 允许调整窗口大小（最关键）
	SetWindowLong(m_hWnd, GWL_STYLE, style);
	SetWindowPos(NULL, 0, 0, 0, 0,
		SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);

	//m_picture.MoveWindow(0, 0, 800, 600);
	CRect rc;
	m_picture.GetClientRect(&rc);
	m_videoInfo.MoveWindow(rc.Width()+20, rc.Height()/2, 400, rc.Height() / 2);
	//m_StaticResult.MoveWindow(rc.Width() + 20, 0, 400, rc.Height() / 2);

	//刷新ListBox
	m_videoInfo.Invalidate();
	m_nMaxTextWidth = 0;  //ListBox文本初始化最大宽度

#endif

#if 1
	//枚举视频设备
	vector<string> videos_device = m_CaptureImg.all_Videos();
	for (int i = 0; i < videos_device.size(); i++) {
		m_video.AddString(CString(videos_device[i].c_str()));
	}
	m_video.SetCurSel(0);

	//获取分辨率种类，设置到下拉框
	m_Resolution = m_CaptureImg.GetResolutionType();
	for(auto &pt : m_Resolution){
		m_ResType.AddString(pt.type);
	}
	m_ResType.SetCurSel(0);

	m_modleState = false;
	m_frameArr.reserve(10);
	m_frameNum = 0;

	m_curPath = GetExePath();
	m_hAccel = LoadAccelerators(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_ACCELERATOR1));
	m_log.InitializeLogSystem(m_curPath + L"\\Log");
	m_log.LogInfo(_T("UI"), _T("对话框初始化完成"));

	// 获取对话框初始大小
	GetClientRect(&m_dlgInitRect);

	// STATIC 初始矩形
	m_picture.GetWindowRect(&m_staticInitRect);
	ScreenToClient(&m_staticInitRect);

	// 让 static 可点击
	//LONG style1 = GetWindowLong(m_picture.m_hWnd, GWL_STYLE);
	//style1 |= SS_NOTIFY;
	//SetWindowLong(m_picture.m_hWnd, GWL_STYLE, style1);

	// 初始化自动布局
   // IDC_STATIC_PIC: STATIC控件ID
   // IDC_LIST_INFO: ListBox控件ID
	m_layoutManager.Initialize(this, IDC_STATIC_PIC, IDC_LIST_INFO,IDC_STATIC_RESULT);

	
#endif

#if 1
	//初始化Halcon12
	m_halcon = new MyHalcon(this);
	


	// ---------------- GDI+ 初始化 ----------------
	// GDI+
	Gdiplus::GdiplusStartupInput input;
	GdiplusStartup(&m_gdiplusToken, &input, NULL);

	m_pStaticResult = new CStaticResult();
	m_pStaticResult->SubclassDlgItem(IDC_STATIC_RESULT, this);
	m_pStaticResult->MoveWindow(rc.Width() + 20, 0, 400, rc.Height() / 2);

	m_pStaticResult->show(ResultState::TEST);

	/*m_pBmpTEST = Gdiplus::Bitmap::FromResource(AfxGetResourceHandle(), MAKEINTRESOURCE(IDB_BITMAP_TEST));
	m_pStaticResult->SetBitmap(m_pBmpTEST);

	m_pBmpOK = Gdiplus::Bitmap::FromResource(AfxGetResourceHandle(), MAKEINTRESOURCE(IDB_BITMAP_OK));
	m_pBmpNG = Gdiplus::Bitmap::FromResource(AfxGetResourceHandle(), MAKEINTRESOURCE(IDB_BITMAP_NG));*/


#endif
	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

//重定义控件尺寸大小，跟随对话框尺寸改变
void CCaptureImgInferenceModleDlg::OnSize(UINT nType, int cx, int cy) {
	CDialogEx::OnSize(nType, cx, cy);
	if (m_bInLayout) return;

	m_bInLayout = TRUE;
	m_layoutManager.UpdateLayout(this, cx, cy);	// 更新布局
	m_bInLayout = FALSE;
}

// 添加这个函数来处理背景擦除
/*BOOL CCaptureImgInferenceModleDlg::OnEraseBkgnd(CDC* pDC)
{
	// 完全清除背景
	CRect rcClient;
	GetClientRect(&rcClient);

	// 用系统颜色填充整个客户区
	HBRUSH hBrush = ::CreateSolidBrush(::GetSysColor(COLOR_BTNFACE));
	::FillRect(pDC->GetSafeHdc(), &rcClient, hBrush);
	::DeleteObject(hBrush);

	return TRUE;  // 已处理背景，返回TRUE
}*/

HBRUSH CCaptureImgInferenceModleDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	if (nCtlColor == CTLCOLOR_DLG) {    // 对话框背景
		return (HBRUSH)m_bgbrush.GetSafeHandle();
	}
	if (nCtlColor == CTLCOLOR_STATIC) {// 静态文本文本也可以柔和一点（可选）
		pDC->SetBkMode(TRANSPARENT);
		return (HBRUSH)m_bgbrush.GetSafeHandle();
	}

	return hbr;
}

//处理快捷键（Accelerator）
BOOL CCaptureImgInferenceModleDlg::PreTranslateMessage(MSG* pMsg) {
	if (m_hAccel && ::TranslateAccelerator(m_hWnd, m_hAccel, pMsg))
		return TRUE;

	return CDialogEx::PreTranslateMessage(pMsg);
}

// Help -> Explain
void CCaptureImgInferenceModleDlg::OnHelpExplain()
{
	MessageBox(L"放大视频：左键双击图片;\n保存图片：Ctrl+s;点击保存按钮;\n先选择ini文件，在选择onnx文件\n", L"说明", MB_OK | MB_ICONINFORMATION);
}

// Help -> About
void CCaptureImgInferenceModleDlg::OnHelpAbout()
{
	MessageBox(L"Version 1.0\n作者: 琨灵", L"About", MB_OK | MB_ICONINFORMATION);
}

// File -> Exit
void CCaptureImgInferenceModleDlg::OnFileExit()
{
	EndDialog(0); // 关闭对话框
}

// Ctrl+S 或 File -> Save Image 已经绑定到按钮逻辑
void CCaptureImgInferenceModleDlg::OnAccelSave()
{
	SendMessage(WM_COMMAND, MAKEWPARAM(IDC_BUTTON2, BN_CLICKED),
		(LPARAM)GetDlgItem(IDC_BUTTON2)->m_hWnd);
}
/*----------------------------------------------------------------------*/
/*----------------------------------------------------------------------*/

void CCaptureImgInferenceModleDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成
void CCaptureImgInferenceModleDlg::OnPaint()
{

	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CCaptureImgInferenceModleDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CCaptureImgInferenceModleDlg::OnSaveImageAccelerator(){
	SendMessage(WM_COMMAND, MAKEWPARAM(IDC_BUTTON2, BN_CLICKED),
		(LPARAM)GetDlgItem(IDC_BUTTON2)->m_hWnd);
}


/*----------------------------------------------------------------------*/
/*----------------------------------------------------------------------*/


//开始打开摄像头
void CCaptureImgInferenceModleDlg::OnBnClickedOk()
{
	//TODO: 在此添加控件通知处理程序代码
	int videoId = m_video.GetCurSel();  //获取下拉框中设备选项
	if (videoId == CB_ERR) videoId = 0;
	
	if(!m_CaptureImg.isRunning())  
	{
		if (!m_CaptureImg.openVideo(videoId,1280,720)) {
			m_log.LogInfo(L"UI", L"摄像头打开失败");
			AfxMessageBox(L"摄像头打开失败"); //打开指定摄像头
			return;
		}
		m_captureThread = std::thread(&CaptureImg::captureThread, &m_CaptureImg);//开启捕捉线程
	}
	if (!match_ShapeState) {
		AddLog(L"未选择SHM模型匹配文件");
		AfxMessageBox(L"未选择SHM模型匹配文件,请先选择模型文件");
		return;
	}

	// 启动定时器显示画面
	SetTimer(1, 33, NULL);

	//显示到界面
	CString tipStr = L"已打开摄像头!";
	ShowInfoToUI(tipStr);
	AddLog(tipStr);
	m_log.LogInfo(L"UI", L"已打开摄像头");

	CString tmp = L"默认分辨率:1280*720 实际分辨率:" + m_CaptureImg.GetCurResolution();
	AddLog(tmp);
	m_log.LogInfo(L"UI", tmp);
}

//关闭视频
void CCaptureImgInferenceModleDlg::OnBnClickedCancel2()
{
	OnBnClickedButtonModle2();

	// TODO: 在此添加控件通知处理程序代码
	KillTimer(1);
	m_CaptureImg.stopCapture();

	destoryThread();

	//显示到界面
	CString tipStr = L"已关闭摄像头!";
	ShowInfoToUI(tipStr);
	AddLog(tipStr);
	m_log.LogInfo(L"UI", tipStr);
}

//关闭对话框
void CCaptureImgInferenceModleDlg::OnBnClickedCancel()
{
	// TODO: 在此添加控件通知处理程序代码
	KillTimer(1);
	destoryThread();
	m_log.LogInfo(_T("UI"), _T("对话框正在关闭"));
	m_log.ShutdownLogSystem();

	//if (!m_pStaticResult.m_pBmp) delete m_pStaticResult.m_pBmp;
	GdiplusShutdown(m_gdiplusToken);

	//出问题了在改，直接关闭框
	CDialogEx::OnCancel();
}

//消息处理
LRESULT CCaptureImgInferenceModleDlg::OnNewInferFrame(WPARAM wParam, LPARAM lParam) {
	/*int ver = inferVersion.load();
	if (ver != uiLastInferVersion.load())
	{
		uiLastInferVersion.store(ver);

		cv::Mat img = resultBuffer.DoubleBufferMat_Read();
		if (!img.empty())
			ShowMatOnStatic(img, IDC_STATIC_PIC);
	}*/

	return 0;
}

ResultState CCaptureImgInferenceModleDlg::lastState = ResultState::OK;

bool CCaptureImgInferenceModleDlg::IsRoiAlive(const MatchRoi& roi, int curFrameId, int maxGap)
{
	return roi.valid && (curFrameId - roi.frame_id <= maxGap);
}


//UI定时器
void CCaptureImgInferenceModleDlg::OnTimer(UINT_PTR nIDEvent)
{
	if (nIDEvent == 1) {
#if 1
		// ===== 周期倒计时 =====
		m_judgeCountdownMs -= TIMER_TICK_MS;
		bool judgeTimeUp = false;

		if (m_judgeCountdownMs <= 0)
		{
			judgeTimeUp = true;
			m_judgeCountdownMs += JUDGE_INTERVAL_MS; // 用 += 防漂移
		}

		// ===== 获取一帧图 =====
		
		cv::Mat frame = m_CaptureImg.doubleBuffer.DoubleBufferMat_Read();
		tmpImgTest = true;
		if (tmpImgTest) {
			frame = imread("D:\\image\\pic\\20251216\\20251216-104653-348.jpg");
			//tmpImgTest = !tmpImgTest;
		}
		else {
			frame = imread("D:/image/pic/屏蔽膜脏污/20251216-093932-056.jpg");
			//tmpImgTest = !tmpImgTest;
		}

		if (frame.empty()) return;
		Mat clo = frame.clone();
		m_frameImg = clo;
#endif
		{
			InferenceResult local;
			{
				std::lock_guard<std::mutex> lock(resultMtxa);
				local = lastValidResult;
			}
			//ResultState curState = (!local.boxes.empty() && local.valid_frames > 0) ? ResultState::NG : ResultState::OK;
			
			MatchRoi roi;
			{
				std::lock_guard<std::mutex> lock(roiMtx);
				roi = g_matchROI;
			}

			constexpr int ROI_MAX_FRAME_GAP = 30;  // 超过 30 帧就认为失效
			int curFrameId = g_frameId;
			bool roiAlive = IsRoiAlive(roi, curFrameId, ROI_MAX_FRAME_GAP);
			
			int okCnt = 0;
			int testCnt = 0;

			constexpr int OK_STABLE_FRAMES = 3;
			constexpr int TEST_STABLE_FRAMES = 3;

			ResultState curState;
			
			if(!local.boxes.empty() && local.valid_frames > 0){
				curState = ResultState::NG;//检测到模组NG
			}
			else if(local.boxes.empty()){
				curState = ResultState::OK;//检测到模组OK
			}
			if (!roiAlive /*&& local.boxes.empty()*/) {
				curState = ResultState::TEST;//没检测到模组TEST
			}

			//if (!roiAlive)
			//{
			//	testCnt++;
			//	okCnt = 0;
			//	if (testCnt >= TEST_STABLE_FRAMES)
			//		curState = ResultState::TEST;
			//}
			//else if (!local.boxes.empty() && local.valid_frames > 0)
			//{
			//	curState = ResultState::NG;
			//	okCnt = testCnt = 0;   // NG 一票否决
			//}
			//else // roiAlive && boxes empty
			//{
			//	okCnt++;
			//	testCnt = 0;
			//	if (okCnt >= OK_STABLE_FRAMES)
			//		curState = ResultState::OK;
			//}

			
			if (curState != lastState || judgeTimeUp) {
				if (curState == ResultState::NG){
					showInferenceResultToUI(local.boxes);
				}	
				else if (curState == ResultState::TEST) {
					AddLog(L"当前图片未检测到模组，等待放入模组。");
					m_log.LogInfo(L"OnTimer", L"当前图片未检测到模组，等待放入模组。");
				}
				else if (curState == ResultState::OK) {
					AddLog(L"当前图片不存在污点，检验OK。");
					m_log.LogInfo(L"OnTimer", L"当前图片不存在污点，检验OK。");
				}
				lastState = curState; // 更新状态
			}
			// 绘制框
			if (curState == ResultState::NG && !local.boxes.empty())
			{
				m_yolov8_Modle->draw_frame(frame, local.boxes);
				// 更新 valid_frames，写回共享结果
				{
					std::lock_guard<std::mutex> lk(resultMtxa);
					if (lastValidResult.valid_frames > 0)
						lastValidResult.valid_frames--;
				}
			}

			// 更新 Static 图片
			showResultBmpToUI(curState);
		}
		// 显示实时画面（叠加了框）
		ShowMatOnStatic(frame, IDC_STATIC_PIC);
	}
	CDialogEx::OnTimer(nIDEvent);
}

//推理线程
void CCaptureImgInferenceModleDlg::InferenceThread() {

	static int frameCount = 0;
	int N = 3; // 每 N 帧推理一次

	lastTime = std::chrono::steady_clock::now();
	while (m_modleState) {	
#if 1
		bool IsInference = (frameCount++ % N == 0);

		cv::Mat frame = m_CaptureImg.doubleBuffer.DoubleBufferMat_Read();
		int curFrameId = ++g_frameId;
		if (tmpImgTest) {
			frame = imread("D:\\image\\pic\\20251216\\20251216-104653-348.jpg");
			//tmpImgTest = !tmpImgTest;
		}
		else {
			frame = imread("D:/image/pic/屏蔽膜脏污/20251216-093932-056.jpg");
			//tmpImgTest = !tmpImgTest;
		}
		
		if (frame.empty()) {
			//可以放Test图片，暂定
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
			continue;
		}

		if (!IsInference) {
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
			continue;
		}
#endif

		if (1)
		{							
			if (frameCount % 5 == 0) {
				MatchRoiInfo rc_ROIInfo;
				bool matchOK = m_halcon->MatchAndDrawRectangle(frame, rc_ROIInfo, tplW, tplH);

				std::lock_guard<std::mutex> lock(roiMtx);
				if (matchOK) {
					g_matchROI.center = rc_ROIInfo.center;
					g_matchROI.roi = rc_ROIInfo.roi;
					g_matchROI.angle = rc_ROIInfo.angle;
					g_matchROI.valid = true;
					g_matchROI.ts = std::chrono::steady_clock::now();
					g_matchROI.frame_id = curFrameId; //记录来源帧

				}
				else {
					// 只有真正“匹配失败”才清空 ROI
					g_matchROI.valid = false;
				}
			}
		}


		MatchRoi roiInfo;
		cv::Mat roiImg, M;
		bool hasROI = ROIRegoins(frame, roiImg, roiInfo, M);
		/*if (!roiImg.empty()) {
			cv::imshow("aa", roiImg);
			waitKey(0);
			destroyWindow("aa");
		}*/
	
		
		if(!hasROI){
			roiImg = frame;
			roiInfo.roi = cv::Rect(0, 0, frame.cols, frame.rows);
			M = cv::Mat::eye(2, 3, CV_64F);
		}
			
		try {
			// -------- 推理 --------
			InferenceResult result;
			m_yolov8_Modle->detect(roiImg, result.boxes);
			result.valid_frames = 9;
			result.reported = false;
			result.timestamp = std::chrono::steady_clock::now();
			if(hasROI) {
				for (auto& box : result.boxes)
				{
					box.box.x += roiInfo.roi.x;
					box.box.y += roiInfo.roi.y;
				}

				//计算逆矩阵 rotated → 原图（逆仿射）
				cv::Mat M_inv;
				cv::invertAffineTransform(M, M_inv);

				auto mapPoint = [&](float x, float y) {
					cv::Point2f p;
					p.x = M_inv.at<double>(0, 0) * x +
						M_inv.at<double>(0, 1) * y +
						M_inv.at<double>(0, 2);
					p.y = M_inv.at<double>(1, 0) * x +
						M_inv.at<double>(1, 1) * y +
						M_inv.at<double>(1, 2);
					return p;
				};

				for (auto& box : result.boxes)
				{
					std::vector<cv::Point2f> pts = {
						{box.box.x, box.box.y},
						{box.box.x + box.box.width, box.box.y},
						{box.box.x + box.box.width, box.box.y + box.box.height},
						{box.box.x, box.box.y + box.box.height}
					};

					for (auto& p : pts)
						p = mapPoint(p.x, p.y);

					box.box = cv::boundingRect(pts);
				}	
			}
			{
				std::lock_guard<std::mutex> lk(resultMtxa);
				lastValidResult = result;
			}
		}
		catch (const std::exception& e) {
			AddLog(CString(CA2W(e.what())));
			cout << e.what() << endl;
		}
		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}
}

////裁剪ROI区域
//bool CCaptureImgInferenceModleDlg::ROIRegoins(cv::Mat& frame,cv::Mat& roiImg, MatchRoi& roiInfo, cv::Mat& M) {
//	{
//		std::lock_guard<std::mutex> lock(roiMtx);
//		roiInfo = g_matchROI;
//	}
//	//M = cv::Mat::eye(2, 3, CV_64F);  // 单位仿射（不旋转）
//	if (!roiInfo.valid || std::chrono::steady_clock::now() - roiInfo.ts > 200ms) {
//		return false;
//	}
//	if (!roiInfo.roi.empty()) {
//		double angle = roiInfo.angle * 180 / CV_PI;
//		cv::Point2f center = roiInfo.center;
//
//		// 反向旋转，把目标“拉正”
//		M = cv::getRotationMatrix2D(center, -angle+1, 1.0);
//
//		cv::Mat rotated;//仿射变换
//		cv::warpAffine(
//			frame,
//			rotated,
//			M,
//			frame.size(),
//			cv::INTER_LINEAR,
//			cv::BORDER_CONSTANT,
//			cv::Scalar(0, 0, 0)
//		);
//
//		cv::Rect roiRect(
//			int(center.x - tplW/2),
//			int(center.y - tplH/2),
//			int(tplW),
//			int(tplH)
//		);
//
//		//与原图的交集 防越界
//		roiRect &= cv::Rect(0, 0, frame.cols, frame.rows);
//		if (roiRect.area() <= 0)
//			return false;
//		roiImg = rotated(roiRect).clone();//获取ROI区域
//	}
//	else
//		roiImg = frame;
//	return true;
//}

bool CCaptureImgInferenceModleDlg::ROIRegoins(cv::Mat& frame, cv::Mat& roiImg, MatchRoi& roiInfo, cv::Mat& M) {
	{
		std::lock_guard<std::mutex> lock(roiMtx);
		roiInfo = g_matchROI;
	}

	// 1. 校验有效性 (200ms 超时)
	if (!roiInfo.valid || std::chrono::steady_clock::now() - roiInfo.ts > 200ms) {
		return false;
	}

	if (!roiInfo.roi.empty()) {
		// Halcon 弧度转 OpenCV 角度
		double angleDeg = roiInfo.angle * 180.0 / CV_PI;
		cv::Point2f center = roiInfo.center;

		// --- 核心优化逻辑 ---
		// 目标：我们希望旋转后的图像中心就是 (tplW/2, tplH/2)
		// 2. 创建变换矩阵 M
		// 我们先绕 center 旋转 -angle
		M = cv::getRotationMatrix2D(center, -angleDeg, 1.0);

		// 3. 修改矩阵 M 的平移部分，实现“旋转并移动到中心”
		// M.at<double>(0, 2) 是 X 方向平移，M.at<double>(1, 2) 是 Y 方向平移
		M.at<double>(0, 2) += (tplW / 2.0 - center.x);
		M.at<double>(1, 2) += (tplH / 2.0 - center.y);

		// 4. 只针对 ROI 大小进行变换，不处理全图
		// 这里的输出尺寸直接就是模板大小 (tplW, tplH)
		cv::warpAffine(
			frame,
			roiImg,
			M,
			cv::Size(int(tplW), int(tplH)),
			cv::INTER_LINEAR,
			cv::BORDER_CONSTANT,
			cv::Scalar(0, 0, 0)
		);
	}
	else {
		// 如果没有 ROI 信息，通常推理模型会因为输入尺寸不对而报错
		// 建议这里还是执行一个中心裁剪或 Resize
		roiImg = frame;
	}

	return true;
}

//将处理后的图像显示到控件中去
void CCaptureImgInferenceModleDlg::ShowMatOnStatic(const cv::Mat& img, int ctlID)
{
	if (img.empty()) return;

	// -------- 1. 推理处理（如开启模型） --------
	cv::Mat displayImg = img.clone();

	// -------- 2. 获取STATIC控件指针 --------
	CStatic* pWnd = (CStatic*)GetDlgItem(ctlID);
	if (!pWnd || !::IsWindow(pWnd->m_hWnd)) return;

	CRect rect;
	pWnd->GetClientRect(&rect); // 控件大小

	// 控件宽高
	int dstW = rect.Width();
	int dstH = rect.Height();
	if (dstW <= 0 || dstH <= 0) return;  // 防止异常

	// -------- 3. 计算等比例缩放 + 居中显示 --------
	float scale = min((float)dstW / displayImg.cols, (float)dstH / displayImg.rows);
	int newW = displayImg.cols * scale;
	int newH = displayImg.rows * scale;

	cv::Mat resized;
	cv::resize(displayImg, resized, cv::Size(newW, newH), 0, 0, cv::INTER_LINEAR);

	// 转 RGB（CImage 需要 RGB 顺序）//颜色变了
	//cv::cvtColor(resized, resized, cv::COLOR_BGR2RGB);

	// 居中偏移
	int dx = (dstW - newW) / 2;
	int dy = (dstH - newH) / 2;

	// -------- 4. 创建 CImage 用于绘制 --------
	CImage image;
	image.Create(newW, newH, 24);

	for (int y = 0; y < newH; y++)
		memcpy(image.GetPixelAddress(0, y), resized.ptr(y), newW * 3);

	// -------- 5. 使用双缓冲避免闪烁 --------
	CDC* pDC = pWnd->GetDC();      // 控件 DC
	if (!pDC) return;
	
	CDC memDC;                     // 内存 DC
	if (!memDC.CreateCompatibleDC(pDC)) {
		pWnd->ReleaseDC(pDC);
		return;
	}

	CBitmap bmp;
	if(!bmp.CreateCompatibleBitmap(pDC, dstW, dstH)){// 创建缓冲图层与控件同大小
		memDC.DeleteDC();
		pWnd->ReleaseDC(pDC);
		return;
	}
		
	CBitmap* oldBmp = memDC.SelectObject(&bmp);

	// 先把背景刷成黑色（避免白色背景）
	memDC.FillSolidRect(&rect, RGB(0, 0, 0));

	// 把图片画进内存 DC
	image.Draw(memDC, dx, dy);

	// 再一次性贴到控件（避免闪烁）
	pDC->BitBlt(0, 0, dstW, dstH, &memDC, 0, 0, SRCCOPY);

	// 释放资源
	memDC.SelectObject(oldBmp);
	bmp.DeleteObject();
	memDC.DeleteDC();
	pWnd->ReleaseDC(pDC);
	image.Destroy();
	// 保存以便非模态窗口大图播放等使用
	//m_image = image;
}

void CCaptureImgInferenceModleDlg::OnBnClickedButtonIni(){
	// TODO: 在此添加控件通知处理程序代码
	CString stytle = L"INI文件(*.ini)|*.ini|所有文件(*.*)|*.*||";

	CFileDialog iniDlg(TRUE,NULL,NULL,OFN_FILEMUSTEXIST,stytle,this);

	CString ini_path = m_curPath + L"\\DATA\\INI";
	wstring wstr(ini_path);
	MakeDirs(wstr);

	iniDlg.m_ofn.lpstrInitialDir = ini_path;
	if (iniDlg.DoModal() == IDOK) {
		CString tmp_path = iniDlg.GetPathName();

		m_iniPath = tmp_path;
		m_fileEditIni.SetWindowTextW(m_iniPath);
	}
	AddLog(L"已选择ini文件：" + m_iniPath);
	m_log.LogInfo(L"UI", L"已选择ini文件：" + m_iniPath);
}

//开个新对话框，实现大图片播放
void CCaptureImgInferenceModleDlg::OnBnClickedButtonBigpic()
{
	// TODO: 在此添加控件通知处理程序代码
	//创建一个新的非模态对话框，显示图片
	if (!m_childDlg || !::IsWindow(m_childDlg->GetSafeHwnd())) {
		m_childDlg = new DlgBigPicture(this);
		m_childDlg->Create(IDD_DIALOG_BIG, this);
		m_childDlg->SetWindowPos(nullptr,0,0,1280,720,0);
		m_childDlg->SetWindowTextW(L"bbb");
		m_childDlg->ModifyStyle(0, WS_THICKFRAME | WS_CAPTION | WS_SYSMENU);
		m_childDlg->ShowWindow(SW_SHOW);
	}
	else {
		m_childDlg->ShowWindow(SW_SHOWNORMAL);
		m_childDlg->SetForegroundWindow();
	}
	AddLog(L"打开大图框");
	m_log.LogInfo(L"UI", L"打开大图框");
	//模态对话框 会一直阻塞UI主线程，不适合视频显示，不会刷新控件
	//childDlg = new DlgBigPicture;
	//childDlg->DoModal();
	//实现图片显示
}


void CCaptureImgInferenceModleDlg::SetModlePath(CString path) {
	if (path.IsEmpty()) return;
	m_modleName = path;
	m_log.LogInfo(L"UI", L"设置模型路径：" + m_modleName);
	UpdateData(TRUE);
}

//创建目录 
bool CCaptureImgInferenceModleDlg::MakeDirs(const std::wstring& path)
{
	if (path.empty()) return false;

	std::wstring tmp = path;
	if (tmp.back() != L'\\')
		tmp += L'\\';

	size_t pos = 0;

	while ((pos = tmp.find(L'\\', pos + 1)) != std::wstring::npos)
	{
		std::wstring sub = tmp.substr(0, pos);

		// 跳过 “C:” 或 “D:” 这种盘符
		if (sub.length() > 2)
		{
			DWORD attr = GetFileAttributesW(sub.c_str());

			if (attr == INVALID_FILE_ATTRIBUTES)
			{
				// 目录不存在，尝试创建
				if (!CreateDirectoryW(sub.c_str(), NULL))
				{
					DWORD err = GetLastError();

					// 允许：目录已经存在
					if (err != ERROR_ALREADY_EXISTS)
					{
						// 创建失败
						return false;
					}
				}
			}
		}
	}

	return true;
}

//加载推理模型
void CCaptureImgInferenceModleDlg::OnBnClickedButtonModle()
{
	// TODO: 在此添加控件通知处理程序代码
	if (m_modleState) return;
	UpdateData(TRUE);
	if (!m_iniPath.IsEmpty())
		m_iniFilePath = m_iniPath;

	HMODULE hMod = AfxGetResourceHandle();
	if(!hMod){
		cout << "模块句柄为无效化" << endl;
		AddLog(L"模块句柄为无效化");
		m_log.LogError(L"module", L"模块句柄为无效化");
		return;
	}
	cv::Mat img = LoadImageFromResourceToMat(hMod, IDR_CHECKPICTURE);
	if (img.empty()) {
		cout << "图片资源加载失败" << endl;
		AddLog(L"图片资源加载失败");
		m_log.LogError(L"module", L"图片资源加载失败");
		return;
	}

	//cv::imshow("first",img);
	//cv::waitKey(0);

	CString tmp = m_modleName;
	if (m_modleName.IsEmpty()) {
		AfxMessageBox(L"请先选择onnx模型文件");
		return;
	}

	string modlePath = CW2A(tmp);
	m_yolov8_Modle = new InferenceModle(modlePath);  //初始化
	
	LoadIniParameter(); //加载INI文件参数
	m_yolov8_Modle->init(m_classConfidence, m_class_count); //传入INI文件参数的数组和类别个数
	//加载资源，获取类别数量
	if (!m_yolov8_Modle->GetClassNum(img)) {//模型类别数和ini类别数不一致
		AddLog(L"模型加载失败！！！模型类别数和ini类别数不一致");
		m_log.LogWarn(L"module", L"模型加载失败！！！模型类别数和ini类别数不一致");
		return;
	}

	m_modleState = true;
	m_inferThread = std::thread(&CCaptureImgInferenceModleDlg::InferenceThread, this);//开启线程

	//显示到界面
	CString tipStr = L"已成功加载模型!";
	ShowInfoToUI(tipStr);
	AddLog(tipStr);
	m_log.LogInfo(L"module", tipStr);
}

//选择推理模型并显示到编辑框
void CCaptureImgInferenceModleDlg::OnBnClickedButtonFile()
{
	// TODO: 在此添加控件通知处理程序代码
	CString filter = L"模型文件(*.pt;*.onnx)|*.pt;*.onnx|所有文件(*.*)|*.*||";

	CFileDialog fileDlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, filter, this);

	CString onnx_path = m_curPath + L"\\DATA\\ONNX\\";
	wstring wstr(onnx_path);
	MakeDirs(wstr);

	fileDlg.m_ofn.lpstrInitialDir = onnx_path;

	if (fileDlg.DoModal() == IDOK) {
		CString filePath = fileDlg.GetPathName();

		m_modleName = filePath;

		//写入ini文件便于下次加载直接显示
		//WritePrivateProfileString(L"ONNXFile", L"OnnxFile", m_modleName, m_iniFilePath);
		m_modleCtrl.SetWindowTextW(m_modleName);
		//UpdateData(FALSE);//更新到控件
	}
	AddLog(L"已选择模型：" + m_modleName);
	m_log.LogInfo(L"Module", L"已选择模型：" + m_modleName);
}

//关闭推理模型
void CCaptureImgInferenceModleDlg::OnBnClickedButtonModle2()
{
	// TODO: 在此添加控件通知处理程序代码
	m_modleState = false;

	if (m_inferThread.joinable())
		m_inferThread.join();

	Sleep(1000);
	if (m_yolov8_Modle) {
		delete m_yolov8_Modle;
		m_yolov8_Modle = nullptr;
	}

	//显示到界面
	CString tipStr = L"已关闭加载模型!";
	ShowInfoToUI(tipStr);
	AddLog(tipStr);
	m_log.LogInfo(L"UI", tipStr);
}

//点击跟新设备显示
void CCaptureImgInferenceModleDlg::OnBnClickedButton1()
{
	// TODO: 在此添加控件通知处理程序代码
	updateDeviceList();
}

//更新控件设备显示
void CCaptureImgInferenceModleDlg::updateDeviceList() {
	m_video.ResetContent();

	//UpdateData(FALSE);
	vector<string> videos_device = m_CaptureImg.all_Videos();
	for (int i = 0; i < videos_device.size(); i++) {
		m_video.AddString(CString(videos_device[i].c_str()));
	}
	m_video.SetCurSel(0);
}

//选取图片加载到控件
void CCaptureImgInferenceModleDlg::OnBnClickedButtonModle3()
{
	// TODO: 在此添加控件通知处理程序代码
	if (m_CaptureImg.isRunning()) return; //摄像头打开了，则该按键无效

	CString str = L"图片文件(*.jpg;*.png)|*.jpg;*.png|所有文件(*.*)|*.*||";
	CFileDialog fileDlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, str, this);
	CString filePath;
	if(fileDlg.DoModal() == IDOK) {
		filePath = fileDlg.GetPathName();
	}

	//获取图片路径
	string tmp = CW2A(filePath);
	Mat img = cv::imread(tmp);
	ShowMatOnStatic(img, IDC_STATIC_PIC);
	waitKey(0);
	
	//vector<string> pictures; //获取文件夹路径下的所有图片
	//cv::glob(tmp, pictures,false);
	////读取图片并显示
	//for (auto& pt : pictures) {
	//	Mat img = cv::imread(pt);
	//	ShowMatOnStatic(img, IDC_STATIC_PIC);
	//	waitKey(0);//按任意键显示下一张
	//}	
}

//获取当前exe路径
CString CCaptureImgInferenceModleDlg::GetExePath()
{
	wchar_t path[MAX_PATH] = { 0 };
	GetModuleFileName(NULL, path, MAX_PATH);

	CString exePath = path;
	int pos = exePath.ReverseFind('\\');
	if (pos != -1)
		exePath = exePath.Left(pos);

	return exePath;   // 返回: 例如 D:\MyApp\bin\Release
}

//保存当前帧为图片
void CCaptureImgInferenceModleDlg::OnBnClickedButton2() 
{
//	// TODO: 在此添加控件通知处理程序代码
//	if (m_frameImg.empty()) return;
//	CString curDir = GetExePath() + L"\\DATA\\Image\\";
//
//	CreateDirectoryW(curDir, NULL);
//
//	auto now = std::chrono::system_clock::now();
//	std::time_t t = std::chrono::system_clock::to_time_t(now);
//	std::tm local_tm;
//
//#ifdef _WIN32
//	localtime_s(&local_tm, &t);	//windows
//#else
//	localtime_r(&t, &local_tm); //linux
//#endif
//
//	std::cout << "当前时间: "
//		<< (local_tm.tm_year + 1900) << "-"
//		<< (local_tm.tm_mon + 1) << "-"
//		<< local_tm.tm_mday << " "
//		<< local_tm.tm_hour << ":"
//		<< local_tm.tm_min << ":"
//		<< local_tm.tm_sec << std::endl;
//
//	std::ostringstream oss;
//	oss << std::put_time(&local_tm, "%Y-%m-%d_%H-%M-%S") << ".jpg";
//
//	std::string fileName = oss.str();
//
//	// 拼接完整路径（wstring）
//	std::string s = CT2A(curDir);
//	s += fileName;
//	
//	if (!imwrite(s, m_frameImg)) {
//		std::cout << "保存图片失败" << endl;
//	}
//	else
//		std::cout << "保存图片成功" << endl;

	if (m_frameImg.empty()) return;

	MatchRoi roiInfo;
	cv::Mat roiImg, M;
	if (!ROIRegoins(m_frameImg, roiImg, roiInfo, M)) {
		roiImg = m_frameImg;
	}

	// 保存目录
	CString curDir;
	if (m_picSavePath.IsEmpty()) {
		curDir = GetExePath() + L"\\DATA\\Image\\";
	}
	else {
		curDir = m_picSavePath + L"\\";
	}
	
	//CreateDirectoryW(curDir, NULL);

	std::wstring wcurDir(curDir);
	MakeDirs(wcurDir);

	// 时间戳
	auto now = std::chrono::system_clock::now();
	std::time_t t = std::chrono::system_clock::to_time_t(now);
	std::tm local_tm;
	localtime_s(&local_tm, &t);

	wchar_t wFileName[256];
	wcsftime(wFileName, 256, L"%Y-%m-%d_%H-%M-%S.jpg", &local_tm);

	// 拼接完整路径
	std::wstring wsPath = wcurDir + wFileName;

	std::string s = WStringToUtf8(wsPath);

	if (!imwrite(s, roiImg)) {
		cout << "保存图片 " << s << " 失败" << endl;
	}
	else {
		cout << "保存图片 " << s << " 成功" << endl;
	}

	Sleep(1);
	int count = 0;
ff:
	{
		if (count++ > 10) {
			CString tipStr = CString(wFileName) + L"图片保存失败!";
			ShowInfoToUI(tipStr);
			AddLog(tipStr);
			m_log.LogInfo(L"UI", tipStr);
		}
		cv::Mat tmp_img = imread(s);
		if (!tmp_img.empty()) {
			CString tipStr = CString(wFileName) + L"图片保存成功!";
			ShowInfoToUI(tipStr);
			AddLog(tipStr);
			m_log.LogInfo(L"UI", tipStr);
		}
		else {
			Sleep(1);
			goto ff;
		}
	}

	// 保存
	//SaveMatToJPG(m_frameImg, wsPath);
}

std::string CCaptureImgInferenceModleDlg::WStringToUtf8(const wstring& wstr) {
	if (wstr.empty()) return std::string();

	int size_needed = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), NULL, 0, NULL, NULL);

	std::string strTo(size_needed, 0);
	WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), &strTo[0], size_needed, NULL, NULL);

	return strTo;
}

void CCaptureImgInferenceModleDlg::SaveMatToJPG(const cv::Mat& img, const std::wstring& path) {
	// 1. 编码成 jpg 到内存
	std::vector<uchar> buf;
	if (!cv::imencode(".jpg", img, buf))
	{
		wprintf(L"图像编码失败: %s\n", path.c_str());
		return;
	}

	// 2. 打开文件写入
	FILE* fp = nullptr;
	if (_wfopen_s(&fp, path.c_str(), L"wb") != 0 || !fp)
	{
		//wprintf(L"打开文件失败: %s\n", path.c_str());
		cout << "打开文件失败:" << path.c_str() << endl;
		return;
	}

	fwrite(buf.data(), 1, buf.size(), fp);
	fclose(fp);

	cout << "打开文件成功s:" << path.c_str() << endl;
	//wprintf(L"保存成功: %s\n", path.c_str());
}

//销毁线程，关闭摄像头
void CCaptureImgInferenceModleDlg::destoryThread() {
	// 1. 停止推理线程 和 捕捉线程
	m_CaptureImg.stopCapture();
	m_modleState = false;

	// 2. 等待线程安全退出
	if (m_captureThread.joinable())
		m_captureThread.join();

	if (m_inferThread.joinable())
		m_inferThread.join();

	// 3. 释放模型对象
	if (m_yolov8_Modle) {
		delete m_yolov8_Modle;
		m_yolov8_Modle = nullptr;
	}

	m_log.LogInfo(_T("captureThread"), _T("视频捕捉线程退出"));
	m_log.LogInfo(_T("inferThread"), _T("yolov8推理线程退出"));
}

//打开ini对话框
void CCaptureImgInferenceModleDlg::OnBnClickedButton3()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData(TRUE);
	if(!m_iniPath.IsEmpty())
		m_iniFilePath = m_iniPath;
	
	//模态创建
	m_iniDlg = new CDialogIni(m_iniFilePath);
	m_iniDlg->DoModal();
	m_log.LogInfo(L"UI", L"打开ini对话框");
}

//加载ini文件
void CCaptureImgInferenceModleDlg::LoadIniParameter() {
	CString festivalName = L"Time";
	WCHAR buf[256] = { 0 };
	GetPrivateProfileString(festivalName, L"time", L"2", buf, 256, m_iniFilePath);
	m_time = _wtoi(buf);

	CString className = L"ClassConfidence";
	GetPrivateProfileString(className, L"class_count", L"4", buf, 256, m_iniFilePath);
	m_class_count = wcstod(buf, nullptr);

	CString class_index;
	CString class_explain_index;
	double class_val = 0.0f;
	CString class_explain_val;

	for (int i = 0; i < m_class_count; i++) {
		class_index.Format(L"class_%d", i);
		class_explain_index.Format(L"class_explain_%d", i);
		/*GetPrivateProfileString(className, class_index, L"0.2", buf, 256, m_iniFilePath);
		class_val = wcstod(buf, nullptr);*/

		class_val = GetPrivateProfileDouble(className, class_index, L"0.2", m_iniFilePath);
		class_explain_val = GetPrivateProfileCString(L"ClassExplain", class_explain_index, L" ", m_iniFilePath);
		
		m_classConfidence[i] = class_val;
		m_classExplain[i] = class_explain_val;
	}
	m_log.LogInfo(L"UI", L"加载ini参数");
}

// 从资源（RCDATA）加载图像并返回 cv::Mat
// resID: 资源 ID (如 IDR_FIRSTPIC1)
// hModule: 模块句柄，通常传 AfxGetResourceHandle()
cv::Mat CCaptureImgInferenceModleDlg::LoadImageFromResourceToMat(HMODULE hModule, int resID) {
	//1.找资源（RT_RCDATA 或 L"RCDATA"）
 	HRSRC hResInfo = FindResource(hModule, MAKEINTRESOURCE(resID), RT_RCDATA);
	if (!hResInfo) {
		//找不到资源
		DWORD err = GetLastError();
		LPWSTR lpMsgBuf = nullptr;
		FormatMessageW(
			FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
			NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
			(LPWSTR)&lpMsgBuf, 0, NULL);
		if (lpMsgBuf) {
			wprintf(L"FindResource failed: %u: %s\n", err, lpMsgBuf);
			LocalFree(lpMsgBuf);
		}
		m_log.LogInfo(L"UI", L"从资源（RCDATA）加载图像");
		return cv::Mat();
	}

	//2.得到资源大小
	DWORD resSize = SizeofResource(hModule, hResInfo);
	if (resSize == 0) {
		return cv::Mat();
	}

	//3.加载资源到内存
	HGLOBAL hResData = LoadResource(hModule, hResInfo);
	if (!hResData) {
		return cv::Mat();
	}

	//4.锁定资源得到指针
	void* pRes = LockResource(hResData);
	if (!pRes) {
		return cv::Mat();
	}

	//5.把指针数据复制到 vector<uchar>
	const unsigned char* pBytes = static_cast<const unsigned char*>(pRes);
	std::vector<uchar> buffer;
	buffer.assign(pBytes, pBytes + resSize);

	//6.调用opencv解码
	cv::Mat img = cv::imdecode(buffer, cv::IMREAD_COLOR);// BGR color
	if (img.empty()) {
		//解码失败
		return cv::Mat();
	}

	return img;
}

//从ini中 CString 转 double
double CCaptureImgInferenceModleDlg::GetPrivateProfileDouble(CString lpAppName,CString lpKeyName,CString lpDefault,CString lpFileName) {
	WCHAR buf[256] = { 0 };
	GetPrivateProfileString(lpAppName, lpKeyName, lpDefault, buf, 256, lpFileName);
	double val = wcstod(buf,nullptr);
	return val;
}

CString CCaptureImgInferenceModleDlg::GetPrivateProfileCString(CString lpAppName, CString lpKeyName, CString lpDefault, CString lpFileName) {
	WCHAR buf[256] = { 0 };
	GetPrivateProfileString(lpAppName, lpKeyName, lpDefault, buf, 256, lpFileName);
	CString ret = CString(buf);
	return ret;
}

#if 0
//方案一 已被替代
//双击static控件 放大
void CCaptureImgInferenceModleDlg::OnStnDblclickStaticPic()
{
	// TODO: 在此添加控件通知处理程序代码
	m_scale += 0.4;
	if (m_scale > 2.7)
		m_scale = 1.0;

	AdjustLayout();
}

//自适应改变控件位置
void CCaptureImgInferenceModleDlg::AdjustLayout() {
	// 1. STATIC 新尺寸
	/*CRect newRect = m_staticInitRect;
	newRect.right = newRect.left + LONG(newRect.Width() * m_scale);
	newRect.bottom = newRect.top + LONG(newRect.Height() * m_scale);

	m_picture.MoveWindow(newRect);

	// 2. 其他控件位置保持与 STATIC 的右/下边距不变
	for (size_t i = 0; i < m_otherCtrls.size(); i++)
	{
		CRect rc = m_otherInitRects[i];
		CPoint off = m_offsetRB[i];

		// 新控件位置 = 靠着放大后的 STATIC
		if (m_otherCtrls[i]->m_hWnd == m_videoInfo.m_hWnd) 
			rc.MoveToXY(newRect.right + off.x, newRect.top + off.y);
		else
			rc.MoveToXY( off.x, newRect.bottom + off.y);
		m_otherCtrls[i]->MoveWindow(rc);
	}

	// 3. 对话框自动扩展，避免控件被挡
	int dlgW = max((long)m_dlgInitRect.Width(), newRect.right + 650);
	int dlgH = max((long)m_dlgInitRect.Height(), newRect.bottom + 380);


	//SWP_NOMOVE → 保留窗口当前位置 SWP_NOMOVE |
	//SWP_NOZORDER → 保留 Z 顺序
	SetWindowPos(NULL, 0, 0, dlgW, dlgH, SWP_NOZORDER); */

	//1)按比例缩放
	CRect newPicRect = m_staticInitRect;
	newPicRect.right = newPicRect.left + LONG(m_staticInitRect.Width() * m_scale);
	newPicRect.bottom = newPicRect.top + LONG(m_staticInitRect.Height() * m_scale);
	m_picture.MoveWindow(newPicRect);

	//2)子控件跟随布局
	for (int i = 0; i < m_otherCtrls.size(); i++) {
		CWnd* pCtrl = m_otherCtrls[i];
		OffsetInfo off = m_offsets[i];
		CRect rcCtrl;

		if (off.isList) {
			rcCtrl.left = newPicRect.right + off.dx;
			rcCtrl.top = newPicRect.top + off.dy;
			rcCtrl.bottom = newPicRect.bottom;
			rcCtrl.right = newPicRect.left + m_videoInfoWidth;
		}
		else{
			//--------------------------------------------
			// 普通控件：保持 STATIC 下方固定偏移
			//--------------------------------------------
			rcCtrl.left = newPicRect.left + off.dx;
			rcCtrl.top = newPicRect.bottom + off.dy;

			// 控件尺寸保持原状
			CRect rcOld = m_otherInitRects[i];
			rcCtrl.right = rcCtrl.left + rcOld.Width();
			rcCtrl.bottom = rcCtrl.top + rcOld.Height();
		}
		pCtrl->MoveWindow(rcCtrl);
	}
}

#endif

void CCaptureImgInferenceModleDlg::ShowInfoToUI(CString text) {
	CRect rect;
	GetClientRect(&rect);

	int x = rect.CenterPoint().x;
	int y = rect.top + 100;

	CString tipStr = text;
	m_promptWnd.ShowPrompt(this, tipStr, x, y);
}

//获取图片保存文件夹的路径
void CCaptureImgInferenceModleDlg::OnBnClickedButton4()
{
	// TODO: 在此添加控件通知处理程序代码
	CString tmpPath = GetExePath();

	//只打开文件夹，获取该路径 CFolderPickerDialog
	CFolderPickerDialog picDialog(tmpPath, 0, this);
	if (picDialog.DoModal() == IDOK) {
		m_picSavePath = picDialog.GetPathName();

		ShowInfoToUI(L"图片保存路径：" + m_picSavePath);
		AddLog(L"已选择图片保存路径：" + m_picSavePath);
		m_log.LogInfo(L"UI", L"已选择图片保存路径：" + m_picSavePath);
	}
}

//选择并设置图像分辨率
void CCaptureImgInferenceModleDlg::OnBnClickedButton5()
{
	// TODO: 在此添加控件通知处理程序代码
	//int index = m_ResType.GetCurSel();
	CString text;
	m_ResType.GetWindowTextW(text);
	m_CaptureImg.SetResolution(text);
	
	CString tmp = L"选择分辨率:"+ text + L" 实际分辨率:" + m_CaptureImg.GetCurResolution();
	AddLog(tmp);
	m_log.LogInfo(L"UI", tmp);
	//AddLog(L"选择分辨率选择分辨率选择分辨率选择分辨率选择分辨率选择分辨率");
}

//添加文本到ListBox
void CCaptureImgInferenceModleDlg::AddLog(CString text) {
	
	std::lock_guard<std::mutex> lock(m_logMutex);  //  线程安全
	m_videoInfo.AddString(text);

	//计算最长文字宽度 只计算新添加的文本宽度，而不是所有文本
	CString longest;
	CDC* pDC = m_videoInfo.GetDC();
	if (pDC) {
		CFont* pOldFont = pDC->SelectObject(m_videoInfo.GetFont());
		CSize sz = pDC->GetTextExtent(text);  // 只计算当前文本
		pDC->SelectObject(pOldFont);
		m_videoInfo.ReleaseDC(pDC);

		//  如果新文本比之前的最长文本更长，才更新滚动条
		if (sz.cx > m_nMaxTextWidth)
		{
			m_nMaxTextWidth = sz.cx;
			m_videoInfo.SetHorizontalExtent(m_nMaxTextWidth + 20);

			cout << "更新最大宽度:px = " << m_nMaxTextWidth << endl;
		}
	}
	ScrollListBoxToBottom();
}

//清空所有日志
void CCaptureImgInferenceModleDlg::ClearLog() {
	m_videoInfo.ResetContent();//清空所有项目
	m_nMaxTextWidth = 0;          // 重置最大宽度
	m_videoInfo.SetHorizontalExtent(0);
	m_log.LogInfo(L"UI", L"清空ListBox上的所有日志");
}

void CCaptureImgInferenceModleDlg::ScrollListBoxToBottom()
{
	int nCount = m_videoInfo.GetCount();
	if (nCount <= 0) return;

	//方案：设置选中项为最后一项，自动滚动
	m_videoInfo.SetCurSel(nCount - 1);

	//备选方案：直接设置顶部索引
	// int nVisibleCount = 10;  // 假设能显示10行
	// int nTopIndex = max(0, nCount - nVisibleCount);
	// m_videoInfo.SetTopIndex(nTopIndex);

	//TRACE("滚动到底部: 共%d条日志\n", nCount);
}

//===================================================================
//  核心函数：添加带颜色和大小的日志
//===================================================================
void CCaptureImgInferenceModleDlg::AddLogWithColorAndSize(
	const CString& text, COLORREF color, int fontSize)
{
	//std::lock_guard<std::mutex> lock(m_logMutex);  // ✅ 线程安全

	//  1. 创建日志条目
	LogEntry entry;
	entry.text = text;
	entry.color = color;
	entry.fontSize = fontSize;
	entry.timestamp = CTime::GetCurrentTime();

	//  2. 添加到内部存储
	m_logEntries.push_back(entry);

	//  3. 添加到 ListBox（显示为空字符串，自定义绘制时使用 m_logEntries）
	m_videoInfo.AddString(_T(""));

	//  4. 计算文本宽度并更新水平滚动条
	CDC* pDC = m_videoInfo.GetDC();
	if (pDC)
	{
		int nLogicalHeight = -MulDiv(fontSize, pDC->GetDeviceCaps(LOGPIXELSY), 72);

		LOGFONT lf = {};
		lf.lfHeight = nLogicalHeight;
		lf.lfWeight = FW_NORMAL;
		lf.lfCharSet = DEFAULT_CHARSET;
		lf.lfOutPrecision = OUT_DEFAULT_PRECIS;
		lf.lfClipPrecision = CLIP_DEFAULT_PRECIS;
		lf.lfQuality = DEFAULT_QUALITY;
		lf.lfPitchAndFamily = DEFAULT_PITCH;

		CFont font;
		font.CreateFontIndirect(&lf);

		CFont* pOldFont = pDC->SelectObject(&font);
		CSize sz = pDC->GetTextExtent(text);
		pDC->SelectObject(pOldFont);
		m_videoInfo.ReleaseDC(pDC);
		font.DeleteObject();

		//  更新最大宽度
		if (sz.cx > m_nMaxTextWidth)
		{
			m_nMaxTextWidth = sz.cx;
			m_videoInfo.SetHorizontalExtent(m_nMaxTextWidth + 20);
		}
	}

	//  5. 超过最大数量时，删除最旧的
	if ((int)m_logEntries.size() > m_nMaxLogCount)
	{
		m_videoInfo.DeleteString(0);
		m_logEntries.erase(m_logEntries.begin());

		TRACE("日志数量超过限制(%d)，已删除最旧的日志\n", m_nMaxLogCount);
	}

	//  6. 自动滚动到底部
	ScrollListBoxToBottom();

	TRACE("添加日志: %s (颜色RGB(%d,%d,%d), 大小%dpt)\n",
		CT2A(text), GetRValue(color), GetGValue(color), GetBValue(color), fontSize);
}



void CCaptureImgInferenceModleDlg::showResultBmpToUI(ResultState imgType) {

	if (m_resultState == imgType) return;


	switch (imgType) {
	case ResultState::TEST:
		m_pStaticResult->show(ResultState::TEST);
		m_resultState = ResultState::TEST;
		break;

	case ResultState::OK:
		m_pStaticResult->show(ResultState::OK);
		m_resultState = ResultState::OK;
		break;

	case ResultState::NG:
		m_pStaticResult->show(ResultState::NG);
		m_resultState = ResultState::NG;
		break;

	default:
		break;
	}
}


void CCaptureImgInferenceModleDlg::showInferenceResultToUI(vector<detect_result>& inferenceRes) {
	CString str;
	//str.Format(L"   ====================推理结果统计次数====================   ");
	//m_log.LogInfo(L"UI", str);
	for (int i = 0; i < inferenceRes.size(); i++) {
		int id = inferenceRes[i].classId;
		double confidence = inferenceRes[i].confidence;
		str.Format(L"当前图片存在污点[class_%d]%s，置信度为%lf", id, m_classExplain[id], confidence);
		AddLog(str);
		m_log.LogInfo(L"INFO", str);
	}
	m_log.LogInfo(L" ", L"");
}

 void CCaptureImgInferenceModleDlg::OnBnClickedButtonIni2()
{
	// TODO: 在此添加控件通知处理程序代码
	CString stytle = L"SHM文件(*.shm)|*.shm|所有文件(*.*)|*.*||";

	CFileDialog shmDlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, stytle, this);

	CString ini_path = m_curPath + L"\\DATA\\SHM";
	wstring wstr(ini_path);
	MakeDirs(wstr);

	shmDlg.m_ofn.lpstrInitialDir = ini_path;
	if (shmDlg.DoModal() == IDOK) {
		CString tmp_path = shmDlg.GetPathName();

		m_shmPath = tmp_path;
		//m_fileEditIni.SetWindowTextW(m_iniPath);
	}
	AddLog(L"已选择shm文件：" + m_shmPath);
	m_log.LogInfo(L"UI", L"已选择shm文件：" + m_shmPath);

	m_halcon->Init_ShapeMatch(CT2A(m_shmPath));
	match_ShapeState = true;

}
