
// Capture_Img_Inference_ModleDlg.h: 头文件
//

#pragma once
#include <Windows.h>
#include <dbt.h>
#include <chrono>
#include <ctime>
#include <cstdio>
#include <afxwin.h>
#include <afxext.h>
#include <wingdi.h>
#include <gdiplus.h>

#include "CaptureImg.h"
#include "DlgBigPicture.h"
#include "Inference_Modle.h"
#include "FrameRate.h"
#include "DoubleBufferMat.h"
#include "CDialogIni.h"
#include "CFileEdit.h"
#include "TransparentPromptWnd.h"
#include "AutoLayout.h"
#include "MyLog.h"
#include "CStaticResult.h"
#include "myHalcon.h"



#pragma comment(lib, "Msimg32.lib")


#define WM_NEW_INFER_FRAME (WM_USER + 1002)


//struct MatchRoiInfo {
//	cv::Rect roi;
//	double angle;//角度
//};

struct MatchRoi {
	cv::Point2f center;
	cv::Rect roi;
	double angle;//角度
	bool valid = false;
	std::chrono::steady_clock::time_point ts;

	int frame_id = -1; // 产生该 ROI 的帧号
};


struct InferenceResult {
	std::vector<detect_result> boxes;//框列表

	int valid_frames = 0;	//还能显示多少帧
	bool reported = false;  //是否已报警

	std::chrono::steady_clock::time_point timestamp;	//推理时间
};


struct ControlInfo {
	CWnd* hWnd;
	CRect initRect;	//初始位置
};

struct OffsetInfo {
	int dx;	 // X 偏移
	int dy; // Y 偏移
	bool isList; // 是否为ListBox控件
};


// CCaptureImgInferenceModleDlg 对话框
class CCaptureImgInferenceModleDlg : public CDialogEx
{
// 构造
public:
	CCaptureImgInferenceModleDlg(CWnd* pParent = nullptr);	// 标准构造函数
	~CCaptureImgInferenceModleDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CAPTURE_IMG_INFERENCE_MODLE_DIALOG };
#endif

// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	DECLARE_MESSAGE_MAP()

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnSaveImageAccelerator();

	afx_msg void OnSize(UINT nType, int cx, int cy);
	//afx_msg BOOL OnEraseBkgnd(CDC* pDC);  // 添加背景擦除消息处理
	afx_msg void OnPaint();

	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg HCURSOR OnQueryDragIcon();
public:	
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedButtonBigpic();
	afx_msg void OnBnClickedButtonModle();
	afx_msg void OnBnClickedButtonFile();
	afx_msg void OnBnClickedButtonModle2();
	
	afx_msg void OnBnClickedCancel2();

	afx_msg void OnTimer(UINT_PTR nIDEvent);
	//afx_msg BOOL OnDeviceChange(UINT nEventType,DWORD_PTR dwData);//热插拔

	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnBnClickedButtonModle3();
	afx_msg void OnBnClickedButton3();
	afx_msg void OnBnClickedButton4();
	afx_msg void OnBnClickedButton5();
	afx_msg void OnBnClickedButtonIni();
	//afx_msg void OnEnChangeEditInip();

	afx_msg LRESULT OnNewInferFrame(WPARAM wParam, LPARAM lParam);
	//afx_msg void OnStnDblclickStaticPic();

	afx_msg void OnHelpAbout();
	afx_msg void OnFileExit();
	afx_msg void OnAccelSave();
	afx_msg void OnHelpExplain();

private:
	HMENU m_hMenu;
	CRect m_staticInitRect;                       // STATIC 原始位置大小
	std::vector<CWnd*> m_otherCtrls;              // 其他控件
	std::vector<CRect> m_otherInitRects;          // 其他控件初始矩形
	//std::vector<CPoint> m_offsetRB;               // 与 STATIC 右/下的偏移
	std::vector<OffsetInfo> m_offsets;               // 与 STATIC 距离差

	MyLog m_log; //日志

	AutoLayoutManager m_layoutManager;                 // 自动布局管理器
	BOOL m_bInLayout;  // 防止递归标志

	double m_scale = 1.0;                         // 放大倍数（1.0 ~ ?）
	CRect m_dlgInitRect;                          // 对话框初始尺寸

	CComboBox m_video;		//usb设备下拉框
	CListBox m_videoInfo;	//显示实时信息控件
	int m_videoInfoWidth;

	// 日志管理相关
	struct LogEntry
	{
		CString text;
		COLORREF color;
		int fontSize;
		CTime timestamp;
	};
	std::vector<LogEntry> m_logEntries;      //  存储日志
	std::mutex m_logMutex;                   //  线程同步
	int m_nMaxLogCount;                      //  最大日志数
	int m_nMaxTextWidth;                     //  最大文本宽度

	CString m_modleName;	//模型路径

	std::mutex m_frameMtx;
	
	// 定时器ID
	const UINT_PTR kTimerID = 1;

	std::chrono::steady_clock::time_point lastTime;//日志判断时间

	std::thread m_captureThread; //捕捉线程变量
	std::thread m_inferThread;//推理线程变量

	std::atomic<int> inferVersion{ 0 };
	std::atomic<int> uiLastInferVersion{ 0 };   // UI 上一次显示的版本
	std::chrono::steady_clock::time_point lastValidInferTime; // 上一次有效推理时间

	vector<cv::Mat> m_frameArr;
	int m_frameNum;
	
	InferenceResult lastValidResult; // 最近一次有效推理结果
	std::mutex resultMtxa;            // 推理线程与UI线程同步

	FrameRate m_fps; //用来显示当前帧率


	CStaticResult* m_pStaticResult;
	//CStatic m_StaticResult;//显示当前帧是否通过 static 控件 IDC_STATIC_RESULT
	ULONG_PTR m_gdiplusToken;
	Bitmap* m_pBmpResult;// 当前显示的 BMP（OK / NG）

	
	ResultState m_resultState = ResultState::TEST;
	

	static ResultState lastState;
