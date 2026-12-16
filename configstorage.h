#pragma once

// jsoncpp is installed under different paths depending on the platform/package:
//   /usr/include/jsoncpp/json/json.h   (Debian/Ubuntu libjsoncpp-dev)
//   /usr/include/json/json.h           (MSYS2, MinGW, Homebrew, upstream installs)
// Pick whichever one the toolchain actually provides instead of guessing by OS.
#if defined(__has_include)
#  if __has_include(<json/json.h>)
#    include <json/json.h>
#  elif __has_include(<jsoncpp/json/json.h>)
#    include <jsoncpp/json/json.h>
#  else
#    error "jsoncpp headers not found (looked for <json/json.h> and <jsoncpp/json/json.h>)"
#  endif
#else
#  include <jsoncpp/json/json.h>
#endif


#include <filesystem>
#include <opencv2/opencv.hpp>
#include <string>

class Config {
public:
  Config(const std::filesystem::path& path);
  Config(const Config& other) = delete;
  Config& operator=(const Config& other) = delete;

  cv::Mat getTransformMatrix(const std::string& satellite, const std::string& channel);
  void setTransfromMatrix(const cv::Mat& matrix, const std::string& satellite, const std::string& channel);

  bool ROIExists(const std::string& key);
  cv::Rect getROI(const std::string& satellite);
  void setROI(const std::string& satellite, const cv::Rect& rect);

private:
  void load();
  void save();

private:
  const std::filesystem::path mConfigPath;
  Json::Value mJsonConfig;
};
