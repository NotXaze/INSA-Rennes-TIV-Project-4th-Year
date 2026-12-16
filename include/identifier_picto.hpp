#pragma once
#include <opencv2/opencv.hpp>
#include <string>

std::string identifier_pictogramme(const cv::Mat& picto_extrait, std::string ref_path, double seuil = 0.65);