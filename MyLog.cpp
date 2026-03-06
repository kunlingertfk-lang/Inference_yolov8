#include "pch.h"
#include "MyLog.h"


MyLog::MyLog(){

}

MyLog::~MyLog() {

}

// 核心日志函数
void MyLog::LogMessage(LogLevel level,  CString module,  CString message)
{
	std::lock_guard<std::mutex> lock(m_logMutex);

	CTime now = CTime::GetCurrentTime();
	SYSTEMTIME st;
	GetLocalTime(&st);

	DWORD threadID = GetCurrentThreadId();

	//1.获取日志级别字符串
	const char* levelStr[] = { "DEBUG","INFO", "WARN", "ERROR", "FATAL" };
	const char* pLevelstr = levelStr[(int)level];

	//获取显示颜色，字体大小
	COLORREF color;
	int fontSize = 10;
	switch (level) {
	case LogLevel::MyLog_DEBUG:
		color = RGB(128, 128, 128);//灰色
		fontSize = 9;
		break;
	case LogLevel::MyLog_INFO:
		color = RGB(0, 0, 0);//黑色
		fontSize = 10;
		break;
	case LogLevel::MyLog_WARN:
		color = RGB(255, 165, 0);//橙色
		fontSize = 11;
		break;
	case LogLevel::MyLog_ERROR:
		color = RGB(255, 0, 0);//红色
		fontSize = 11;
		break;
	case LogLevel::MyLog_FATAL:
		color = RGB(139, 0, 0);//深红色
		fontSize = 12;
		break;
	}

	//3.创建日志条目
	LogEntry entry;
	entry.timestamp = now;
	entry.level = level;
	entry.module = module;
	entry.threadID = threadID;
	entry.message = message;
	entry.color = color;
	entry.fontSize = fontSize;

	m_logEntries.push_back(entry);

	//4. 格式化日志字符串
	CString displayText;
	displayText.Format(_T("[%04d-%02d-%02d %02d:%02d:%02d. %3d] [%s] [%s] TID:0x%04X %s"),
		now.GetYear(), now.GetMonth(), now.GetDay(),
		now.GetHour(), now.GetMinute(), now.GetSecond(),
		st.wMilliseconds,
		CString(pLevelstr),
		module,
		threadID,
		message
	);

	
	/*
	*	//5.显示到ListBox
		m_videoinfo.AddString(displayText);
		//自动滚动
		int nCount = m_videoinfo.GetCount();
		if(nCount > 0){
			m_videoinfo.SetCurSel(nCount-1);
		}
	*/
	//6.写入Log文件

	CW2A modA(module);
	CW2A msgA(message);
	if (m_bLogToFile && m_pLogFile) {
		fprintf(m_pLogFile, "[%04d-%02d-%02d %02d:%02d:%02d. %3d] [%s] [%s] TID:0x%04X %s\n",
			now.GetYear(), now.GetMonth(), now.GetDay(),
			now.GetHour(), now.GetMinute(), now.GetSecond(),
			st.wMilliseconds,
			pLevelstr,
			(const char*)modA,
			threadID,
			(const char*)msgA
		);
		fflush(m_pLogFile);//立即刷新到磁盘
	}

	/*
	//7. 超过最大数量时删除最旧的
	if ((int)m_logEntries.size() > m_nMaxLogCount)
	{
		m_videoInfo.DeleteString(0);
		m_logEntries.erase(m_logEntries.begin());
	}
	*/
}

void MyLog::LogDebug( CString module,  CString message)
{
	LogMessage(LogLevel::MyLog_DEBUG, module, message);
}

void MyLog::LogInfo( CString module,  CString message)
{
	LogMessage(LogLevel::MyLog_INFO, module, message);
}

void MyLog::LogWarn( CString module,  CString message)
{
	LogMessage(LogLevel::MyLog_WARN, module, message);
}

void MyLog::LogError( CString module,  CString message)
{
	LogMessage(LogLevel::MyLog_ERROR, module, message);
}

void MyLog::LogFatal( CString module,  CString message)
{
	LogMessage(LogLevel::MyLog_FATAL, module, message);
}

BOOL MyLog::InitializeLogSystem( CString strLogDir)
{
	//创建文件路径
	CreateDirectory(strLogDir,NULL);

	//  2. 生成日志文件名（按日期）
	CTime now = CTime::GetCurrentTime();
	CString strFileName;
	strFileName.Format(_T("%s\\%04d%02d%02d_%02d%02d%02d.log"),
		strLogDir,
		now.GetYear(),
		now.GetMonth(),
		now.GetDay(),
		now.GetHour(),
		now.GetMinute(),
		now.GetSecond()
		);
	m_strLogFilePath = strFileName;

	// 3. 打开日志文件
	errno_t err = fopen_s(&m_pLogFile, CT2A(strFileName), "w");
	if (err != 0) {
		std::cout << "日志文件打开失败" << std::endl;
		m_bLogToFile = FALSE;
		return FALSE;
	}
	m_bLogToFile = TRUE;

	//4.写入日志文件头
	fprintf(m_pLogFile, "================================================\n");
	fprintf(m_pLogFile, "应用程序日志\n");
	fprintf(m_pLogFile, "开始时间：%04d-%02d-%02d %02d:%02d:%02d\n",
		now.GetYear(),now.GetMonth(),now.GetDay(),
		now.GetHour(),now.GetMinute(),now.GetSecond());
	fprintf(m_pLogFile, "================================================\n");
	fflush(m_pLogFile);

	return TRUE;
}

void MyLog::ShutdownLogSystem()
{
	if (m_pLogFile) {
		LogInfo(L"System", _T("应用程序正在关闭"));

		fprintf(m_pLogFile, "\n=======================================================\n");
		fprintf(m_pLogFile, "应用程序日志结束");
		fprintf(m_pLogFile, "=======================================================\n");

		fclose(m_pLogFile);
		m_pLogFile = NULL;
		m_bLogToFile = FALSE;
	}
}
