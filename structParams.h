#pragma once
#include <string>



struct ModelParamsFromeIni {
	double AngleStart = 0;
	double AngleExtent = 360;
	double ScaleRMin = 0.85;
	double ScaleRMax = 1.15;
	double ScaleCMin = 0.85;
	double ScaleCMax = 1.15;
	double MinScore = 0.5;

	int ContrastLow;
	int ContrastHigh;
	int MinComponentSize;
	int PyramidLevels = 6;
	int NumMatches = 1;

	double MaxOverlap = 0.5;	// 最大重叠度 (防止一个目标找出来两个重叠的框)
	double Greediness = 0.9;  // 贪婪度 (0.9速度快, 0.7更鲁棒)
	CString SubPixel = L"least_squares";	// 亚像素精度模式 (工业通常用这个)
	CString Metric = L"use_polarity";	// 极性 (保持一致，否则黑白反转找不着)
};
