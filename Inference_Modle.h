#pragma once

#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>


class detect_result {
public:
	int classId; //类别ID
	float confidence;//置信度
	cv::Rect_<float> box; //边界框
};


class InferenceModle
{
public:
	InferenceModle(std::string onnxPath);
	~InferenceModle();

	void init(std::map<int, float> confidence,int class_count);	//初始化 加载模型
	void detect(cv::Mat& frame, std::vector<detect_result>& result); //目标检测
	void draw_frame(cv::Mat& frame, std::vector<detect_result>& results); //绘制检测结果
	cv::Mat letterBox(const cv::Mat& src, int new_shape, cv::Mat& dst, float& x_factor, float& y_factor, int& top, int& left);

	bool GetClassNum(cv::Mat& frame); //获取类别数量

private:
	std::string m_onnxPath;

	cv::dnn::Net net;
	float default_confidence = 0.2;
	int m_class_count;
	std::map<int,float> confidence_threshold_;	//置信度 <int,float> classId,confidence
	const float  nms_threshold_ = 0.01f; //非极大值抑制（NMS）阈值
	const int model_input_width_ = 640;	//模型输入宽度
	const int model_input_height_ = 640; //模型输入高度
	double HighWidthHeightRatio = 25; //宽高比阈值
	double LowWidthHeightRatio = 0.05; //宽高比阈值
};

