#include "pch.h"
#include "myHalcon.h"

#include "Capture_Img_Inference_ModleDlg.h"

MyHalcon::MyHalcon(CCaptureImgInferenceModleDlg* pDlg)
{
	m_pDlg = pDlg;
}

MyHalcon::~MyHalcon()
{

}

void MyHalcon::Init_ShapeMatch(const char* modelPath)
{
	CString tmpText;
	hv_ModelID = HalconCpp::HTuple();
	try {
		//1.读取模型
		HalconCpp::ReadShapeModel(modelPath, &hv_ModelID);

		//2.缓存模型轮廓
		HalconCpp::GetShapeModelContours(&ho_CacheModelContours, hv_ModelID, 1);

		m_bModelReady = true;

		tmpText.Format(L"读取匹配模型成功");
		m_pDlg->AddLog(tmpText);
	}
	catch (HalconCpp::HException& e) {
		m_bModelReady = false;

		tmpText.Format(L"读取匹配模型失败：%S",e.ErrorMessage().Text());
		m_pDlg->AddLog(tmpText);
	}

	//读取ini文件
	CString paramIni = L"D:\\Test\\WORK\\Capture_Img_Inference_Modle_release_4\\x64\\Release\\DATA\\SHM\\config.ini";
	readIni(paramIni, m_ModelParams);
}

//匹配形状矩形框
bool MyHalcon::MatchAndDrawRectangle(cv::Mat& img, MatchRoiInfo& rc_ROIInfo, float w, float h)
{
	CString tmpText;
	// 1️.型有效性
	if (!m_bModelReady) {
		tmpText.Format(L"mat图片为空");
		return false;
	}

	HalconCpp::HObject ho_img, ho_gray;
	HalconCpp::HTuple hv_Channels;

	cv::imshow("aa", img);
	waitKey(0);
	destroyWindow("aa");

	//转灰度图
	try {
		if (!MatToHObject(img, ho_img)) {
			tmpText.Format(L"Mat转HObject失败");
			return false;
		}
		CountChannels(ho_img, &hv_Channels);
		if (hv_Channels[0].I() > 1)
			Rgb1ToGray(ho_img, &ho_gray);
		else
			ho_gray = ho_img;
	}
	catch (HalconCpp::HException& e) {
		tmpText.Format(L"图形格式转换失败：%S", e.ErrorMessage().Text());
		m_pDlg->AddLog(tmpText);
		return false;
	}




	HTuple hv_col, hv_row, hv_angle, hv_scale, hv_score;
	HTuple hv_scaleR, hv_scaleC;
	try {
		if (0) {
			FindShapeModel(ho_gray, hv_ModelID, 0, 2 * M_PI, 0.2, 1, 0.5, "least_squarea",
				5, 0.9, &hv_row, &hv_col, &hv_angle, &hv_score);
		}
		else if(0){
			FindScaledShapeModel(ho_gray, hv_ModelID, rad(m_ModelParams.AngleStart), rad(m_ModelParams.AngleExtent),
				m_ModelParams.ScaleRMin, m_ModelParams.ScaleRMax, m_ModelParams.MinScore,
				m_ModelParams.NumMatches,
				m_ModelParams.MaxOverlap,
				string(CT2A(m_ModelParams.SubPixel)).c_str(),
				m_ModelParams.PyramidLevels,
				m_ModelParams.Greediness,
				&hv_row,&hv_col,
				&hv_angle, &hv_scale,
				&hv_score);
		}
		else if (1) {
			FindAnisoShapeModel(ho_gray, hv_ModelID, rad(m_ModelParams.AngleStart), rad(m_ModelParams.AngleExtent),
				m_ModelParams.ScaleRMin, m_ModelParams.ScaleRMax,
				m_ModelParams.ScaleCMin, m_ModelParams.ScaleCMax,
				0.1, m_ModelParams.NumMatches,
				m_ModelParams.MaxOverlap, string(CT2A(m_ModelParams.SubPixel)).c_str(),
				m_ModelParams.PyramidLevels, m_ModelParams.Greediness,
				&hv_row,
				&hv_col,
				&hv_angle,
				&hv_scaleR, &hv_scaleC,
				&hv_score);
		}
	}
	catch (HalconCpp::HException& e) {
		tmpText.Format(L"查找模型失败：%S", e.ErrorMessage().Text());
		m_pDlg->AddLog(tmpText);
	}

	double centerRow, centerCol, angle, score, sR, sC;
	if (hv_row.Length() == 0) {
		tmpText.Format(L"查找模型失败");
		//m_pDlg->AddLog(tmpText);
		return false;
	}

	centerRow = hv_row[0].D();
	centerCol = hv_col[0].D();
	angle = hv_angle[0].D();
	sR = hv_scaleR[0].D();
	sC = hv_scaleC[0].D();
	score = hv_score[0].D();

	// 1. 旋转外接矩形尺寸
	float current_w = w * (float)sC;
	float rcurrent_h = h * (float)sR;

	float W = fabs(current_w * cos(angle)) + fabs(rcurrent_h * sin(angle));
	float H = fabs(current_w * sin(angle)) + fabs(rcurrent_h * cos(angle));

	// 2. 左上角
	int x = int(centerCol - W / 2);
	int y = int(centerRow - H / 2);

	cv::Rect roi(x, y, int(W), int(H));

	rc_ROIInfo.center = cv::Point2f(centerCol, centerRow);
	rc_ROIInfo.roi = roi;
	rc_ROIInfo.angle = angle;

#if 0
	// --- 几何变换 ---
	HTuple hv_HomMay2D;
	HalconCpp::VectorAngleToRigid(0, 0, 0, centerRow, centerCol, angle, &hv_HomMay2D);

	// 使用缓存的轮廓进行仿射变换
	HObject ho_TransContours;
	AffineTransContourXld(ho_CacheModelContours, &ho_TransContours, hv_HomMay2D);

	try {
		//生成矩形框
		HObject ho_Rect;
		GenRectangle2(&ho_Rect, centerRow, centerCol, angle, W / 2, H / 2);

	
		//在(centerRow, centerCol) 位置生成一个“带方向的十字轮廓（XLD）”
		HObject ho_Cross;
		GenCrossContourXld(&ho_Cross, centerRow, centerCol, 30, angle);

		//将结果画到图上
		HObject ho_R, ho_G, ho_B;
		Decompose3(ho_img, &ho_R, &ho_G, &ho_B);// 2. 分解通道

		HTuple cnt;
		CountObj(ho_Rect, &cnt);
		if (cnt.I() == 0) return false;

		// 3. Paint（不要输入输出复用）
		HObject ho_R2, ho_G2;
		//PaintXld(ho_Cross, ho_R, &ho_R2, 255); // 红色十字
		//PaintRegion(ho_Rect, ho_G, &ho_G2, 255,"margin"); // 绿色矩形  在外部画了矩形
		

		HObject ho_ImagePainted;
		Compose3(ho_R2, ho_G, ho_B, &ho_ImagePainted);
		//Compose3(ho_R2, ho_G2, ho_B, &ho_ImagePainted);
	
		cv::Mat dst;
		HObjectToMat_Color(ho_ImagePainted, dst);

		img = dst;
	}
	catch (HalconCpp::HOperatorException& e)
	{
		CString msg;
		msg.Format(
			_T("HALCON Error:\n%S\nOperator: %S"),
			e.ErrorMessage().Text(),
			e.ProcName().Text()
		);
		AfxMessageBox(msg);
		return false;
	}
#endif	
	return true;
}

