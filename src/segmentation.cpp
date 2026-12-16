/*
// Created by quentinr on 11/15/26.
*/

#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <iomanip>
#include <sstream>
#include <sys/stat.h>

#include "take_num_page.hpp"

// Ce programme a pour mission de redécouper une image redressée en bandeaux horizontaux.
// Les images d'entrée doivent être préalablement filtrées (filtre22) et redressées (croix).
// La découpe s'appuie sur une liste d'ordonnées Y fixes délimitant chacune des 7 lignes d'icônes.
// Les bandeaux extraits sont exportés dans "segmented_sample/{id}/ligne_{i}.png",
// où {id} est l'identifiant à 5 chiffres de la page extrait par take_num_page.

std::vector<cv::Mat> segmentation(cv::Mat img) {
    std::vector<cv::Mat> tranches;

    // 1. Récupération de l'identifiant de la page avec take_num_page
    auto [scripterNum, pageNum] = take_num_page(img);
    int pageId = scripterNum * 100 + pageNum;


    std::ostringstream ss;
    ss << std::setw(5) << std::setfill('0') << pageId;
    std::string id = ss.str();

    // std::cout << "ID de la page identifié: " << id << " (" << pageId << ")" << std::endl;

    // 3. Chargement de l'image redressée
    if (img.empty()) {
        std::cerr << "Impossible de charger l'image: " << std::endl;
        return tranches;
    }

    // 4. Définition des points de découpe sur l'axe Y (ordonnées triées par ordre croissant)
    // Chaque intervalle [yCuts[i], yCuts[i+1][ isole une ligne d'icônes tout en excluant
    // les en-têtes (code-barres, ID haut) et pieds de page (mires, ID bas).
    std::vector<int> yCuts = {674, 1021, 1368, 1716, 2063, 2410, 2757, 3105};

    // 5. Découpage horizontal de chaque bandeau
    for (size_t i = 0; i + 1 < yCuts.size(); ++i) {
        int y1 = yCuts[i];
        int y2 = yCuts[i + 1];

        // Sécurité pour s'assurer que les coordonnées restent dans les limites de l'image
        if (y1 >= 0 && y2 <= img.rows && y2 > y1) {
            // rowRange(y1, y2) extrait toutes les lignes de y1 (inclus) à y2 (exclu)
            tranches.push_back(img.rowRange(y1, y2).clone());
        }
    }

    // std::cout << "Segmentation terminée avec succès !" << std::endl;
    return tranches;
}
