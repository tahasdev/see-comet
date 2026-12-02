package comet.layout

actual object CometNativeLayoutBridge {
    private var loaded = false
    actual var solveBatchCallCount: Long = 0L

    actual fun resetCallCount() {
        solveBatchCallCount = 0L
    }

    init {
        try {
            System.loadLibrary("comet_layout")
            loaded = true
        } catch (_: Throwable) {
            loaded = false
        }
    }

    actual fun isAvailable(): Boolean = loaded

    actual fun solveBatch(buffer: FloatArray, floatCount: Int): Int {
        if (!loaded) return -1
        solveBatchCallCount++
        return solveBatchNative(buffer, floatCount)
    }

    @JvmStatic
    private external fun solveBatchNative(buffer: FloatArray, floatCount: Int): Int

    @JvmStatic
    private external fun solveBatchDirectNative(buffer: java.nio.ByteBuffer, floatCount: Int): Int
}
