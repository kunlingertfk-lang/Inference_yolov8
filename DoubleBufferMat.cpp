#include "pch.h"
#include "DoubleBufferMat.h"

// Ð´
void DoubleBufferMat::DoubleBufferMat_Write(const cv::Mat& img)
{
    int nextIndex = 1 - index.load();
    img.copyTo(buffer[nextIndex]);
    index.store(nextIndex);
}

// ¶Á
cv::Mat DoubleBufferMat::DoubleBufferMat_Read()
{
    return buffer[index.load()].clone();
}