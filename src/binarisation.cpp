#include "binarisation.hpp"

#include <cmath>

cv::Mat binarisation(const cv::Mat& image) {
    if (image.empty()) {
        return cv::Mat();
    }

    cv::Mat gris;
    cv::cvtColor(image, gris, cv::COLOR_BGRA2GRAY);

    //Calcul Histogramme
    int histSize = 256;
    float range[] = {0.0f, 256.0f};
    const float* histRange = {range};
    cv::Mat hist;
    cv::calcHist(&gris, 1, nullptr, cv::Mat(), hist, 1, &histSize, &histRange);

    //Identification Pic
    int pic1 = 0;
    float max1 = -1.0f;
    for (int i = 0; i < histSize; ++i) {
        float val = hist.at<float>(i);
        if (val > max1) {
            max1 = val;
            pic1 = i;
        }
    }

    int pic2 = -1;
    float max2 = 0.0f;
    for (int i = 0; i < histSize; ++i) {
        if (std::abs(i - pic1) >= 20) { //20 pour bien quitter le premier pics
            float val = hist.at<float>(i);
            if (val > max2) {
                max2 = val;
                pic2 = i;
            }
        }
    }

    //Calcul Seuil (Millieu des deux pics)
    double seuil = (pic1 + pic2) / 2.0;
    //std::cout << seuil << std::endl;

    cv::Mat binaire;
    cv::threshold(gris, binaire, seuil, 255, cv::THRESH_BINARY_INV);
    return binaire;
}
