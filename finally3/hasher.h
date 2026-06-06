#pragma once
#include <string>
#include <opencv2/opencv.hpp>

// Computes SHA-256 hash of raw image pixel data
// Returns the hash as a hex string (64 characters)
std::string computeSHA256(const cv::Mat& image);

// Saves both hashes and comparison result to a .txt file
void saveResultsToFile(const std::string& hash1,
                       const std::string& hash2,
                       const std::string& filepath);
