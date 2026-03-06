// CDialogIni.cpp: 实现文件
//

#include "pch.h"
#include "Capture_Img_Inference_Modle.h"
#include "afxdialogex.h"
#include "CDialogIni.h"


// CDialogIni 对话框

IMPLEMENT_DYNAMIC(CDialogIni, CDialogEx)

CDialogIni::CDialogIni(CString iniFilePath,CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_INI, pParent), m_iniFilePath(iniFilePath)
{

}

CDialogIni::~CDialogIni()
{
}

void CDialogIni::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	//DDX_Control(pDX, IDC_LIST1, m_ListCtrl);
	//DDX_Control(pDX, IDC_LIST_PARAM, m_paramList);
}


BEGIN_MESSAGE_MAP(CDialogIni, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON1, &CDialogIni::OnBnClickedButton1)
END_MESSAGE_MAP()


BOOL CDialogIni::OnInitDialog() {
	CDialogEx::OnInitDialog();

	CRect rc(20, 20, 20 + 800, 20 + 600);

	m_paramList.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | LVS_REPORT, rc, this, IDC_LIST_PARAM);
	//m_paramList.ModifyStyle(0, LVS_OWNERDRAWFIXED); //开启自绘

	m_paramList.Init();//初始化 

	m_paramList.SetColColor(0, RGB(200, 230, 100));   // 第二列淡橘色
	m_paramList.SetColColor(1, RGB(250, 230, 200));   // 第二列淡橘色
	m_paramList.SetColColor(2, RGB(100, 230, 200));   // 第二列淡橘色
	
	ShowParamter();
	return true;
}



// CDialogIni 消息处理程序

int CDialogIni::ShowParamter() {
	//CString iniFilePath = L"D:/Test/WORK/Capture_Img_Inference_Modle/INI/info.ini";
	/*WCHAR buf[256] = { 0 };
	CString classConfidence = L"Time";
	GetPrivateProfileString(classConfidence, L"time", L"1", buf, 256, iniFilePath);
	AddRow(L"框的滞留时间", buf, L"框在实时视频流上的显示时间");
	
	classConfidence = L"ClassConfidence";
	GetPrivateProfileString(classConfidence, L"bianixng", L"0.2", buf, 256, iniFilePath);
	AddRow(L"bianixng", buf, L"龙骨变形的下限置信度");
	
	GetPrivateProfileString(classConfidence, L"yiwu", L"0.2", buf, 256, iniFilePath);
	AddRow(L"yiwu", buf, L"龙骨区异物的下限置信度");

	GetPrivateProfileString(classConfidence, L"zangwu", L"0.2", buf, 256, iniFilePath);
	AddRow(L"zangwu", buf, L"周边脏污的下限置信度");*/
	m_paramList.LoadFromIniFile(m_iniFilePath);
	return true;
}

//暂时没用到
int CDialogIni::SaveParamter() {

	CString iniFilePath = L"D:/Test/WORK/Capture_Img_Inference_Modle/INI/info.ini";
	
	CString classConfidence = L"Time";
	WritePrivateProfileString(classConfidence, L"time", L"2", iniFilePath);

	classConfidence = L"ClassConfidence";
	WritePrivateProfileString(classConfidence, L"bianixng", L"0.3", iniFilePath);
	WritePrivateProfileString(classConfidence, L"yiwu", L"0.3", iniFilePath);
	WritePrivateProfileString(classConfidence, L"zangwu", L"0.3", iniFilePath);

	return true;
}

//没用到
void CDialogIni::AddRow(CString col0, CString col1, CString col2) {
	int row = m_ListCtrl.InsertItem(m_ListCtrl.GetItemCount(), col0);
	m_ListCtrl.SetItemText(row, 1, col1);
	m_ListCtrl.SetItemText(row, 2, col2);
}



/*******************************************************************/

void CDialogIni::OnBnClickedButton1()
{
	// TODO: 在此添加控件通知处理程序代码
	//SaveParamter(); //暂时没用到
	//m_paramList.SaveToIniFile(L"D:/Test/WORK/Capture_Img_Inference_Modle/INI/info.ini");
	m_paramList.SaveToIniFile(m_iniFilePath);
}
