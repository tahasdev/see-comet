#pragma once

#include "painting/colors.h"
#include <string>
#include <vector>

namespace comet {

enum class TextTransform {
    None,
    Uppercase,
    Lowercase,
    Capitalize
};

enum class TextAlign {
    Left,
    Center,
    Right,
    Justify
};

enum class TextDecoration {
    None,
    Underline,
    LineThrough,
    Overline
};

struct TextRun {
    std::string text;
    bool isEmoji{false};
};

class TextStyle {
public:
    ColorRGBA color{15, 23, 42, 255};
    float fontSize{16.0f};
    int fontWeight{400}; // 100 to 900 (W3C / Flutter standard)
    bool isBold{false};
    float lineHeight{-1.0f};
    float letterSpacing{0.0f};
    std::string fontFamily{"Segoe UI"};
    TextAlign textAlign{TextAlign::Left};
    TextTransform textTransform{TextTransform::None};
    TextDecoration textDecoration{TextDecoration::None};

    static std::string transform(const std::string& input, TextTransform tt);
    static std::vector<TextRun> splitRuns(const std::string& raw);
};

} // namespace comet
