/*
// Created by quentinr on 11/4/26.
*/

#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <string>
#include "binarisation.hpp"

// Ce programme a pour mission de redresser et aligner les pages numérisées
// à partir de la détection de deux mires en croix (croix haut-droit et croix bas-gauche).
// Une transformation affine est ensuite appliquée pour aligner la page sur les repères cibles
// et sauvegarder l'image redressée sous "../rotated_<nom_fichier>".

cv::Mat croix(const char * filename, bool* pFoundHD = nullptr, bool* pFoundBG = nullptr, bool* pAligned = nullptr) {

    // 1. Chargement de l'image source
    cv::Mat image = cv::imread(filename);
    if (image.empty()) {
        std::cerr << "Impossible de charger l'image: " << filename << std::endl;
        return cv::Mat();
    }

    // 2. Prétraitement et binarisation
    /*cv::Mat gris, binaire;
    cv::cvtColor(image, gris, cv::COLOR_BGR2GRAY);
    cv::threshold(gris, binaire, 180, 255, cv::THRESH_BINARY_INV);*/
    cv::Mat binaire = binarisation(image);

    // Fermeture morphologique pour combler les petites discontinuités dans le tracé
    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
    cv::morphologyEx(binaire, binaire, cv::MORPH_CLOSE, kernel);

    int w = image.cols;
    int h = image.rows;

    // 3. Définition des zones de recherche (ROI) pour les croix
    // - Coin supérieur droit : 30% en largeur, 20% en hauteur
    // - Coin inférieur gauche : 30% en largeur, 20% en hauteur
    cv::Rect coinHautDroit(static_cast<int>(w * 0.7), 0, static_cast<int>(w * 0.3), static_cast<int>(h * 0.2));
    cv::Rect coinBasGauche(0, static_cast<int>(h * 0.8), static_cast<int>(w * 0.3), static_cast<int>(h * 0.2));

    // 4. Fonction lambda pour détecter le centre d'une croix dans une zone
    auto trouverCroix = [](const cv::Mat& roiBinaire, const cv::Point& offset, cv::Point& centreCroix) -> bool {
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(roiBinaire, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

        for (const auto& contour : contours) {
            cv::Rect box = cv::boundingRect(contour);

            // Filtrage sur la taille minimale
            if (box.width < 15 || box.height < 15) continue;

            // La boîte englobante d'une croix doit être approximativement carrée
            float aspectRatio = static_cast<float>(box.width) / box.height;
            if (aspectRatio < 0.7f || aspectRatio > 1.3f) continue;

            // Une croix a une compacité/solidité faible (remplit peu sa boîte englobante)
            double area = cv::contourArea(contour);
            double boxArea = box.width * box.height;
            double solidity = area / boxArea;

            if (solidity < 0.45) {
                // Calcul du centre de gravité par les moments du contour
                cv::Moments m = cv::moments(contour);
                if (m.m00 != 0) {
                    centreCroix = cv::Point(offset.x + static_cast<int>(m.m10 / m.m00),
                                            offset.y + static_cast<int>(m.m01 / m.m00));
                } else {
                    centreCroix = cv::Point(offset.x + box.x + box.width / 2,
                                            offset.y + box.y + box.height / 2);
                }
                return true;
            }
        }
        return false;
    };

    // 5. Recherche de la croix en haut à droite
    cv::Point croixHD;
    bool foundHD = trouverCroix(binaire(coinHautDroit), coinHautDroit.tl(), croixHD);
    if (pFoundHD) *pFoundHD = foundHD;

    // 6. Recherche de la croix en bas à gauche
    cv::Point croixBG;
    bool foundBG = trouverCroix(binaire(coinBasGauche), coinBasGauche.tl(), croixBG);
    if (pFoundBG) *pFoundBG = foundBG;

    // 7. Alignement par transformation affine si les deux croix sont trouvées
    if (foundHD && foundBG) {
        std::vector<cv::Point2f> srcPts = { cv::Point2f(croixBG), cv::Point2f(croixHD) };

        // Positions cibles standardisées des croix sur la page
        cv::Point2f targetHD(2206.0f, 472.0f);
        cv::Point2f targetBG(256.0f, 3236.0f);
        std::vector<cv::Point2f> dstPts = { targetBG, targetHD };

        // Estimation de la transformation affine (rotation + translation + mise à l'échelle)
        cv::Mat M = cv::estimateAffinePartial2D(srcPts, dstPts);

        if (!M.empty()) {
            cv::Mat imgAligned;
            cv::warpAffine(image, imgAligned, M, image.size(),
                           cv::INTER_LINEAR,
                           cv::BORDER_CONSTANT,
                           cv::Scalar(255, 255, 255));

            /*std::string fichierSortie = std::string("../rotated_") + filename;
            cv::imwrite(fichierSortie, imgAligned);*/
            if (pAligned) *pAligned = true;
            return imgAligned;
        } else {
            if (pAligned) *pAligned = false;
            return cv::Mat();
        }
    } else {
        if (pAligned) *pAligned = false;
        return cv::Mat();
    }
}