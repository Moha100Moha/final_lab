#include <iostream>
#include <string>
#include <cstdlib>
#include <opencv2/opencv.hpp>
#include "hasher.h"

int main() {
    system("chcp 65001 > nul"); // UTF-8 for Windows terminal

    // ── Step 1: Load image ─────────────────────
    std::string imagePath;
    std::cout << "Enter path to image: ";
    std::getline(std::cin, imagePath);

    cv::Mat image = cv::imread(imagePath, cv::IMREAD_COLOR);
    if (image.empty()) {
        std::cout << "[ERROR] Could not load image: " << imagePath << "\n";
        return 1;
    }
    std::cout << "[OK] Image loaded: "
              << image.cols << "x" << image.rows
              << " pixels, " << image.channels() << " channels\n\n";

    // ── Step 2: Hash the original image ────────
    std::string hash1 = computeSHA256(image);
    std::cout << "SHA-256 (original):\n" << hash1 << "\n\n";

    // ── Step 3: Modify ONE pixel, ONE channel ──
    // We change the Blue channel (index 0) of pixel at (0, 0)
    // from its current value to current+1 (wraps at 255)
    cv::Mat modified = image.clone();
    uchar oldVal = modified.at<cv::Vec3b>(0, 0)[0]; // Blue channel of pixel (0,0)
    uchar newVal = (oldVal + 1) % 256;
    modified.at<cv::Vec3b>(0, 0)[0] = newVal;

    std::cout << "Modified pixel (0,0) Blue channel: "
              << (int)oldVal << " -> " << (int)newVal << "\n\n";

    // ── Step 4: Hash the modified image ────────
    std::string hash2 = computeSHA256(modified);
    std::cout << "SHA-256 (modified):\n" << hash2 << "\n\n";

    // ── Step 5: Compare hashes ─────────────────
    bool match = (hash1 == hash2);
    std::cout << "===== Comparison Result =====\n";
    std::cout << "Hashes match: " << (match ? "YES" : "NO") << "\n";
    if (!match) {
        std::cout << "-> Even a 1-value change in one pixel\n"
                  << "   produces a completely different hash.\n";
    }
    std::cout << "=============================\n\n";

    // ── Step 6: Save results to file ───────────
    saveResultsToFile(hash1, hash2, "hash_results.txt");

    // ── Step 7: Save modified image ───────────
    cv::imwrite("modified_image.png", modified);
    std::cout << "[OK] Modified image saved as: modified_image.png\n";

    return 0;
}
