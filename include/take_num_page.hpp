//
// Created by yannaelle on 11/4/26.
//

#include <opencv2/opencv.hpp>
#include <iostream>
#include "binarisation.hpp"

#ifndef PROJET_OPENCV_CMAKE_TAKE_NUM_PAGE_HPP
#define PROJET_OPENCV_CMAKE_TAKE_NUM_PAGE_HPP

namespace cv {
    class Mat;
}

std::pair<int, int> take_num_page(cv::Mat img);
int getMostFrequentPixelOpenCV(const cv::Mat& mat) ;
#endif //PROJET_OPENCV_CMAKE_TAKE_NUM_PAGE_HPP
