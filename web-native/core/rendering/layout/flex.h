#pragma once

#include "rendering/box_constraints.h"
#include "dom/node.h"
#include <memory>

namespace comet {

class RenderFlex {
public:
    static Size performLayout(std::shared_ptr<Node> node,
                              const BoxConstraints& constraints);
};

} // namespace comet
