#include "hasher.h"
#include <openssl/sha.h>
#include <openssl/evp.h>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <iostream>

// ─────────────────────────────────────────────
//  computeSHA256
//  Takes an OpenCV Mat image, feeds its raw
//  pixel bytes into OpenSSL's SHA-256 engine,
//  returns a 64-character hex string
// ─────────────────────────────────────────────
std::string computeSHA256(const cv::Mat& image) {
    // Make sure the image is stored as one continuous block in memory
    cv::Mat continuous = image.isContinuous() ? image : image.clone();

    // Total number of bytes in the image
    size_t dataSize = continuous.total() * continuous.elemSize();
    const unsigned char* data = continuous.data;

    // OpenSSL EVP (modern API — avoids deprecated SHA256() call warnings)
    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    EVP_DigestInit_ex(ctx, EVP_sha256(), nullptr);
    EVP_DigestUpdate(ctx, data, dataSize);

    unsigned char hash[SHA256_DIGEST_LENGTH];
    unsigned int hashLen = 0;
    EVP_DigestFinal_ex(ctx, hash, &hashLen);
    EVP_MD_CTX_free(ctx);

    // Convert raw bytes to readable hex string
    std::ostringstream oss;
    for (unsigned int i = 0; i < hashLen; i++) {
        oss << std::hex << std::setw(2) << std::setfill('0')
            << (int)hash[i];
    }
    return oss.str();
}

// ─────────────────────────────────────────────
//  saveResultsToFile
//  Writes both hashes + match result to a .txt
// ─────────────────────────────────────────────
void saveResultsToFile(const std::string& hash1,
                       const std::string& hash2,
                       const std::string& filepath) {
    std::ofstream file(filepath);
    if (!file.is_open()) {
        std::cout << "[ERROR] Could not write to: " << filepath << "\n";
        return;
    }

    bool match = (hash1 == hash2);

    file << "===== SHA-256 Hash Comparison =====\n\n";
    file << "Hash (original image) :\n" << hash1 << "\n\n";
    file << "Hash (modified image) :\n" << hash2 << "\n\n";
    file << "Match: " << (match ? "YES — identical" : "NO — different") << "\n";
    file.close();

    std::cout << "[OK] Results saved to: " << filepath << "\n";
}
