#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include "binarisation.hpp"

// Ce programme a pour mission de détecter les fichiers non conformes (ceux comportant du texte manuscrit / ratures).
// Pour cela, nous détectons les contours externes après filtrage de Canny et recherchons
// les composantes dont l'aire dépasse 1 000 000 de pixels carrés.
// Les chemins d'accès aux fichiers satisfaisant cette condition sont renvoyés sur la sortie standard.

bool filtre22(cv::Mat img) {

    // 1. Chargement de l'image source
    if (img.empty()) {
        std::cerr << "Impossible de charger l'image" << std::endl;
        return false;
    }
    /*
    // 2. Prétraitement : conversion en niveaux de gris et lissage gaussien
    cv::Mat gray, blurred, edges;
    cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);
    cv::GaussianBlur(gray, blurred, cv::Size(5, 5), 0);

    // 3. Détection des contours par filtre de Canny
    cv::Canny(blurred, edges, 50, 150);*/

    cv::Mat binaire = binarisation(img);

    // 4. Extraction des contours externes
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(binaire, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    // 5. Filtrage des contours volumineux (> 10^6 px²) signalant une anomalie manuscrite
    for (const auto& contour : contours) {
        if (cv::contourArea(contour) > 1000000) {
            return true;
        }
    }

    return false;
}