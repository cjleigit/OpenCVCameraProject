#include "CameraProcessor.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <conio.h>

using namespace std;
using namespace cv;

// 显示帮助信息
void displayHelp() {
    cout << "\n========== OpenCV 摄像头控制程序 ==========\n";
    cout << "快捷键:\n";
    cout << "  'q' 或 ESC      - 退出程序\n";
    cout << "  's'             - 保存当前帧为图片\n";
    cout << "  'g'             - 切换灰度模式\n";
    cout << "  'e'             - 切换边缘检测模式\n";
    cout << "  'b'             - 切换高斯模糊模式\n";
    cout << "  'n'             - 切换回正常模式\n";
    cout << "  'f'             - 切换全屏模式\n";
    cout << "  'c'             - 切换摄像头(如果有多个)\n";
    cout << "  'h'             - 显示帮助信息\n";
    cout << "  '+'             - 增加模糊强度\n";
    cout << "  '-'             - 减少模糊强度\n";
    cout << "==========================================\n\n";
}

int main() {
    cout << "正在启动OpenCV摄像头程序..." << endl;
    cout << "OpenCV版本: " << CV_VERSION << endl;

    // 创建摄像头处理器
    CameraProcessor cameraProcessor;

    // 初始化摄像头
    if (!cameraProcessor.initializeCamera()) {
        cout << "按任意键退出..." << endl;
        _getch();
        return -1;
    }

    // 创建显示窗口
    namedWindow("OpenCV摄像头", WINDOW_NORMAL);
    resizeWindow("OpenCV摄像头", 1280, 720);

    // 显示帮助信息
    displayHelp();

    // 程序状态变量
    bool running = true;
    bool grayMode = false;
    bool edgeMode = false;
    bool blurMode = false;
    int blurKernelSize = 5;
    int currentCamera = 0;
    bool fullscreen = false;

    // 用于计算FPS的变量
    auto lastTime = chrono::high_resolution_clock::now();
    int frameCount = 0;
    double fps = 0.0;

    // 主循环
    Mat frame, processedFrame;

    while (running) {
        // 从摄像头读取帧
        if (!cameraProcessor.isCameraOpen()) {
            cerr << "摄像头未打开，尝试重新初始化..." << endl;
            if (!cameraProcessor.initializeCamera(currentCamera)) {
                break;
            }
        }

        cameraProcessor.cap >> frame;

        if (frame.empty()) {
            cerr << "错误: 读取到空帧" << endl;
            this_thread::sleep_for(chrono::milliseconds(100));
            continue;
        }

        // 处理帧
        processedFrame = frame.clone();

        if (grayMode) {
            processedFrame = cameraProcessor.convertToGray(processedFrame);
            putText(processedFrame, "灰度模式", Point(50, frame.rows - 30),
                FONT_HERSHEY_SIMPLEX, 0.7, Scalar(200, 200, 200), 2);
        }
        else if (edgeMode) {
            processedFrame = cameraProcessor.detectEdges(processedFrame);
            putText(processedFrame, "边缘检测模式", Point(50, frame.rows - 30),
                FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 255, 255), 2);
        }
        else if (blurMode) {
            processedFrame = cameraProcessor.applyGaussianBlur(processedFrame, blurKernelSize);
            putText(processedFrame, "模糊模式 (强度: " + to_string(blurKernelSize) + ")",
                Point(50, frame.rows - 30), FONT_HERSHEY_SIMPLEX, 0.7, Scalar(255, 0, 255), 2);
        }
        else {
            processedFrame = cameraProcessor.processFrame(processedFrame);
            putText(processedFrame, "正常模式", Point(50, frame.rows - 30),
                FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 255, 0), 2);
        }

        // 计算FPS
        frameCount++;
        auto currentTime = chrono::high_resolution_clock::now();
        auto elapsedTime = chrono::duration_cast<chrono::milliseconds>(currentTime - lastTime).count();

        if (elapsedTime >= 1000) { // 每秒更新一次FPS
            fps = frameCount * 1000.0 / elapsedTime;
            frameCount = 0;
            lastTime = currentTime;
        }

        // 在帧上绘制FPS和分辨率信息
        cameraProcessor.drawFPS(processedFrame, fps);
        cameraProcessor.drawResolutionInfo(processedFrame, frame.cols, frame.rows);

        // 显示帧
        imshow("OpenCV摄像头", processedFrame);

        // 检查按键输入（非阻塞）
        int key = waitKey(1);

        switch (key) {
        case 'q':
        case 'Q':
        case 27: // ESC键
            running = false;
            cout << "正在退出程序..." << endl;
            break;

        case 's':
        case 'S': {
            string filename = "capture_" + to_string(time(nullptr)) + ".jpg";
            if (cameraProcessor.saveFrame(processedFrame, filename)) {
                cout << "图片已保存为: " << filename << endl;
            }
            else {
                cerr << "保存图片失败" << endl;
            }
            break;
        }

        case 'g':
        case 'G':
            grayMode = !grayMode;
            edgeMode = false;
            blurMode = false;
            cout << (grayMode ? "切换到灰度模式" : "退出灰度模式") << endl;
            break;

        case 'e':
        case 'E':
            edgeMode = !edgeMode;
            grayMode = false;
            blurMode = false;
            cout << (edgeMode ? "切换到边缘检测模式" : "退出边缘检测模式") << endl;
            break;

        case 'b':
        case 'B':
            blurMode = !blurMode;
            grayMode = false;
            edgeMode = false;
            cout << (blurMode ? "切换到模糊模式" : "退出模糊模式") << endl;
            break;

        case 'n':
        case 'N':
            grayMode = false;
            edgeMode = false;
            blurMode = false;
            cout << "切换到正常模式" << endl;
            break;

        case '+':
            blurKernelSize += 2;
            if (blurKernelSize > 31) blurKernelSize = 31;
            cout << "模糊强度增加到: " << blurKernelSize << endl;
            break;

        case '-':
            blurKernelSize -= 2;
            if (blurKernelSize < 3) blurKernelSize = 3;
            cout << "模糊强度减少到: " << blurKernelSize << endl;
            break;

        case 'f':
        case 'F':
            fullscreen = !fullscreen;
            if (fullscreen) {
                setWindowProperty("OpenCV摄像头", WND_PROP_FULLSCREEN, WINDOW_FULLSCREEN);
                cout << "切换到全屏模式" << endl;
            }
            else {
                setWindowProperty("OpenCV摄像头", WND_PROP_FULLSCREEN, WINDOW_NORMAL);
                resizeWindow("OpenCV摄像头", 1280, 720);
                cout << "退出全屏模式" << endl;
            }
            break;

        case 'c':
        case 'C':
            cameraProcessor.release();
            currentCamera = (currentCamera + 1) % 2; // 假设最多2个摄像头
            cout << "切换到摄像头: " << currentCamera << endl;
            if (!cameraProcessor.initializeCamera(currentCamera)) {
                running = false;
            }
            break;

        case 'h':
        case 'H':
            displayHelp();
            break;

        default:
            // 无操作
            break;
        }
    }

    // 清理资源
    cameraProcessor.release();
    destroyAllWindows();

    cout << "程序已退出。按任意键关闭..." << endl;
    _getch();

    return 0;
}