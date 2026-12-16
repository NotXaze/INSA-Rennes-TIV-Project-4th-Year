#pragma once

#include <opencv2/opencv.hpp>
#include <vector>
#include "binarisation.hpp"

std::vector<cv::Mat> segmentation_cellule(const cv::Mat& imgBandeau, cv::Mat* zoneTailleOut = nullptr);