public:
	CStatic m_picture; //显示视频流 static 控件 IDC_STATIC_PIC
	
	cv::Mat m_frameImg; //采集线程写，推理线程读
	cv::Mat m_inferResultImg; //推理线程写，UI线程读
	cv::Mat m_inferClone; //用来放大的
	std::mutex m_resultMtx;
	bool m_modleState = false;//推理线程运行条件判断

	CString m_curPath;//当前目录
/*------------------------------------------------------------------------------*/

public:
	void ShowMatOnStatic(const cv::Mat& img, int ctlID); //Mat->CImage
	void updateDeviceList();
	void InferenceThread();
	void destoryThread();
	void LoadIniParameter();
	void SetModlePath(CString path);
	void ShowInfoToUI(CString text);

	cv::Mat LoadImageFromResourceToMat(HMODULE hModule, int resID);

	double GetPrivateProfileDouble(CString lpAppName,CString lpKeyName,CString lpDefault,CString lpFileName);
	CString GetPrivateProfileCString(CString lpAppName, CString lpKeyName, CString lpDefault, CString lpFileName);

	//void AdjustLayout();// 放大/调整函数

	void SaveMatToJPG(const cv::Mat& img, const std::wstring& path);

	CString GetExePath();
	std::string WStringToUtf8(const wstring& wstr);
	bool MakeDirs(const std::wstring& path);//路劲目录不存在则创建

	void AddLog(CString text);//添加消息到ListBox
	void ClearLog();	//清空所有日志
	void ScrollListBoxToBottom();	//滚动到底部
	void AddLogWithColorAndSize(const CString& text, COLORREF color, int fontSize);

	void showResultBmpToUI(ResultState imgType);
	void showInferenceResultToUI(vector<detect_result>& inferenceRes);

	bool ROIRegoins(cv::Mat& frame, cv::Mat& roiImg, MatchRoi& roiInfo, cv::Mat& M);//裁剪ROI区域
	bool IsRoiAlive(const MatchRoi& roi, int curFrameId, int maxGap);//Roi是否有效
private:
	std::atomic<int> g_frameId{ 0 };//全局帧号

	MyHalcon* m_halcon = nullptr;
	bool match_ShapeState = false;

	std::mutex roiMtx;
	MatchRoi g_matchROI;
	CString m_shmPath;

	float tplW = 1250.0f;
	float tplH = 685.0f;

	CTransparentPromptWnd m_promptWnd;

	CaptureImg m_CaptureImg;
	vector<Resolution> m_Resolution; //分辨率数组

	DlgBigPicture* m_childDlg = nullptr;  //非模态对话框
	InferenceModle* m_yolov8_Modle = nullptr;
	
	CDialogIni* m_iniDlg; //模态对话框
	std::atomic<std::chrono::steady_clock::time_point> lastInferenceTime;

	CString m_iniPath;
	CString m_iniFilePath;
	CString m_picSavePath;//图片保存路径

	int m_time;//框的停留时间
	int m_class_count;//类别数量
	std::map<int, float> m_classConfidence;//各类的置信度
	std::map<int, CString> m_classExplain;//各类的置信度


	CFileEdit m_fileEditIni;  //继承CEdit

	CEdit m_modleCtrl;

	CBrush m_bgbrush;//背景刷子
	HACCEL m_hAccel;//快捷键

	CComboBox m_ResType;//分辨率下拉框
	
	// ====== 周期判断定时 ======
	static constexpr int JUDGE_INTERVAL_MS = 3033; // 3 秒
	static constexpr int TIMER_TICK_MS = 33;       // 你现在 UI 定时器的 tick

	int m_judgeCountdownMs = JUDGE_INTERVAL_MS;

	bool tmpImgTest = false;

public:
	afx_msg void OnBnClickedButtonIni2();
};
