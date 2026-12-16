//////////////////////////////////////////////////////////////////////////
// Option Images
// Projet, séance 1
// thème : premier pas en OpenCV
// contenu : charge, affiche, réduction, calcul et affichage d'histogramme
// version : 17.1128
//////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <filesystem>
#include <map>

#include "case_vide.hpp"
#include "croix.cpp"
#include "filtre22.cpp"
#include "segmentation.hpp"
#include "segmentation_cellule.hpp"
#include "identifier_picto.hpp"

using namespace std;
using namespace cv;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "Usage: ./main_test_opencv <chemin base>" << endl; // ex: ../sample
        return 1;
    }

    vector<String> fichiers;
    glob(string(argv[1]) + "/*.png", fichiers);

    int total_images = 0;
    int nb_croixHD_oui = 0, nb_croixHD_non = 0;
    int nb_croixBG_oui = 0, nb_croixBG_non = 0;
    int nb_align_oui = 0, nb_align_non = 0;
    int nb_f22_oui = 0, nb_f22_non = 0;
    int nb_cellules_gardees = 0, nb_cellules_supprimees = 0;
    std::map<int, int> repartition_lignes;
    std::map<string, int> repartition_pictos;

    // Dossier final trié par classe de pictogramme à la racine du projet
    string dossier_dataset = "../dataset";
    std::filesystem::create_directories(dossier_dataset);

    for (const string& chemin_image : fichiers) {
        total_images++;

        // Nom de fichier
        string nom_fichier  = chemin_image.substr(chemin_image.find_last_of('/') + 1); // "00000.png"
        string nom_sans_ext = nom_fichier.substr(0, nom_fichier.size() - 4);          // "00000"

        bool foundHD = false;
        bool foundBG = false;
        bool aligned = false;
        bool f22 = false;
        int nb_lignes = 0;
        int page_cellules_gardees = 0;
        int page_cellules_supprimees = 0;

        // 1. Alignement des images via les mires
        cv::Mat rotated_img = croix(chemin_image.c_str(), &foundHD, &foundBG, &aligned);
        if (!rotated_img.empty()) {
            // 2. Détection formulaire 22
            f22 = filtre22(rotated_img);
            if (!f22) {
                // 3. Segmentation des images en lignes
                vector<cv::Mat> lines = ::segmentation(rotated_img);
                nb_lignes = static_cast<int>(lines.size());

                if (nb_lignes >= 7) {
                    string dossier_page = "../output/" + nom_sans_ext;
                    std::filesystem::create_directories(dossier_page);

                    // 4. Traitement ligne par ligne : découpe + identification picto + tri des cellules
                    for (size_t i = 0; i < lines.size(); i++) {
                        string prefixe_ligne = "ligne_" + std::to_string(i + 1);
                        string chemin_ligne  = dossier_page + "/" + prefixe_ligne + ".png";
                        imwrite(chemin_ligne, lines[i]);

                        int err = segmentation_cellule(chemin_ligne.c_str());
                        if (err != 0) {
                            cerr << "Erreur segmentation_cellule sur " << chemin_ligne << endl;
                            continue;
                        }

                        // Identification du pictogramme de référence de cette ligne
                        string chemin_picto = dossier_page + "/" + prefixe_ligne + "_picto_reference.png";
                        Mat img_picto = imread(chemin_picto);
                        string nom_picto = identifier_pictogramme(img_picto);

                        if (nom_picto.empty()) {
                            nom_picto = "non_reconnu";
                        }
                        repartition_pictos[nom_picto]++;

                        // Création du dossier de la classe (ex: ../dataset/accident)
                        string dossier_classe = dossier_dataset + "/" + nom_picto;
                        std::filesystem::create_directories(dossier_classe);

                        // Filtrage des cases vides et copie des cases remplies de la ligne
                        vector<String> cellules_ligne;
                        glob(dossier_page + "/cellules/" + prefixe_ligne + "_colonne_*.png", cellules_ligne);

                        for (const string& chemin_case : cellules_ligne) {
                            Mat img_case = imread(chemin_case, IMREAD_GRAYSCALE);
                            if (case_vide(img_case)) {
                                std::filesystem::remove(chemin_case);
                                page_cellules_supprimees++;
                            } else {
                                string nom_case = std::filesystem::path(chemin_case).filename().string();
                                string chemin_dest = dossier_classe + "/" + nom_sans_ext + "_" + nom_case;

                                std::filesystem::copy_file(
                                    chemin_case,
                                    chemin_dest,
                                    std::filesystem::copy_options::overwrite_existing
                                );
                                page_cellules_gardees++;
                            }
                        }
                    }
                }
            }
        }

        cout << "=== [" << nom_fichier << "] ===" << endl;
        cout << "Croix HD Détectée  : " << (foundHD ? "Oui" : "Non") << endl;
        cout << "Croix BG Détectée  : " << (foundBG ? "Oui" : "Non") << endl;
        cout << "Alignement         : " << (aligned ? "Oui" : "Non") << endl;
        cout << "Filtre 22          : " << (f22 ? "Oui" : "Non") << endl;
        cout << "Nombre de lignes   : " << nb_lignes << endl;
        cout << "Cellules gardées   : " << page_cellules_gardees << " (supprimées : " << page_cellules_supprimees << ")" << endl;
        cout << endl;

        // Mise à jour des compteurs récapitulatifs
        if (foundHD) nb_croixHD_oui++; else nb_croixHD_non++;
        if (foundBG) nb_croixBG_oui++; else nb_croixBG_non++;
        if (aligned) nb_align_oui++;   else nb_align_non++;
        if (f22)     nb_f22_oui++;     else nb_f22_non++;
        repartition_lignes[nb_lignes]++;
        nb_cellules_gardees += page_cellules_gardees;
        nb_cellules_supprimees += page_cellules_supprimees;
    }

    cout << "================== RECAPITULATIF ==================" << endl;
    cout << "Nombre total d'images traitées : " << total_images << endl;
    cout << "Croix HD Détectée   : Oui = " << nb_croixHD_oui << " | Non = " << nb_croixHD_non << endl;
    cout << "Croix BG Détectée   : Oui = " << nb_croixBG_oui << " | Non = " << nb_croixBG_non << endl;
    cout << "Alignement          : Oui = " << nb_align_oui   << " | Non = " << nb_align_non   << endl;
    cout << "Filtre 22           : Oui = " << nb_f22_oui     << " | Non = " << nb_f22_non     << endl;
    cout << "Cellules conservées : " << nb_cellules_gardees << " | Supprimées (vides) : " << nb_cellules_supprimees << endl;
    cout << "Nombre de lignes extraites :" << endl;
    for (const auto& pair : repartition_lignes) {
        cout << "  - " << pair.first << " ligne(s) : " << pair.second << " image(s)" << endl;
    }
    cout << "Répartition des pictogrammes reconnus (par ligne) :" << endl;
    for (const auto& pair : repartition_pictos) {
        cout << "  - " << pair.first << " : " << pair.second << " ligne(s)" << endl;
    }
    cout << "===================================================" << endl;

    return 0;
}