//
// Created by alice-farret on 18/11/2026.
//
#include "segmentation_cellule.hpp"
#include <algorithm>

// Découpe un bandeau de ligne en mémoire et retourne un vector<cv::Mat> contenant :
// - index 0 : le picto de référence à gauche (cv::Mat vide si non détecté)
// - index 1..N : les cellules de la grille de gauche à droite
// Paramètre optionnel zoneTailleOut pour récupérer la zone sous le picto contenant le texte de taille
std::vector<cv::Mat> segmentation_cellule(const cv::Mat& imgBandeau, cv::Mat* zoneTailleOut) {
    std::vector<cv::Mat> resultats;

    //Réinitialisation de la sortie optionnelle avant traitement
    if (zoneTailleOut != nullptr) {
        zoneTailleOut->release();
    }

    if (imgBandeau.empty()) {
        std::cerr << "Erreur : le bandeau fourni est vide." << std::endl;
        return resultats;
    }

    // 1. Conversion en gris et binarisation inverse
    cv::Mat thresh = binarisation(imgBandeau);

    // 2. Recherche des contours sur le bandeau
    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;
    cv::findContours(thresh, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    cv::Rect pictoRefRect;
    bool pictoTrouve = false;
    std::vector<cv::Rect> casesGrille;

    for (size_t i = 0; i < contours.size(); i++) {
        cv::Rect rect = cv::boundingRect(contours[i]);
        double aire = cv::contourArea(contours[i]);

        // Zone du picto de référence à gauche : on filtre par dimensions (et non par aire)
        // pour accepter les traits fins/ouverts, tout en excluant les bords noirs et le texte en bas
        if (rect.x > 50 && rect.x < 430 &&
            rect.y > 15 && (rect.y + rect.height) < (imgBandeau.rows * 0.68) &&
            (rect.width > 25 || rect.height > 25) && rect.width < 300) {

            if (!pictoTrouve) {
                pictoRefRect = rect;
                pictoTrouve = true;
            }
            else {
                pictoRefRect |= rect;
            }
        }
        // Zone des cases carrées de la grille à droite
        else if (rect.x >= 450 && aire > 1000 && aire < 100000) {
            double ratio = static_cast<double>(rect.width) / rect.height;

            if (ratio >= 0.7 && ratio <= 1.3) {
                casesGrille.push_back(rect);
            }
        }
    }

    // Echec de la detection = vector vide en retour
    if (!pictoTrouve && casesGrille.empty()) {
        return resultats;
    }

    // 3. Trier les cases de la grille de gauche à droite
    std::sort(casesGrille.begin(), casesGrille.end(), [](const cv::Rect& a, const cv::Rect& b) {
        return a.x < b.x;
    });

    const cv::Rect imageBounds(0, 0, imgBandeau.cols, imgBandeau.rows);

    // 4. Extraction du picto de référence en index 0 avec agrandissement du cadre
    if (pictoTrouve) {
        int agrandissement = 20;

        cv::Rect pictoAgrandi(
            pictoRefRect.x - agrandissement,
            pictoRefRect.y - agrandissement,
            pictoRefRect.width + (2 * agrandissement),
            pictoRefRect.height + (2 * agrandissement)
        );

        // Sécurité pour rester dans les limites de imgBandeau
        pictoAgrandi &= imageBounds;

        if (pictoAgrandi.width > 0 && pictoAgrandi.height > 0) {
            resultats.push_back(imgBandeau(pictoAgrandi).clone());
        } else {
            resultats.push_back(cv::Mat());
        }

        //  4b. Extraction de la zone de taille sous le picto de référence
        if (zoneTailleOut != nullptr) {
            const int marge_x = 220;
            const int decalage_y = 15;

            int y_debut = std::min(imgBandeau.rows, pictoRefRect.y + pictoRefRect.height + decalage_y);
            int y_fin = imgBandeau.rows;
            int x_debut = 0;
            int x_fin = std::min(imgBandeau.cols, std::max(pictoRefRect.x + pictoRefRect.width + marge_x, 450));

            cv::Rect zoneBasPicto(x_debut, y_debut, x_fin - x_debut, y_fin - y_debut);
            zoneBasPicto &= imageBounds;

            if (zoneBasPicto.width > 0 && zoneBasPicto.height > 0) {
                *zoneTailleOut = imgBandeau(zoneBasPicto).clone();
            }
        }
    } else {
        // Préserve l'index 0 pour le picto de référence afin que les cellules commencent toujours à l'index 1
        resultats.push_back(cv::Mat());
    }

    // Nombre de pixels à couper de chaque côté pour les cellules de la grille
    int marge = 5;

    // 5. Extraction de chaque cellule de la grille (index 1..N) avec rognage direct des bords
    for (size_t i = 0; i < casesGrille.size(); ++i) {
        cv::Rect r = casesGrille[i];

        cv::Rect rectRogne(r.x + marge, r.y + marge, r.width - (2 * marge), r.height - (2 * marge));
        rectRogne &= imageBounds;

        if (rectRogne.width > 0 && rectRogne.height > 0) {
            resultats.push_back(imgBandeau(rectRogne).clone());
        }
    }

    return resultats;
}