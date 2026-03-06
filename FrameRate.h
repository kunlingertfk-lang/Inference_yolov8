#pragma once
#include <iostream>

class FrameRate
{
private:
	long long m_lastTick = 0;
	int m_frameCount = 0;
	double m_fps = 0.0;

public:


	void Show_FPS();

	
};

