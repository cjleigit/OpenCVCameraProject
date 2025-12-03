#include "CameraProcessor.h"
#include <iostream>
#include <chrono>

CameraProcessor::CameraProcessor() : cameraOpened(false) {
    // 尝试加载人脸检测器（可选）
    std::string cascadePath = "A:/properties/opencv/build/etc/haarcascades/haarcascade_frontalface_default.xml";
    try {
        if (!faceCascade.load(cascadePath)) {
            std::cout << "人脸检测器加载失败，继续运行其他功能..." << std::endl;
        }
    }
    catch (...) {
        std::cout << "无法加载人脸检测器，继续运行..." << std::endl;
    }
}

bool CameraProcessor::initializeCamera(int cameraIndex) {
    // 打开摄像头
    cap.open(cameraIndex, cv::CAP_ANY);

    if (!cap.isOpened()) {
        std::cerr << "错误: 无法打开摄像头 " << cameraIndex << std::endl;
        std::cerr << "尝试打开默认摄像头..." << std::endl;

        // 尝试默认摄像头
        cap.open(0, cv::CAP_ANY);

        if (!cap.isOpened()) {
            std::cerr << "错误: 无法打开任何摄像头" << std::endl;
            cameraOpened = false;
            return false;
        }
    }

    // 设置摄像头参数（可选）
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 720);
    cap.set(cv::CAP_PROP_FPS, 30);

    cameraOpened = true;
    std::cout << "摄像头初始化成功!" << std::endl;
    printCameraProperties(cap);

    return true;
}

cv::Mat CameraProcessor::processFrame(const cv::Mat& frame) {
    cv::Mat processedFrame = frame.clone();

    // 在这里添加您的图像处理逻辑
    // 示例：绘制一个矩形
    cv::rectangle(processedFrame,
        cv::Point(50, 50),
        cv::Point(200, 200),
        cv::Scalar(0, 255, 0),
        2);

    // 绘制文本
    cv::putText(processedFrame,
        "OpenCV Camera",
        cv::Point(50, 30),
        cv::FONT_HERSHEY_SIMPLEX,
        1.0,
        cv::Scalar(0, 255, 0),
        2);

    return processedFrame;
}

cv::Mat CameraProcessor::convertToGray(const cv::Mat& frame) {
    cv::Mat grayFrame;
    cv::cvtColor(frame, grayFrame, cv::COLOR_BGR2GRAY);
    cv::cvtColor(grayFrame, grayFrame, cv::COLOR_GRAY2BGR); // 转换回3通道用于显示
    return grayFrame;
}

cv::Mat CameraProcessor::detectEdges(const cv::Mat& frame) {
    cv::Mat edges, gray;

    // 转换为灰度图
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

    // 应用Canny边缘检测
    cv::Canny(gray, edges, 50, 150);

    // 转换为3通道用于显示
    cv::cvtColor(edges, edges, cv::COLOR_GRAY2BGR);

    return edges;
}

cv::Mat CameraProcessor::applyGaussianBlur(const cv::Mat& frame, int kernelSize) {
    cv::Mat blurred;
    cv::GaussianBlur(frame, blurred, cv::Size(kernelSize, kernelSize), 0);
    return blurred;
}

void CameraProcessor::drawFPS(cv::Mat& frame, double fps) {
    std::string fpsText = "FPS: " + std::to_string(static_cast<int>(fps));

    cv::putText(frame,
        fpsText,
        cv::Point(frame.cols - 150, 30),
        cv::FONT_HERSHEY_SIMPLEX,
        0.7,
        cv::Scalar(0, 255, 255),
        2);
}

void CameraProcessor::drawResolutionInfo(cv::Mat& frame, int width, int height) {
    std::string resText = "分辨率: " + std::to_string(width) + "x" + std::to_string(height);

    cv::putText(frame,
        resText,
        cv::Point(frame.cols - 200, 60),
        cv::FONT_HERSHEY_SIMPLEX,
        0.7,
        cv::Scalar(255, 255, 0),
        2);
}

bool CameraProcessor::saveFrame(const cv::Mat& frame, const std::string& filename) {
    try {
        return cv::imwrite(filename, frame);
    }
    catch (const cv::Exception& e) {
        std::cerr << "保存图片时出错: " << e.what() << std::endl;
        return false;
    }
}

void CameraProcessor::printCameraProperties(cv::VideoCapture& cap) {
    std::cout << "\n=== 摄像头属性 ===" << std::endl;
    std::cout << "宽度: " << cap.get(cv::CAP_PROP_FRAME_WIDTH) << std::endl;
    std::cout << "高度: " << cap.get(cv::CAP_PROP_FRAME_HEIGHT) << std::endl;
    std::cout << "FPS: " << cap.get(cv::CAP_PROP_FPS) << std::endl;
    std::cout << "亮度: " << cap.get(cv::CAP_PROP_BRIGHTNESS) << std::endl;
    std::cout << "对比度: " << cap.get(cv::CAP_PROP_CONTRAST) << std::endl;
    std::cout << "饱和度: " << cap.get(cv::CAP_PROP_SATURATION) << std::endl;
    std::cout << "================\n" << std::endl;
}

void CameraProcessor::release() {
    if (cap.isOpened()) {
        cap.release();
    }
    cameraOpened = false;
    std::cout << "摄像头资源已释放" << std::endl;
}

bool CameraProcessor::isCameraOpen() const {
    return cameraOpened;
}

std::vector<cv::Rect> CameraProcessor::detectFaces(const cv::Mat& frame) {
    std::vector<cv::Rect> faces;

    if (faceCascade.empty()) {
        return faces;
    }

    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    cv::equalizeHist(gray, gray);

    faceCascade.detectMultiScale(gray, faces, 1.1, 3, 0, cv::Size(30, 30));

    return faces;
}