void MyHalcon::ImgInference(cv::Mat& img) {
	CString tmpText;
	// 1️.型有效性
	if (!m_bModelReady) {
		tmpText.Format(L"mat图片为空");
		return;
	}

	HalconCpp::HObject ho_img, ho_gray;
	HalconCpp::HTuple hv_Channels;

	try {
		if (!MatToHObject(img, ho_img)) {
			tmpText.Format(L"Mat转HObject失败");
			return;
		}
		CountChannels(ho_img, &hv_Channels);
		if (hv_Channels[0].I() > 1)
			Rgb1ToGray(ho_img, &ho_gray);
		else
			ho_gray = ho_img;
	}
	catch (HalconCpp::HException& e) {
		tmpText.Format(L"图形格式转换失败：%S", e.ErrorMessage().Text());
		m_pDlg->AddLog(tmpText);
	}

	HTuple hv_col, hv_row, hv_angle, hv_scale, hv_score;
	try {
		if (0) {
			FindShapeModel(ho_gray, hv_ModelID, 0, 2 * 3.1415926, 0.2, 1, 0.5, "least_squarea",
				5, 0.9, &hv_row, &hv_col, &hv_angle, &hv_score);
		}
		else {
			FindScaledShapeModel(ho_gray, hv_ModelID, 0, 2 * 3.1415926, 0.8, 1.2, 0.2,
				1,
				0.5,
				"least_squares",
				5,
				0.8,
				&hv_row,
				&hv_col,
				&hv_angle, &hv_scale,
				&hv_score);
		}
	}
	catch (HalconCpp::HException& e) {
		tmpText.Format(L"查找模型失败：%S", e.ErrorMessage().Text());
		m_pDlg->AddLog(tmpText);
	}

	double centerRow, centerCol, angle, score;
	if (hv_row.Length() == 0) {
		tmpText.Format(L"查找模型失败");
		m_pDlg->AddLog(tmpText);
		return;
	}

	centerRow = hv_row[0].D();
	centerCol = hv_col[0].D();
	angle = hv_angle[0].D();
	score = hv_score[0].D();

	// --- 几何变换 ---
	HTuple hv_HomMay2D;
	HalconCpp::VectorAngleToRigid(0, 0, 0, centerRow, centerCol, angle, &hv_HomMay2D);

	// 使用缓存的轮廓进行仿射变换
	HObject ho_TransContours;
	AffineTransContourXld(ho_CacheModelContours, &ho_TransContours, hv_HomMay2D);

	//try {
	//	//生成矩形框
	//	HObject ho_Rect;
	//	GenRectangle2(&ho_Rect, centerRow, centerCol, angle, 670, 375);


	//	//在(centerRow, centerCol) 位置生成一个“带方向的十字轮廓（XLD）”
	//	HObject ho_Cross;
	//	GenCrossContourXld(&ho_Cross, centerRow, centerCol, 30, angle);
	//}
	//catch (HalconCpp::HOperatorException& e)
	//{
	//	CString msg;
	//	msg.Format(
	//		_T("HALCON Error:\n%S\nOperator: %S"),
	//		e.ErrorMessage().Text(),
	//		e.ProcName().Text()
	//	);
	//	AfxMessageBox(msg);
	//}
	cv::Mat outMat;
	//将框中的图拆出来，单独推理
	CropByShapeResult(ho_img, centerRow, centerCol, angle, hv_scale, 670, 375, outMat);
	img = outMat;
}


