//
// Created by alice-farret on 18/11/2026.
//
#include <opencv2/opencv.hpp>
#include "case_vide.hpp"

// returne vrai si la case est vide
// Prend en parametre l'image d'un seul petit carré
bool case_vide(const cv::Mat& image) {
    if (image.empty()) return true;
    cv::Mat binary;
    cv::threshold(image, binary, 0, 255, cv::THRESH_BINARY_INV | cv::THRESH_OTSU); //On transforme l'image en noir et blanc (pixel 0 ou 255)
    int inkPixelCount = cv::countNonZero(binary); //Compte le nb de pixels qui sont blancs (correspondant à l'encre)
    int totalPixels = image.rows * image.cols; //nb total de pixels
    float inkRatio = static_cast<float>(inkPixelCount) / totalPixels; // Proportion d'encre
    // seuil de 0.5%
    const float seuil = 0.005f;
    return (inkRatio < seuil);
}
