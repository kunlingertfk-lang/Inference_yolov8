#pragma once
#include <opencv2/opencv.hpp>
#include <halconcpp/Halconcpp.h>
#include <vector>

#include "structParams.h"

using namespace HalconCpp;

class CCaptureImgInferenceModleDlg;


#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define rad(deg) ((deg) * M_PI / 180.0)

struct MatchRoiInfo {
	cv::Point2f center;
	cv::Rect roi;
	double angle = 0.0f;//角度
};



class MyHalcon
{
private:
	HalconCpp::HTuple hv_ModelID;
	HalconCpp::HObject ho_CacheModelContours;//缓存轮廓模型，只加载一次
	bool m_bModelReady = false;

	ModelParamsFromeIni m_ModelParams;
	
	CCaptureImgInferenceModleDlg* m_pDlg;

public:
	MyHalcon(CCaptureImgInferenceModleDlg *pDlg = nullptr);
	~MyHalcon();

	void Init_ShapeMatch(const char* modelPath);//形状匹配初始化
	bool MatchAndDrawRectangle(cv::Mat& img, MatchRoiInfo& rc_ROIInfo, float w, float h);//匹配形状矩形框
	void ImgInference(cv::Mat& img);
	 
	bool MatToHObject(cv::Mat& mat_Img, HalconCpp::HObject& hobject_Img);
	bool HObjectToMat_Gray(HalconCpp::HObject& ho_Img, cv::Mat& mat_Img);
	bool HObjectToMat_Color(HalconCpp::HObject& ho_Img, cv::Mat& mat_Img);

	bool CropByShapeResult(
		const HObject& ho_Image,
		double centerRow,
		double centerCol,
		double angle,
		double scale,
		double halfLen1,
		double halfLen2,
		cv::Mat& outMat
	);//裁剪矩形ROI区域的图片


	void readIni(CString& modelIniPath, ModelParamsFromeIni& modelParams);

	double readDoubleFromeIni(LPCWSTR lpAppName,LPCWSTR lpKeyName, double lpDefault, CString& modelIniPath);
	CString readCStringFromIni(LPCWSTR lpAppName, LPCWSTR lpKeyName, LPCWSTR lpDefault, CString& modelIniPath);
};

