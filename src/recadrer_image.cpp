//
// Created by alice-farret on 25/11/2026.
//
#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include <iostream>

// 1. Fonction utilitaire : recadre l'image au plus près de l'encre noire
cv::Mat recadrer_serre(const cv::Mat& img_gray) {
    cv::Mat bin;
    // Binarisation inversée : l'encre devient blanche (255), le fond devient noir (0)
    cv::threshold(img_gray, bin, 0, 255, cv::THRESH_BINARY_INV | cv::THRESH_OTSU);

    std::vector<cv::Point> points_encre;
    cv::findNonZero(bin, points_encre);

    if (points_encre.empty()) {
        return img_gray.clone(); // Image vide
    }

    cv::Rect bbox = cv::boundingRect(points_encre);
    return img_gray(bbox).clone();
}

