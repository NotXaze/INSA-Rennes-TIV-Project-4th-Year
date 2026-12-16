//
// Created by alice-farret on 18/11/2026.
//
#include <iostream>
#include <opencv2/opencv.hpp>
#include "case_vide.hpp" // On inclut le .hpp et non le .cpp

// Point d'entrée du programme (doit s'appeler "main")
int main(int argc, char** argv) {
    cv::Mat image0 = cv::imread("/home/alice-farret/Documents/Info/4A/S7/IA/Traitement /traitementimage/image_test/image0.png", cv::IMREAD_GRAYSCALE);
    cv::Mat image1 = cv::imread("/home/alice-farret/Documents/Info/4A/S7/IA/Traitement /traitementimage/image_test/image1.png", cv::IMREAD_GRAYSCALE);
    cv::Mat image2 = cv::imread("/home/alice-farret/Documents/Info/4A/S7/IA/Traitement /traitementimage/image_test/image2.png", cv::IMREAD_GRAYSCALE);
    cv::Mat image3 = cv::imread("/home/alice-farret/Documents/Info/4A/S7/IA/Traitement /traitementimage/image_test/image3.png", cv::IMREAD_GRAYSCALE);

    bool res1 = case_vide(image0);
    bool res2 = case_vide(image1);
    bool res3 = case_vide(image2);
    bool res4 = case_vide(image3);

    // Utilisation de std::boolalpha pour afficher "true" ou "false"
    std::cout << std::boolalpha;
    std::cout << "image0 vide ? " << res1 << std::endl;
    std::cout << "image1 vide ? " << res2 << std::endl;
    std::cout << "image2 vide ? " << res3 << std::endl;
    std::cout << "image3 vide ? " << res4 << std::endl;

    return 0;
}