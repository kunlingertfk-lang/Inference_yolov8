#include "pch.h"
#include "FrameRate.h"

void FrameRate::Show_FPS()
{
	//FPS 统计逻辑
	m_frameCount++;
	long long nowTick = GetTickCount64();
	if (m_lastTick == 0) m_lastTick = nowTick;

	long long diff = nowTick - m_lastTick;
	if (diff >= 1000) {  // 每 1 秒更新一次
		m_fps = (double)m_frameCount * 1000.0 / diff;
		m_frameCount = 0;
		m_lastTick = nowTick;

		// 输出到窗口标题或控件
		//CString str;
		//str.Format(L"FPS: %.1f", m_fps);
		//SetDlgItemText(IDC_STATIC_PIC, str); // 你可以显示在界面上
		// 或者：SetWindowText(str);
		std::cout << "FPS:" << m_fps << std::endl;
	}
}
