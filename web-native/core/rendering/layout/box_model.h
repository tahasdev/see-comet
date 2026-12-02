#pragma once

#include "dom/node.h"
#include "rendering/box_constraints.h"
#include <memory>


namespace comet {

class RenderBoxModel {
public:
  static Size performLayout(std::shared_ptr<Node> node,
                            const BoxConstraints &constraints);
  static void layoutPositionedChildren(std::shared_ptr<Node> node,
                                       float containerWidth,
                                       float containerHeight);
};

} // namespace comet
