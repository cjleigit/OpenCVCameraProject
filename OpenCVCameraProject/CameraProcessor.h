#pragma once
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

class CameraProcessor {
public:
    // 构造函数
    CameraProcessor();

    // 初始化摄像头
    bool initializeCamera(int cameraIndex = 0);

    // 处理摄像头帧
    cv::Mat processFrame(const cv::Mat& frame);

    // 应用灰度转换
    cv::Mat convertToGray(const cv::Mat& frame);

    // 应用边缘检测
    cv::Mat detectEdges(const cv::Mat& frame);

    // 应用高斯模糊
    cv::Mat applyGaussianBlur(const cv::Mat& frame, int kernelSize = 5);

    // 显示FPS
    void drawFPS(cv::Mat& frame, double fps);

    // 显示分辨率信息
    void drawResolutionInfo(cv::Mat& frame, int width, int height);

    // 保存当前帧为图片
    bool saveFrame(const cv::Mat& frame, const std::string& filename);

    // 获取摄像头属性
    void printCameraProperties(cv::VideoCapture& cap);

    // 释放资源
    void release();

    // 获取摄像头是否已打开
    bool isCameraOpen() const;

private:
    cv::VideoCapture cap;
    bool cameraOpened;
    cv::CascadeClassifier faceCascade;

    // 检测人脸
    std::vector<cv::Rect> detectFaces(const cv::Mat& frame);
};