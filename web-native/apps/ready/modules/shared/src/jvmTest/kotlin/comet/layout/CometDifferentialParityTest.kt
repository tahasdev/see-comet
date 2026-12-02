package comet.layout

import androidx.compose.ui.layout.Measurable
import androidx.compose.ui.layout.MeasureResult
import androidx.compose.ui.layout.MeasureScope
import androidx.compose.ui.layout.Placeable
import androidx.compose.ui.unit.Constraints
import androidx.compose.ui.unit.IntOffset
import androidx.compose.ui.unit.IntSize
import androidx.compose.ui.unit.LayoutDirection
import comet.ui.AlignmentSelf
import comet.ui.CometChildData
import comet.ui.CometMeasurePolicy
import comet.ui.CrossAxisAlignment
import comet.ui.MainAxisAlignment
import kotlin.math.abs
import kotlin.random.Random
import kotlin.test.Test
import kotlin.test.assertEquals
import kotlin.test.assertTrue

class CometDifferentialParityTest {

    private class RecordingPlaceable(
        val childId: Int,
        val w: Int,
        val h: Int,
        val onPlaced: (Int, Int) -> Unit
    ) : Placeable() {
        init {
            measuredSize = IntSize(w, h)
        }

        override fun get(alignmentLine: androidx.compose.ui.layout.AlignmentLine): Int =
            androidx.compose.ui.layout.AlignmentLine.Unspecified

        override fun placeAt(
            position: IntOffset,
            zIndex: Float,
            layerBlock: (androidx.compose.ui.graphics.GraphicsLayerScope.() -> Unit)?
        ) {
            onPlaced(position.x, position.y)
        }
    }

    // ... (Differential parity test cases against Compose oracle omitted in public showcase)
}