bool MyHalcon::MatToHObject(cv::Mat& mat_Img, HalconCpp::HObject& ho_Img)
{
	if (mat_Img.empty()) return false;
	
	if (mat_Img.type() == CV_8UC1) {
		HalconCpp::GenImage1(&ho_Img, "byte", mat_Img.cols, mat_Img.rows, (Hlong)mat_Img.data);
	}
	else if(mat_Img.type() == CV_8UC3){
		HalconCpp::GenImageInterleaved(&ho_Img, (Hlong)mat_Img.data, "bgr", mat_Img.cols,
			mat_Img.rows, 0, "byte", mat_Img.cols, mat_Img.rows, 0, 0, -1, 0);	
	}
	else {
		return false;
	}
	//关键：复制一份，避免 Mat 释放导致悬空
	CopyImage(ho_Img, &ho_Img);
	return true;
}

bool MyHalcon::HObjectToMat_Gray(HalconCpp::HObject& ho_Img, cv::Mat& mat_Img)
{
	HTuple pointer, type, width, height;
	GetImagePointer1(
		ho_Img,
		&pointer,
		&type,
		&width,
		&height
	);

	if (strcmp(type.S(), "byte") != 0)
		return false;

	cv::Mat tmp(
		height.I(),
		width.I(),
		CV_8UC1,
		(void*)pointer.L()
	);

	mat_Img = tmp.clone();   //必须 clone
}

bool MyHalcon::HObjectToMat_Color(HalconCpp::HObject& ho_Img, cv::Mat& mat_Img) {
	HTuple ptrR, ptrG, ptrB, type, width, height;

	GetImagePointer3(
		ho_Img,
		&ptrR,
		&ptrG,
		&ptrB,
		&type,
		&width,
		&height
	);

	if (strcmp(type.S(), "byte") != 0)
		return false;

	cv::Mat matR(height.I(), width.I(), CV_8UC1, (void*)ptrR.L());
	cv::Mat matG(height.I(), width.I(), CV_8UC1, (void*)ptrG.L());
	cv::Mat matB(height.I(), width.I(), CV_8UC1, (void*)ptrB.L());

	std::vector<cv::Mat> channels = { matB, matG, matR };
	cv::merge(channels, mat_Img);

	mat_Img = mat_Img.clone();   // ⚠️ 必须 clone
	return true;
}



