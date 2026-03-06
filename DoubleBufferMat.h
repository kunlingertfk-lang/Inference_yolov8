#pragma once
#include <opencv2/opencv.hpp>


class DoubleBufferMat{
public:
    cv::Mat buffer[2];
    std::atomic<int> index{ 0 }; // µ±Ç°¿É¶Á buffer

    // Ð´
    void DoubleBufferMat_Write(const cv::Mat& img);
    // ¶Á
    cv::Mat DoubleBufferMat_Read();
    
};

