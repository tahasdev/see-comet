package comet.layout

/**
 * High-performance flat buffer protocol for single-crossing JNI layout solving.
 * Mirrors the Fabric instruction buffer approach to eliminate per-node JNI overhead.
 *
 * Header: 8 floats
 * Per-Node: 32 floats (128 bytes, exactly 2 CPU L1 cache lines)
 */
object CometBatchLayoutProtocol {
    const val HEADER_SIZE = 8
    const val NODE_STRIDE = 32

    // Header offsets
    const val HDR_NODE_COUNT = 0
    const val HDR_AVAIL_WIDTH = 1
    const val HDR_AVAIL_HEIGHT = 2
    const val HDR_MIN_WIDTH = 3
    const val HDR_MIN_HEIGHT = 4
    const val HDR_MAX_WIDTH = 5
    const val HDR_MAX_HEIGHT = 6
    const val HDR_ROOT_ID = 7

    // Node field offsets
    const val FIELD_ID = 0
    const val FIELD_PARENT_ID = 1
    const val FIELD_FLEX_DIRECTION = 2
    const val FIELD_JUSTIFY_CONTENT = 3
    const val FIELD_ALIGN_ITEMS = 4
    const val FIELD_ALIGN_SELF = 5
    const val FIELD_FLEX_WRAP = 6
    const val FIELD_FLEX_GROW = 7
    const val FIELD_FLEX_SHRINK = 8
    const val FIELD_FLEX_BASIS = 9
    const val FIELD_WIDTH = 10
    const val FIELD_HEIGHT = 11
    const val FIELD_MIN_WIDTH = 12
    const val FIELD_MAX_WIDTH = 13
    const val FIELD_MIN_HEIGHT = 14
    const val FIELD_MAX_HEIGHT = 15
    const val FIELD_PAD_LEFT = 16
    const val FIELD_PAD_TOP = 17
    const val FIELD_PAD_RIGHT = 18
    const val FIELD_PAD_BOTTOM = 19
    const val FIELD_MAR_LEFT = 20
    const val FIELD_MAR_TOP = 21
    const val FIELD_MAR_RIGHT = 22
    const val FIELD_MAR_BOTTOM = 23
    const val FIELD_GAP = 24
    const val FIELD_ASPECT_RATIO = 25

    // Output offsets (written back in-place by C++ engine)
    const val FIELD_OUT_LEFT = 26
    const val FIELD_OUT_TOP = 27
    const val FIELD_OUT_WIDTH = 28
    const val FIELD_OUT_HEIGHT = 29

    // The two slots reserved when the protocol was written.
    //
    // FIELD_LAYOUT_MODE declares the algorithm for the node instead of letting
    // the native side sniff it. 0 keeps every existing caller on the legacy
    // path, so the new engine only ever sees batches that opted in.
    const val FIELD_LAYOUT_MODE = 30
    const val FIELD_FLAGS = 31

    /** LayoutAlgorithm.Leaf: the node's width/height are already measured. */
    const val LAYOUT_MODE_LEAF = 0

    /** Compose Row/Column (RowColumnMeasurePolicy). */
    const val LAYOUT_MODE_COMPOSE_ROW_COLUMN = 1

    /** Compose Box. Declared, but the batch wire has no 2D alignment yet. */
    const val LAYOUT_MODE_COMPOSE_BOX = 2

    /** CSS flexbox (the web kernel). */
    const val LAYOUT_MODE_CSS_FLEX = 3

    /** Modifier.weight(fill = false): keep the child at its intrinsic size. */
    const val FLAG_WEIGHT_NO_FILL = 1

    /** Box: matchParentSize(). */
    const val FLAG_MATCH_PARENT_SIZE = 2
}

// ... (Batch encoder & layout solver integration omitted in public showcase)
