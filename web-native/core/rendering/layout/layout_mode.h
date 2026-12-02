#pragma once

namespace comet {

enum class LayoutMode {
    W3C_Standard,    // Full W3C compliance (Flex, Grid, Margin Collapsing)
    Strict_Linear_ON // Compose/Flutter style single-pass O(N) constraints
};

} // namespace comet
