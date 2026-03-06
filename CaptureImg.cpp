#include "pch.h"
#include "CaptureImg.h"



CaptureImg::CaptureImg() {
	m_resolution = {
		{640, 480, L"640x480"}, //标清SD
		{1280, 720, L"1280x720"},	//高清HD 720p
		{1920, 1080, L"1920x1080"},	//高清HD 1080p
		{2048, 1080, L"2048x1080"},	//超高清UHD 2k
		{3840, 2160, L"3840x2160"},	//超高清UHD 4k
	};//初始化视频分辨率接口
}

CaptureImg::~CaptureImg() {

}

//初始化
void CaptureImg::init() {
	
}

//显示图片
void CaptureImg::MyShowImg() {
	
}

void CaptureImg::MyGetImg(cv::Mat& frame) {
	
}

//打开摄像头
bool CaptureImg::openVideo(int videoId,int width,int height) {
	std::lock_guard<std::mutex> lock(cap_mutex);
	if (cap.isOpened()) cap.release(); //释放之前的摄像头

	if (!cap.open(videoId,cv::CAP_DSHOW)) {
		TRACE(L"摄像头打开失败"); //打开指定摄像头
		return false;
	}
	//cap.set(cv::CAP_PROP_FRAME_WIDTH, m_videoWidth);  //设置分辨率 初始640*480
	//cap.set(cv::CAP_PROP_FRAME_HEIGHT, m_videoHeight);
	cap.set(cv::CAP_PROP_FRAME_WIDTH, 10000);  //设置分辨率 初始640*480
	cap.set(cv::CAP_PROP_FRAME_HEIGHT, 10000);
	cap.set(cv::CAP_PROP_FPS,30);
	//cap.set(cv::CAP_PROP_AUTO_EXPOSURE, 10);//关闭曝光
	double fps = cap.get(cv::CAP_PROP_FPS);
	int max_width = (int)cap.get(cv::CAP_PROP_FRAME_WIDTH);
	int max_height = (int)cap.get(cv::CAP_PROP_FRAME_HEIGHT);

	std::cout << "实际FPS: " << fps << std::endl;
	std::cout << "实际分辨率: " << max_width << "*" << max_height << std::endl;

	return true;
}


//关闭摄像头
void CaptureImg::closeVideo() {
	//释放线程
	cap.release();
}

//枚举摄像头设备
vector<std::string>  CaptureImg::all_Videos() {
	HRESULT hRes = MFStartup(MF_VERSION);
	if (FAILED(hRes)) {
		std::cerr << "Failed to initialize Media Foundation." << std::endl;
		return {};
	}

	vector<string> viedos_device;
	IMFAttributes* pAttributes = NULL;
	hRes = MFCreateAttributes(&pAttributes, 1);
	if (FAILED(hRes)) {
		std::cerr << "MFCreateAttributes failed." << std::endl;
		return {};
	}

	//枚举视频捕获设备
	hRes = pAttributes->SetGUID(MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE,
								MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_GUID);
	if (FAILED(hRes)) {
		std::cerr << "SetGUID failed." << std::endl;
		pAttributes->Release();
		return {};
	}

	IMFActivate** ppDevices = NULL;
	UINT32 count = 0;
	hRes = MFEnumDeviceSources(pAttributes, &ppDevices, &count);
	if (FAILED(hRes)) {
		std::cerr << "MFEnumDeviceSources failed." << std::endl;
		pAttributes->Release();
		return {};
	}
	std::wcout << L"Detected video capture devices: " << std::endl;
	for (UINT32 i = 0; i < count; i++) {
		//获取设备名称
		WCHAR* szFriendlyName = NULL;
		UINT32 cchName;
		hRes = ppDevices[i]->GetAllocatedString(MF_DEVSOURCE_ATTRIBUTE_FRIENDLY_NAME,
												&szFriendlyName, &cchName);
		if (SUCCEEDED(hRes)) {
			std::wcout << L"Device " << i + 1 << L": " << szFriendlyName << std::endl;
			//转换为std::string并存储
			std::wstring ws(szFriendlyName);
			std::string device_name(ws.begin(), ws.end());
			viedos_device.push_back(device_name);
			CoTaskMemFree(szFriendlyName);
		}
		ppDevices[i]->Release();
	}
	CoTaskMemFree(ppDevices);
	pAttributes->Release();
	MFShutdown();
	return viedos_device;
}


//线程捕捉图片函数
void CaptureImg::captureThread() {
	running = true;
	cv::Mat frame;	//读取摄像头数据到frame中
	while (running) {
		{
			std::lock_guard<std::mutex> lock(cap_mutex);
			if (!cap.isOpened()) continue;
			cap >> frame;
		}
		if (!frame.empty()) {// 保存最新帧，等待主线程显示
			/*std::lock_guard<std::mutex> lock(mtx);
			m_img = frame.clone();*/
			doubleBuffer.DoubleBufferMat_Write(frame);
		}
		std::this_thread::sleep_for(std::chrono::milliseconds(10));//等10ms
	}
}

//设置running 控制线程运行与结束
void CaptureImg::stopCapture() {
	running = false;
	if (cap.isOpened()) {
		closeVideo();
	}
}

bool CaptureImg::isRunning() {
	return running;
}

//设置软件分辨率
void CaptureImg::SetResolution(CString res) {
	for (auto& pt : m_resolution) {
		if (pt.type == res) {
			m_videoWidth = pt.width;
			m_videoHeight = pt.height;
		}
	}

	cap.set(cv::CAP_PROP_FRAME_WIDTH, m_videoWidth);
	cap.set(cv::CAP_PROP_FRAME_HEIGHT, m_videoHeight);

	int actualWidth = cap.get(cv::CAP_PROP_FRAME_WIDTH);
	int actualHeight = cap.get(cv::CAP_PROP_FRAME_HEIGHT);

	cout << "实际分辨率：" << actualWidth << "*" << actualHeight << endl;
}

//获取分辨率总类
vector<Resolution> CaptureImg::GetResolutionType(){
	return m_resolution;
}

//获取当前分辨率
CString CaptureImg::GetCurResolution() {
	int actualWidth = cap.get(cv::CAP_PROP_FRAME_WIDTH);
	int actualHeight = cap.get(cv::CAP_PROP_FRAME_HEIGHT);
	CString res;
	res.Format(L"%d*%d", actualWidth, actualHeight);
	return res;
}
