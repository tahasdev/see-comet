package comet.layout

import java.io.File

actual object CometNativeLayoutBridge {
    private var loaded = false
    actual var solveBatchCallCount: Long = 0L

    actual fun resetCallCount() {
        solveBatchCallCount = 0L
    }

    init {
        loaded = tryLoad()
    }

    private fun tryLoad(): Boolean {
        // 1. An explicitly configured path always wins: the layout parity tests
        //    pass -Dcomet.layout.lib=<freshly built dll> so a stale copy on PATH
        //    can never be validated by mistake.
        val customPath = System.getProperty("comet.layout.lib")
        if (customPath != null && File(customPath).exists()) {
            try {
                System.load(File(customPath).absolutePath)
                return true
            } catch (_: Throwable) {}
        }

        // 2. Try standard system library loading
        try {
            System.loadLibrary("comet_layout")
            return true
        } catch (_: Throwable) {}

        // 3. Try relative paths from working directory or project root
        val userDir = System.getProperty("user.dir") ?: "."
        val envLib = System.getenv("COMET_LAYOUT_LIB")
        val candidatePaths = listOfNotNull(
            envLib,
            "$userDir/comet_layout.dll",
            "$userDir/app/comet_layout.dll",
            "$userDir/forge/app_forge/build_clang/comet_layout.dll",
            "$userDir/../../forge/app_forge/build_clang/comet_layout.dll",
            "$userDir/../forge/app_forge/build_clang/comet_layout.dll"
        )

        for (path in candidatePaths) {
            val file = File(path)
            if (file.exists()) {
                try {
                    System.load(file.canonicalPath)
                    return true
                } catch (_: Throwable) {}
            }
        }

        return false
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
