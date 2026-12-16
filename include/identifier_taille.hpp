#pragma once

#include <opencv2/opencv.hpp>
#include <string>

std::string identifier_taille(const cv::Mat& zoneTaille, double seuil = 0.35);