//裁剪矩形ROI区域的图片
bool MyHalcon::CropByShapeResult(
	const HObject& ho_Image,
	double centerRow,
	double centerCol,
	double angle,
	double scale,
	double halfLen1,
	double halfLen2,
	cv::Mat& outMat
) 
{
	try {
		// ===============================
		 // 1. 生成旋转矩形（考虑 scale）
		 // ===============================
		HObject ho_Rect;
		GenRectangle2(
			&ho_Rect,
			centerRow,
			centerCol,
			angle,
			halfLen1 * scale,
			halfLen2 * scale
		);

		// ===============================
		// 2. ReduceDomain
		// ===============================
		HObject ho_ImageReduced;
		ReduceDomain(ho_Image, ho_Rect, &ho_ImageReduced);

		// ===============================
		// 3. CropDomain（真正裁剪）
		// ===============================
		HObject ho_ImageCrop;
		CropDomain(ho_ImageReduced, &ho_ImageCrop);

		// ===============================
		// 4. HALCON → OpenCV（HALCON 12）
		// ===============================
		HTuple width, height, channels;
		CountChannels(ho_ImageCrop, &channels);
		GetImageSize(ho_ImageCrop, &width, &height);

		int w = width.I();
		int h = height.I();

		if (channels.I() == 1) {
			HTuple pointer, type;
			GetImagePointer1(ho_ImageCrop, &pointer, &type, &width, &height);
			if (strcmp(type.S(), "byte") != 0)
				return false;

			cv::Mat mat(h, w, CV_8UC1, (void*)pointer.L());
			outMat = mat.clone();   // ⚠️ 必须 clone
		}
		else if (channels.I() == 3) {
			HTuple ptrR, ptrG, ptrB, type;
			GetImagePointer3(ho_ImageCrop, &ptrR, &ptrG, &ptrB, &type, &width, &height);
			if (strcmp(type.S(), "byte") != 0)
				return false;

			cv::Mat matB(h, w, CV_8UC1, (void*)ptrB.L());

			cv::Mat matG(h, w, CV_8UC1, (void*)ptrG.L());
			cv::Mat matR(h, w, CV_8UC1, (void*)ptrR.L());

			std::vector<cv::Mat> img_bgr;
			img_bgr.push_back(matB);
			img_bgr.push_back(matG);
			img_bgr.push_back(matR);

			cv::merge(img_bgr, outMat);
		}
		else {
			return false;
		}
		return true;
	}
	catch (HException& e) {
		return false;
	}
}



void MyHalcon::readIni(CString& modelIniPath, ModelParamsFromeIni& modelParams){

	modelParams.AngleStart = readDoubleFromeIni(L"MatchParams", L"AngleStart", 0.0f, modelIniPath);
	modelParams.AngleExtent = readDoubleFromeIni(L"MatchParams", L"AngleExtent", 360.0f, modelIniPath);
	modelParams.ScaleRMin = readDoubleFromeIni(L"MatchParams", L"ScaleRMin", 0.85f, modelIniPath);
	modelParams.ScaleRMax = readDoubleFromeIni(L"MatchParams", L"ScaleRMax", 1.15f, modelIniPath);
	modelParams.ScaleCMin = readDoubleFromeIni(L"MatchParams", L"ScaleCMin", 0.85f, modelIniPath);
	modelParams.ScaleCMax = readDoubleFromeIni(L"MatchParams", L"ScaleCMax", 1.15f, modelIniPath);
	modelParams.MinScore = readDoubleFromeIni(L"MatchParams", L"MinScore", 0.5f, modelIniPath);

	modelParams.ContrastLow = GetPrivateProfileInt(L"MatchParams", L"ContrastLow", 35, modelIniPath);
	modelParams.ContrastHigh = GetPrivateProfileInt(L"MatchParams", L"ContrastHigh", 70, modelIniPath);
	modelParams.MinComponentSize = GetPrivateProfileInt(L"MatchParams", L"MinComponentSize", 15, modelIniPath);
	modelParams.PyramidLevels = GetPrivateProfileInt(L"MatchParams", L"PyramidLevels", 6, modelIniPath);
	modelParams.NumMatches = GetPrivateProfileInt(L"MatchParams", L"NumMatches", 1, modelIniPath);

	modelParams.SubPixel = readCStringFromIni(L"MatchParams", L"SubPixel", L"least_squares", modelIniPath);
	modelParams.Metric = readCStringFromIni(L"MatchParams", L"Metric", L"use_polarity", modelIniPath);
}


double MyHalcon::readDoubleFromeIni(LPCWSTR lpAppName, LPCWSTR lpKeyName,double lpDefault, CString& modelIniPath) {
	wchar_t buf[256] = { 0 };
	GetPrivateProfileString(lpAppName, lpKeyName, L"", buf, 256, modelIniPath);
	
	if (_tcslen(buf) == 0) {
		return lpDefault;
	}

	return _ttof(buf);
}

CString MyHalcon::readCStringFromIni(LPCWSTR lpAppName, LPCWSTR lpKeyName, LPCWSTR lpDefault, CString& modelIniPath) {
	wchar_t buf[256] = { 0 };
	GetPrivateProfileString(lpAppName, lpKeyName, lpDefault, buf, 256, modelIniPath);

	if (_tcslen(buf) == 0) {
		return lpDefault;
	}

	return CString(buf);
}