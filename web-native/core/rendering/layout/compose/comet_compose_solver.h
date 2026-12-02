#pragma once

#include <cstdint>
#include <cstdbool>

namespace comet {

/**
 * Ultra-high-performance Data-Oriented (DOD) layout engine designed specifically
 * for AndroidX Compose and Compose Multiplatform component trees (Row, Column, Box).
 *
 * Operates directly on contiguous flat float buffers without instantiating
 * intermediate LayoutBox or DOM Node objects. Executes full 1,000-node hierarchies
 * in single-digit to low double-digit microseconds.
 */
class CometComposeSolver {
public:
    /**
     * Checks if the batch contains standard linear Compose layouts (no multi-line wrap).
     */
    static bool canHandle(const float* buffer, int32_t length);

    /**
     * Solves the layout in-place directly on the flat buffer.
     * Returns true on success, false if fallback to full W3C flexbox is needed.
     */
    static bool solve(float* buffer, int32_t length);
};

} // namespace comet
