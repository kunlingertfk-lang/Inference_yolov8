#include <iostream>
#include <fstream>
#include <CTime>
#include <mutex>
#include <vector>
#include <sstream>
#include <Windows.h>

enum class LogLevel {
	MyLog_DEBUG = 0,	//调试
	MyLog_INFO = 1,		//信息
	MyLog_WARN = 2,		//警告
	MyLog_ERROR = 3,	//错误
	MyLog_FATAL = 4		//严重错误
};


class MyLog {
public:
	MyLog();
	~MyLog();


private:
	//日志系统相关成员
	struct LogEntry {//日志条目
		CTime timestamp; //时间戳
		LogLevel level;	//日志级别
		CString module;	//模块名
		DWORD threadID;	//线程ID
		CString message; //消息内容
		COLORREF color;	//显示颜色
		int fontSize;	//字体大小
	};

	std::vector<LogEntry> m_logEntries;
	std::mutex m_logMutex;
	int m_nMaxLogCount;
	FILE* m_pLogFile;	//日志文件指针
	CString m_strLogFilePath;	//日志文件路径
	BOOL m_bLogToFile;	//是否写入文件

public:

	/// <summary>
	/// 核心日志函数（支持所有参数）
	/// </summary>
	void LogMessage(LogLevel level,  CString module,  CString message);

	/// <summary>
	/// 快捷函数：DEBUG 日志
	/// </summary>
	void LogDebug( CString module,  CString message);

	/// <summary>
	/// 快捷函数：INFO 日志
	/// </summary>
	void LogInfo( CString module,  CString message);

	/// <summary>
	/// 快捷函数：WARN 日志
	/// </summary>
	void LogWarn( CString module,  CString message);

	/// <summary>
	/// 快捷函数：ERROR 日志
	/// </summary>
	void LogError( CString module,  CString message);

	/// <summary>
	/// 快捷函数：FATAL 日志
	/// </summary>
	void LogFatal( CString module,  CString message);

	/// <summary>
	/// 初始化日志系统（创建日志文件）
	/// </summary>
	BOOL InitializeLogSystem( CString strLogDir = _T("Logs"));

	/// <summary>
	/// 关闭日志系统（关闭文件）
	/// </summary>
	void ShutdownLogSystem();
};
