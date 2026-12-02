package comet.layout

/**
 * Low-level multiplatform JNI/native binding to the C++ Comet LinearFlexSolver.
 */
expect object CometNativeLayoutBridge {
    /**
     * Total number of calls dispatched to solveBatch across the engine lifetime.
     */
    var solveBatchCallCount: Long

    /**
     * Resets the solveBatch call counter to 0.
     */
    fun resetCallCount()

    /**
     * Returns true if the native C++ library is loaded and ready.
     */
    fun isAvailable(): Boolean

    /**
     * Solves the layout for the given batch buffer in-place.
     * Stride: 8 floats header, followed by 32 floats per node.
     * Layout coordinates (left, top, width, height) are written directly into slots 26..29.
     *
     * @param buffer The flat float buffer array.
     * @param floatCount Number of active floats (8 + nodeCount * 32).
     * @return 0 on success, non-zero error code otherwise.
     */
    fun solveBatch(buffer: FloatArray, floatCount: Int): Int
}
