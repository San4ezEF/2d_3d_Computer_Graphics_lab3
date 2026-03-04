#include <iostream>
#include <opencv2/opencv.hpp>
#include <algorithm> 
#include <vector>

using namespace std;
using namespace cv;

Mat drawingCanvas;      // Чистый холст 
vector<Point> clicks;   // Список кликов
int currentMode = 1;    // 1 = Треугольник, 2 = Круг

// Создает копию холста, рисует на ней интерфейс
void updateDisplay() {
    // Копируем чистый холст во временную матрицу
    Mat displayMat = drawingCanvas.clone();

    // Рисуем интерфейс на КОПИИ
    rectangle(displayMat, Point(0, 0), Point(displayMat.cols, 40), Scalar(50, 50, 50), -1);

    string text = "[1] Triangle  [2] Circle  [S] Save  [C] Clear  [ESC] Exit";
    putText(displayMat, text, Point(10, 28), FONT_HERSHEY_SIMPLEX, 0.6, Scalar(255, 255, 255), 1, LINE_AA);

    string modeText = (currentMode == 1) ? "Mode: TRIANGLE" : "Mode: CIRCLE";
    putText(displayMat, modeText, Point(displayMat.cols - 200, 28), FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 255, 0), 1, LINE_AA);

    // Рисуем временные точки кликов 
    for (const auto& p : clicks) {
        circle(displayMat, p, 3, Scalar(255, 255, 255), -1);
    }

    // Выводим результат
    imshow("Rasterizer", displayMat);
}

// АЛГОРИТМ КРУГА 
void myRasterizeCircle(Mat& img, Point center, int radius, Vec3b color) {
    int r2 = radius * radius;
    int minX = max(0, center.x - radius);
    int maxX = min(img.cols - 1, center.x + radius);
    int minY = max(40, center.y - radius); // Начинаем ниже меню
    int maxY = min(img.rows - 1, center.y + radius);

    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            int dx = x - center.x;
            int dy = y - center.y;
            if (dx * dx + dy * dy <= r2) {
                img.at<Vec3b>(y, x) = color;
            }
        }
    }
}

// ПОМОЩНИК ДЛЯ ТРЕУГОЛЬНИКА
int edgeFunction(Point a, Point b, Point p) {
    return (p.x - a.x) * (b.y - a.y) - (p.y - a.y) * (b.x - a.x);
}

// АЛГОРИТМ ТРЕУГОЛЬНИКА
void myRasterizeTriangle(Mat& img, Point p0, Point p1, Point p2, Vec3b color) {
    int minX = max(0, min({ p0.x, p1.x, p2.x }));
    int maxX = min(img.cols - 1, max({ p0.x, p1.x, p2.x }));
    int minY = max(40, min({ p0.y, p1.y, p2.y })); 
    int maxY = min(img.rows - 1, max({ p0.y, p1.y, p2.y }));

    for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
            Point p(x, y);
            int w0 = edgeFunction(p1, p2, p);
            int w1 = edgeFunction(p2, p0, p);
            int w2 = edgeFunction(p0, p1, p);

            bool hasNeg = (w0 < 0) || (w1 < 0) || (w2 < 0);
            bool hasPos = (w0 > 0) || (w1 > 0) || (w2 > 0);

            if (!(hasNeg && hasPos)) {
                img.at<Vec3b>(y, x) = color;
            }
        }
    }
}

// ОБРАБОТКА МЫШИ
void mouseCallback(int event, int x, int y, int flags, void* userdata) {
    if (event == EVENT_LBUTTONDOWN) {
        if (y < 40) return; // Игнорируем клики по меню

        clicks.push_back(Point(x, y));

        // ТРЕУГОЛЬНИК
        if (currentMode == 1 && clicks.size() == 3) {
            myRasterizeTriangle(drawingCanvas, clicks[0], clicks[1], clicks[2], Vec3b(0, 255, 0));
            clicks.clear();
        }
        // КРУГ 
        else if (currentMode == 2 && clicks.size() == 2) {
            Point center = clicks[0];
            Point edge = clicks[1];
            int radius = (int)sqrt(pow(center.x - edge.x, 2) + pow(center.y - edge.y, 2));

            myRasterizeCircle(drawingCanvas, center, radius, Vec3b(0, 0, 255));
            clicks.clear();
        }

        updateDisplay();
    }
}

int main() {
    // Инициализируем чистый холст
    drawingCanvas = Mat(600, 800, CV_8UC3, Scalar(0, 0, 0));

    namedWindow("Rasterizer", WINDOW_AUTOSIZE);
    setMouseCallback("Rasterizer", mouseCallback, NULL);

    cout << "Started! Use keys 1, 2, C, S, ESC." << endl;

    // Первый показ
    updateDisplay();

    while (true) {
        char key = (char)waitKey(0);

        if (key == 27) break; 

        if (key == '1') {
            currentMode = 1;
            clicks.clear();
            updateDisplay();
        }
        if (key == '2') {
            currentMode = 2;
            clicks.clear();
            updateDisplay();
        }
        if (key == 'c' || key == 'C') {
            drawingCanvas = Scalar(0, 0, 0);
            clicks.clear();
            updateDisplay();
        }
        if (key == 's' || key == 'S') {
            string filename = "drawing_" + to_string(rand() % 1000) + ".jpg";

            imwrite(filename, drawingCanvas);
            cout << "Saved clean image: " << filename << endl;

            Mat flash = drawingCanvas.clone();
            rectangle(flash, Point(0, 0), Point(flash.cols, flash.rows), Scalar(0, 255, 0), 10);
            imshow("Rasterizer", flash);
            waitKey(100);
            updateDisplay();
        }
    }

    return 0;
}