#include "identifier_taille.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <unordered_map>
#include <vector>

namespace {

// Prépare une image (zone de texte extraite ou référence) : binarisation Otsu inversée,
// filtrage des composantes connexes parasites et centrage en conservant le ratio dans 120x40
cv::Mat preparer_image_taille(const cv::Mat& img) {
    if (img.empty()) return cv::Mat();

    cv::Mat gray;
    if (img.channels() > 1) {
        cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);
    } else {
        gray = img.clone();
    }

    cv::Mat blurred;
    cv::GaussianBlur(gray, blurred, cv::Size(3, 3), 0);

    cv::Mat bin;
    cv::threshold(blurred, bin, 0, 255, cv::THRESH_BINARY_INV | cv::THRESH_OTSU);

    cv::Mat labels, stats, centroids;
    int nLabels = cv::connectedComponentsWithStats(bin, labels, stats, centroids, 8);
    if (nLabels <= 1) return cv::Mat();

    cv::Mat maskTexte = cv::Mat::zeros(bin.size(), CV_8U);
    cv::Rect bboxTexte;
    bool trouve = false;

    for (int i = 1; i < nLabels; ++i) {
        int x = stats.at<int>(i, cv::CC_STAT_LEFT);
        int y = stats.at<int>(i, cv::CC_STAT_TOP);
        int w = stats.at<int>(i, cv::CC_STAT_WIDTH);
        int h = stats.at<int>(i, cv::CC_STAT_HEIGHT);
        int area = stats.at<int>(i, cv::CC_STAT_AREA);

        bool toucheBordHorizontal = (x <= 1) || (x + w >= bin.cols - 1);
        if (area < 15 || h < 5 || (toucheBordHorizontal && h > bin.rows * 0.7)) {
            continue;
        }

        cv::Rect compRect(x, y, w, h);
        maskTexte(compRect).setTo(255);
        bboxTexte = trouve ? (bboxTexte | compRect) : compRect;
        trouve = true;
    }

    if (!trouve || bboxTexte.width <= 0 || bboxTexte.height <= 0) {
        return cv::Mat();
    }

    cv::Mat crop = maskTexte(bboxTexte);

    // Redimensionnement avec conservation du ratio d'aspect dans une toile 120x40
    const int targetW = 120;
    const int targetH = 40;
    const int pad = 4;
    const int availW = std::max(1, targetW - 2 * pad);
    const int availH = std::max(1, targetH - 2 * pad);

    double scale = std::min(
        static_cast<double>(availW) / static_cast<double>(crop.cols),
        static_cast<double>(availH) / static_cast<double>(crop.rows)
    );

    int newW = std::max(1, static_cast<int>(std::round(crop.cols * scale)));
    int newH = std::max(1, static_cast<int>(std::round(crop.rows * scale)));

    cv::Mat resizedCrop;
    cv::resize(crop, resizedCrop, cv::Size(newW, newH), 0, 0, cv::INTER_AREA);

    cv::Mat canvas = cv::Mat::zeros(targetH, targetW, CV_8U);
    int offsetX = (targetW - newW) / 2;
    int offsetY = (targetH - newH) / 2;
    resizedCrop.copyTo(canvas(cv::Rect(offsetX, offsetY, newW, newH)));

    cv::Mat outFloat;
    canvas.convertTo(outFloat, CV_32F, 1.0 / 255.0);
    return outFloat;
}

// Calcule un score de correspondance normalisé entre l'image préparée et une référence
double score_correspondance(const cv::Mat& a, const cv::Mat& b) {
    if (a.empty() || b.empty() || a.size() != b.size()) return -1.0;

    cv::Mat res;
    cv::matchTemplate(a, b, res, cv::TM_CCOEFF_NORMED);
    double minVal = 0.0, maxVal = 0.0;
    cv::minMaxLoc(res, &minVal, &maxVal);
    return maxVal;
}

// Charge et met en cache les images de référence ("small", "medium", "large")
const std::unordered_map<std::string, cv::Mat>& charger_refs(const std::string& dossier_ref) {
    static std::string dossier_cache;
    static std::unordered_map<std::string, cv::Mat> cache;
    const std::vector<std::string> tailles = {"small", "medium", "large"};

    if (dossier_cache != dossier_ref) {
        cache.clear();
        dossier_cache = dossier_ref;
        for (const auto& t : tailles) {
            std::string chemin_ref = dossier_ref + "/" + t + ".png";
            if (!std::filesystem::exists(chemin_ref)) continue;
            cv::Mat img_ref = cv::imread(chemin_ref, cv::IMREAD_UNCHANGED);
            cv::Mat prep = preparer_image_taille(img_ref);
            if (!prep.empty()) {
                cache[t] = prep;
            }
        }
    }
    return cache;
}

} // namespace

// Identifie la taille ("small", "medium", "large") si le meilleur score dépasse `seuil`, sinon ""
std::string identifier_taille(const cv::Mat& zoneTaille, double seuil) {
    cv::Mat candidate = preparer_image_taille(zoneTaille);
    if (candidate.empty()) return "";

    std::string dossier_ref = std::filesystem::exists("taille_ref") ? "taille_ref" : "../taille_ref";
    if (!std::filesystem::exists(dossier_ref)) {
        std::cerr << "Attention : dossier taille_ref introuvable (" << dossier_ref << ")." << std::endl;
        return "";
    }

    const auto& refs = charger_refs(dossier_ref);
    if (refs.empty()) return "";

    std::string meilleure_taille;
    double meilleur_score = seuil;

    for (const auto& [t, ref_prep] : refs) {
        double score = score_correspondance(candidate, ref_prep);
        if (score > meilleur_score) {
            meilleur_score = score;
            meilleure_taille = t;
        }
    }

    return meilleure_taille;
}