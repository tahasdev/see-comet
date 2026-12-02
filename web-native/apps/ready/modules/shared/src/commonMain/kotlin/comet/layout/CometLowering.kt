package comet.layout

import kotlin.math.max

data class Insets(
    val left: Float = 0f,
    val top: Float = 0f,
    val right: Float = 0f,
    val bottom: Float = 0f
) {
    val horizontal: Float get() = left + right
    val vertical: Float get() = top + bottom

    operator fun plus(other: Insets): Insets =
        Insets(
            left = left + other.left,
            top = top + other.top,
            right = right + other.right,
            bottom = bottom + other.bottom
        )
}

sealed interface VisualLayer {
    val insets: Insets
}

data class BackgroundLayer(
    override val insets: Insets,
    val color: Long
) : VisualLayer

data class BorderLayer(
    override val insets: Insets,
    val width: Float,
    val color: Long
) : VisualLayer

data class HitTestLayer(
    override val insets: Insets,
    val id: String,
    val onClick: () -> Unit
) : VisualLayer

data class LoweredLayoutProperties(
    val outerInsets: Insets,
    val specifiedWidth: Float,
    val specifiedHeight: Float,
    val innerInsets: Insets,
    val weight: Float,
    val visualLayers: List<VisualLayer>
) {
    val totalInsets: Insets get() = outerInsets + innerInsets
}

// ... (Modifier lowering logic omitted in public showcase)
