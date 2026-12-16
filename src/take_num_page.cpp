#include "take_num_page.hpp"

using namespace std;

using namespace cv;
int getMostFrequentPixel(const cv::Mat& mat);

std::pair<int, int> take_num_page (cv::Mat img) {
    if (img.empty()) {
        return {-1, -1};
    }

    Mat imageG;
    cvtColor(img,imageG,COLOR_BGR2GRAY);
    Mat imageB;
    threshold(imageG,imageB,125,255,THRESH_BINARY);
    // fermeture pour eviter le bruit
    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(9, 9));
    cv::Mat closed;
    cv::morphologyEx(imageB, closed, cv::MORPH_CLOSE, kernel);
    // Detecter les contours
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(imageB, contours, hierarchy, RETR_TREE, CHAIN_APPROX_NONE);
    //drawContours(img, contours, -1, Scalar(0, 255, 0), 2);

    //récup carré en haut a droite
    bool rec_ok = false;
    std::vector<int> bin(15, 0);
    for (const auto &cnt : contours) {
        Rect rect = boundingRect(cnt);
        double aspectRatio = static_cast<double>(rect.width) / rect.height;
        double area = cv::contourArea(cnt);
        int blockSize = 46;
        int pas = 10;
        int minWidth = (pas + blockSize) * 15 - 6 + 11; // 5 + 6 de marge sur imgRB
        if (rect.y < img.rows * 0.3 && rect.x > img.cols * 0.4 && aspectRatio > 2.0 && area > 1000
            && rect.height > 30 && rect.width >= minWidth) {
            Mat imgRB= imageB(rect);
            // imshow("fenetre", imgRB);

            //martrice carre 46 de large pas 10 de large
            Mat cropped = imgRB(cv::Range(15, imgRB.rows - 15), cv::Range(5, imgRB.cols - 6));
            int blockIndex = 0; // 4ème bloc (index 0, 1, 2, 3)

            for (blockIndex;blockIndex<15;blockIndex++) {
                cv::Mat cropped1 = cropped(
                    cv::Range::all(),
                    cv::Range((pas+blockSize)*blockIndex+6, (pas+blockSize) *(blockIndex+1)-6)
                );
                bin[blockIndex]=getMostFrequentPixel(cropped1);
            }

            rec_ok = true;
            break;
        }
    }
    if (!rec_ok) {
        // std::cout << "rectangle pas trouvé,seuil pas ok." << std::endl;
    }

    int res = 0;
    for (int i = 0; i < 15; i++) {
        res = (res << 1) + (bin[i] == 255 ? 1 : 0);
    }

    int scripter = res / 100; // 3421 -> 34
    int page = res % 100;     // 3421 -> 21
    return {scripter, page};
}
int getMostFrequentPixel(const cv::Mat& mat) {
    int histSize = 256;
    float range[] = { 0, 256 };
    const float* histRange = { range };
    cv::Mat hist;

    // Calcul de l'histogramme des fréquences
    cv::calcHist(&mat, 1, 0, cv::Mat(), hist, 1, &histSize, &histRange);

    // Recherche du maximum dans l'histogramme
    double maxCount;
    cv::Point maxLoc;
    cv::minMaxLoc(hist, nullptr, &maxCount, nullptr, &maxLoc);

    int mostFrequentVal = maxLoc.y;

    return mostFrequentVal;
}
