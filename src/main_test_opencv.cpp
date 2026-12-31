//////////////////////////////////////////////////////////////////////////
// Option Images
// Projet, s?ance 1
// th?me : premier pas en OpenCV
// contenu : charge, affiche, r?duction, calcul et affichage d'histogramme
// version : 17.1128
//////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <filesystem>
#include <map>
#include <fstream>

#include "case_vide.hpp"
#include "croix.cpp"
#include "filtre22.cpp"
#include "identifier_picto.hpp"
#include "identifier_taille.hpp" // Détection de la taille du pictogramme (small/medium/large)
#include "segmentation.hpp"
#include "segmentation_cellule.hpp"
#include "take_num_page.hpp"


using namespace std;


using namespace cv;

int main (int argc, char* argv[]) {
    if (argc != 4) {
        cout << "Usage: ./main_test_opencv <chemin sample> <chemin ref> <chemin output>" << endl; // ex: ../sample
        return 1;
    }

    vector<String> fichiers;
    glob(string(argv[1]) + "/*.png", fichiers);

    string fichier_output = argv[3];

    int total_images = 0;
    int nb_croixHD_oui = 0, nb_croixHD_non = 0;
    int nb_croixBG_oui = 0, nb_croixBG_non = 0;
    int nb_align_oui = 0, nb_align_non = 0;
    int nb_f22_oui = 0, nb_f22_non = 0;
    std::map<int, int> repartition_lignes;
    int nb_cells = 0;
    std::map<string, int> repartition_label;

    for (string chemin_image : fichiers) {
        total_images++;

        bool foundHD = false;
        bool foundBG = false;
        bool aligned = false;
        bool f22 = false;
        int nb_lignes = 0;

        //Alignement des images via les mires
        cv::Mat rotated_img = croix(chemin_image.c_str(), &foundHD, &foundBG, &aligned);
        if (rotated_img.empty()) {
            cout << "[ECARTEE - Croix/Alignement] " << chemin_image
                 << " (HD: " << (foundHD ? "Oui" : "Non")
                 << ", BG: " << (foundBG ? "Oui" : "Non")
                 << ", Align: " << (aligned ? "Oui" : "Non") << ")" << endl;
        } else {
            auto [scripterNum, pageNum] = take_num_page(rotated_img);
            char buf_s[4], buf_p[3];
            snprintf(buf_s, sizeof(buf_s), "%03d", scripterNum); // 34 -> "034"
            snprintf(buf_p, sizeof(buf_p), "%02d", pageNum);     // 21 -> "21"

            string scripterStr = buf_s;
            string pageStr = buf_p;
            string idNum = scripterStr + pageStr;          // "03421"
            f22 = filtre22(rotated_img);
            if (f22) {
                cout << "[ECARTEE - Filtre 22] " << chemin_image << " (page: " << idNum << ")" << endl;
            } else {
                //Segmentation des images en lignes
                vector<cv::Mat> lines = ::segmentation(rotated_img);
                nb_lignes = lines.size();
                if (lines.empty()) {
                    cout << "[ECARTEE - Segmentation lignes] " << chemin_image << " (page: " << idNum << ")" << endl;
                }

                //Découpages des lignes en cellules (indice 0 = label)
                for (int i = 0; i < lines.size(); i++) {
                    cv::Mat zoneTaille; //  Zone extraite sous le picto de référence pour identifier la taille
                    vector<cv::Mat> cells = segmentation_cellule(lines[i], &zoneTaille); // Passage de &zoneTaille

                    if (cells.empty()) {
                        cout << "[ECARTEE - Segmentation cellules] " << chemin_image
                             << " (page: " << idNum << ", ligne: " << i << ")" << endl;
                        continue;
                    }
                    nb_cells += cells.size()-1;

                    string label = identifier_pictogramme(cells[0],argv[2],0.50);
                    if (label.empty()) {
                        cout << "[ECARTEE/NON RECONNU - Identification picto] " << chemin_image
                             << " (page: " << idNum << ", ligne: " << i << ")" << endl;
                    }
                    repartition_label[label]+=cells.size()-1;

                    string taille = identifier_taille(zoneTaille, 0.35); // Détermination de la taille de la ligne

                    for (int j = 1; j < cells.size(); j++) { // on exclus le picto de label
                        // Conversion en niveaux de gris
                        cv::Mat cell_gray;
                        if (cells[j].channels() == 3) {
                            cv::cvtColor(cells[j], cell_gray, cv::COLOR_BGR2GRAY);
                        } else {
                            cell_gray = cells[j];
                        }
                        // Si la case est vide, on l'ignore et on passe à la suivante
                        if (case_vide(cell_gray)) {
                            continue;
                        }
                        imwrite(fichier_output + "/" + label + "_" + scripterStr + "_" + pageStr+ "_" + to_string(i) + "_" + to_string(j) + ".png", cells[j]);
                        ofstream fichier_txt(fichier_output + "/" + label + "_" + scripterStr + "_" + pageStr+ "_" + to_string(i) + "_" + to_string(j)  + ".txt");
                        if (fichier_txt.is_open()) {
                            fichier_txt << "label : "<<label << "\n";
                            fichier_txt << "form : "<< idNum << "\n";
                            fichier_txt << "scripter : "<<scripterStr << "\n";
                            fichier_txt << "page : "<<pageStr << "\n";
                            fichier_txt << "row : "<<to_string(i) << "\n";
                            fichier_txt << "column :  "<<to_string(j) << "\n";
                            fichier_txt << "size : " << taille << "\n"; // [ Export de la taille dans le fichier .txt
                        }
                    }
                }
            }
        }

        // Mise à jour des compteurs récapitulatifs
        if (foundHD) nb_croixHD_oui++; else nb_croixHD_non++;
        if (foundBG) nb_croixBG_oui++; else nb_croixBG_non++;
        if (aligned) nb_align_oui++;   else nb_align_non++;
        if (f22)     nb_f22_oui++;     else nb_f22_non++;
        repartition_lignes[nb_lignes]++;
    }

    int nb_line = 0;

    cout << "================== RECAPITULATIF ==================" << endl;
    cout << "Nombre total d'images traitées : " << total_images << endl;
    cout << "Croix HD Détectée : Oui = " << nb_croixHD_oui << " | Non = " << nb_croixHD_non << endl;
    cout << "Croix BG Détectée : Oui = " << nb_croixBG_oui << " | Non = " << nb_croixBG_non << endl;
    cout << "Alignement        : Oui = " << nb_align_oui   << " | Non = " << nb_align_non   << endl;
    cout << "Filtre 22         : Oui = " << nb_f22_oui     << " | Non = " << nb_f22_non     << endl;
    cout << "Nombre de lignes extraites :" << endl;
    for (const auto& pair : repartition_lignes) {
        cout << "  - " << pair.first << " ligne(s) : " << pair.second << " image(s)" << endl;
        nb_line+=pair.second*pair.first;
    }
    cout << "Nombre de cellules extraites : " << nb_cells << "/" << nb_line*5 << endl;
    cout << "Nombre de cellules labelisées : " << endl;
    for (const auto& pair : repartition_label) {
        cout << "  - " << pair.first << " : " << pair.second << " cellule(s)" << endl;
    }
    cout << "===================================================" << endl;

    return 0;
}