//
// Created by alice-farret on 25/11/2026.
//
#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include "identifier_picto.hpp"

int main(int argc, char** argv) {
    // Remonte d'un dossier (../) car l'exécutable tourne dans build/
    cv::Mat image = cv::imread("../image_test/image_test_identification.png");

    if (image.empty()) {
        std::cerr << "Erreur : impossible de charger ../image_test/image_test_identification.png" << std::endl;
        return -1;
    }

    std::string resultat = identifier_pictogramme(image);

    if (!resultat.empty()) {
        std::cout << "Pictogramme identifié : " << resultat << std::endl;
    } else {
        std::cout << "Aucun pictogramme reconnu." << std::endl;
    }

    return 0;
}