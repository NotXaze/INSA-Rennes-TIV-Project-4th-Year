//
// Created by alice-farret on 18/11/2026.
//
#include <opencv2/opencv.hpp>
#include "case_vide.hpp"

// returne vrai si la case est vide
// Prend en parametre l'image d'un seul petit carré
bool case_vide(const cv::Mat& image) {
    if (image.empty()) return true;


    // On stockera dans binary l'image transformée en blanc et noir
    cv::Mat binary;
    cv::threshold(image, binary, 0, 255, cv::THRESH_BINARY_INV | cv::THRESH_OTSU);
    int inkPixelCount = cv::countNonZero(binary);
    int totalPixels = image.rows * image.cols;
    float inkRatio = static_cast<float>(inkPixelCount) / totalPixels;
    // seuil de 0.5%
    const float seuil = 0.005f;
    return (inkRatio < seuil);
}
