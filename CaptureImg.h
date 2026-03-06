#pragma once
#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <vector>

#include <thread>
#include <mutex>
#include <atomic>

#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>

#pragma comment(lib, "mfplat.lib")
#pragma comment(lib, "mf.lib")
#pragma comment(lib, "mfreadwrite.lib")

#include "DoubleBufferMat.h"

using namespace std;
using namespace cv;

struct Resolution {
	int width;
	int height;
	CString type;
};

class CaptureImg
{
public:
	CaptureImg();
	~CaptureImg();

	void init();//初始化
	void MyShowImg(); //来一个窗口，显示一张图片
	void MyGetImg(cv::Mat& frame); //获取一张图片

	bool openVideo(int videoId, int width, int height);//打开摄像头
	void closeVideo();//关闭摄像头
	vector<std::string> all_Videos();//枚举摄像头设备

	void captureThread();//线程捕捉图片函数

	void stopCapture();//设置running 控制线程运行与结束
	bool isRunning();

	void SetResolution(CString res);//设置软件分辨率

	vector<Resolution> GetResolutionType(); //获取分辨率总类
	CString GetCurResolution();	//获取当前分辨率

	atomic<bool> running = false;
private:
	cv::VideoCapture cap;
	std::mutex cap_mutex;
	
	vector<Resolution> m_resolution;//分辨率
	int m_videoWidth = 640; //图像分辨率
	int m_videoHeight = 480;	

public:
	cv::Mat m_img;
	mutex mtx;

	DoubleBufferMat doubleBuffer;//双缓冲区
	
};

