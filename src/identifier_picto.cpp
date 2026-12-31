//
// Created by alice-farret on 25/11/2026.
//
#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include <iostream>
#include <filesystem>
#include "recadrer_image.hpp"

// Compare un picto de réference avec le picto à trouver et retourne le nom de celui avec le score maximal
std::string identifier_pictogramme(const cv::Mat& picto_extrait, std::string ref_path, double seuil = 0.65){
    if (picto_extrait.empty()) return "";

    // Récupération des images de ref
    std::vector<cv::String> fichiers;
    cv::glob(ref_path + "/*.png", fichiers, false);

    if (fichiers.empty()) {
        std::cerr << "Erreur : aucune image .png trouvée dans image_ref" << std::endl;
        return "";
    }

    cv::Mat extrait_gray;
    if (picto_extrait.channels() == 3)
        cv::cvtColor(picto_extrait, extrait_gray, cv::COLOR_BGR2GRAY);
    else
        extrait_gray = picto_extrait.clone();

    // Recadrage des symboles
    cv::Mat extrait_crop = recadrer_serre(extrait_gray);

    std::string meilleur_nom = "";
    double meilleur_score = -1.0;

    for (const auto& chemin : fichiers) {
        cv::Mat ref_gray = cv::imread(chemin, cv::IMREAD_GRAYSCALE);
        if (ref_gray.empty()) continue;

        // Redimensionne à la taille de l'image de ref
        cv::Mat extrait_resized;
        cv::resize(extrait_crop, extrait_resized, ref_gray.size(), 0, 0, cv::INTER_AREA);

        // Ajoute une marge blanche de 10 px autour de l'extrait pour autoriser un léger décalage
        int pad = 10;
        cv::Mat extrait_padded;
        cv::copyMakeBorder(extrait_resized, extrait_padded, pad, pad, pad, pad, cv::BORDER_CONSTANT, cv::Scalar(255));

        cv::Mat result;
        cv::matchTemplate(extrait_padded, ref_gray, result, cv::TM_CCOEFF_NORMED);

        double minVal, maxVal;
        cv::minMaxLoc(result, &minVal, &maxVal);

        if (maxVal > meilleur_score) {
            meilleur_score = maxVal;

            size_t debut_nom = chemin.find_last_of("/\\");
            debut_nom = (debut_nom == std::string::npos) ? 0 : debut_nom + 1;
            size_t fin_nom = chemin.find_last_of('.');
            meilleur_nom = chemin.substr(debut_nom, fin_nom - debut_nom);
        }
    }

    if (meilleur_score >= seuil) {
        return meilleur_nom;
    }

    return "";
}