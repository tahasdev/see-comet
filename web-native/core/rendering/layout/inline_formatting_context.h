#pragma once

#include "rendering/box_constraints.h"
#include "dom/node.h"
#include <memory>
#include <vector>
#include <string>

class SkCanvas;

namespace comet {

struct InlineItem {
    std::shared_ptr<Node> node;
    std::vector<std::shared_ptr<Node>> containers;
    std::string text;
    float width{0.0f};
    float height{0.0f};
    float baseline{0.0f};
    float marginLeft{0.0f};
    float marginRight{0.0f};
    bool isAtomic{false};    // e.g. <img>, inline-block
    bool isLineBreak{false}; // <br>
};

struct LineBox {
    std::vector<InlineItem> items;
    float width{0.0f};
    float height{0.0f};
    float baseline{0.0f};
};

class InlineFormattingContext {
public:
    static bool isInlineLevel(std::shared_ptr<Node> node);
    static bool hasInlineContent(std::shared_ptr<Node> node);
    static Size performLayout(std::shared_ptr<Node> node, const BoxConstraints& constraints);
    static void paint(std::shared_ptr<Node> node, SkCanvas* canvas, float absX, float absY);
    static float measureText(const std::string& text, const CSSStyle& style);

private:
    static void collectInlineItems(std::shared_ptr<Node> node, std::vector<InlineItem>& outItems, float availableWidth, const std::vector<std::shared_ptr<Node>>& parentContainers = {});
};

} // namespace comet
