#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef _WIN32
  #ifdef COMET_LAYOUT_BUILD_SHARED
    #define COMET_LAYOUT_API __declspec(dllexport)
  #else
    #define COMET_LAYOUT_API
  #endif
#else
  #define COMET_LAYOUT_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef void* CometLayoutBoxHandle;

typedef struct {
    float left;
    float top;
    float width;
    float height;
} CometRect;

typedef void (*CometMeasureCallback)(
    void* context,
    float minWidth,
    float maxWidth,
    float minHeight,
    float maxHeight,
    float* outWidth,
    float* outHeight
);

// Lifecycle
COMET_LAYOUT_API CometLayoutBoxHandle comet_layout_box_create(void);
COMET_LAYOUT_API void comet_layout_box_destroy(CometLayoutBoxHandle handle);
COMET_LAYOUT_API void comet_layout_box_add_child(CometLayoutBoxHandle parent, CometLayoutBoxHandle child);
COMET_LAYOUT_API void comet_layout_box_remove_child(CometLayoutBoxHandle parent, CometLayoutBoxHandle child);
COMET_LAYOUT_API void comet_layout_box_clear_children(CometLayoutBoxHandle parent);
COMET_LAYOUT_API void comet_layout_box_mark_dirty(CometLayoutBoxHandle handle);

// Style setters
COMET_LAYOUT_API void comet_layout_box_set_flex_direction(CometLayoutBoxHandle handle, int32_t direction);
COMET_LAYOUT_API void comet_layout_box_set_flex_wrap(CometLayoutBoxHandle handle, int32_t wrap);
COMET_LAYOUT_API void comet_layout_box_set_justify_content(CometLayoutBoxHandle handle, int32_t justify);
COMET_LAYOUT_API void comet_layout_box_set_align_items(CometLayoutBoxHandle handle, int32_t align);
COMET_LAYOUT_API void comet_layout_box_set_align_self(CometLayoutBoxHandle handle, int32_t align);
COMET_LAYOUT_API void comet_layout_box_set_flex_grow(CometLayoutBoxHandle handle, float grow);
COMET_LAYOUT_API void comet_layout_box_set_flex_shrink(CometLayoutBoxHandle handle, float shrink);
COMET_LAYOUT_API void comet_layout_box_set_flex_basis(CometLayoutBoxHandle handle, float basis);
COMET_LAYOUT_API void comet_layout_box_set_gap(CometLayoutBoxHandle handle, float gap);

COMET_LAYOUT_API void comet_layout_box_set_width(CometLayoutBoxHandle handle, float width);
COMET_LAYOUT_API void comet_layout_box_set_height(CometLayoutBoxHandle handle, float height);
COMET_LAYOUT_API void comet_layout_box_set_min_size(CometLayoutBoxHandle handle, float minWidth, float minHeight);
COMET_LAYOUT_API void comet_layout_box_set_max_size(CometLayoutBoxHandle handle, float maxWidth, float maxHeight);
COMET_LAYOUT_API void comet_layout_box_set_aspect_ratio(CometLayoutBoxHandle handle, float aspectRatio);

COMET_LAYOUT_API void comet_layout_box_set_padding(CometLayoutBoxHandle handle, float left, float top, float right, float bottom);
COMET_LAYOUT_API void comet_layout_box_set_margin(CometLayoutBoxHandle handle, float left, float top, float right, float bottom);
COMET_LAYOUT_API void comet_layout_box_set_border(CometLayoutBoxHandle handle, float left, float top, float right, float bottom);

// Intrinsic measurement callback (Text, Images, Native Android Views)
COMET_LAYOUT_API void comet_layout_box_set_measure_func(
    CometLayoutBoxHandle handle,
    void* context,
    CometMeasureCallback callback
);

// Solve Layout
COMET_LAYOUT_API void comet_layout_box_solve(
    CometLayoutBoxHandle handle,
    float minWidth,
    float maxWidth,
    float minHeight,
    float maxHeight
);

// Batch Flat Buffer Layout Protocol (Fabric instruction buffer model)
#define COMET_BATCH_HEADER_SIZE 8
#define COMET_BATCH_NODE_STRIDE 32

#define COMET_FIELD_ID 0
#define COMET_FIELD_PARENT_ID 1
#define COMET_FIELD_FLEX_DIRECTION 2
#define COMET_FIELD_JUSTIFY_CONTENT 3
#define COMET_FIELD_ALIGN_ITEMS 4
#define COMET_FIELD_ALIGN_SELF 5
#define COMET_FIELD_FLEX_WRAP 6
#define COMET_FIELD_FLEX_GROW 7
#define COMET_FIELD_FLEX_SHRINK 8
#define COMET_FIELD_FLEX_BASIS 9
#define COMET_FIELD_WIDTH 10
#define COMET_FIELD_HEIGHT 11
#define COMET_FIELD_MIN_WIDTH 12
#define COMET_FIELD_MAX_WIDTH 13
#define COMET_FIELD_MIN_HEIGHT 14
#define COMET_FIELD_MAX_HEIGHT 15
#define COMET_FIELD_PAD_LEFT 16
#define COMET_FIELD_PAD_TOP 17
#define COMET_FIELD_PAD_RIGHT 18
#define COMET_FIELD_PAD_BOTTOM 19
#define COMET_FIELD_MAR_LEFT 20
#define COMET_FIELD_MAR_TOP 21
#define COMET_FIELD_MAR_RIGHT 22
#define COMET_FIELD_MAR_BOTTOM 23
#define COMET_FIELD_GAP 24
#define COMET_FIELD_ASPECT_RATIO 25

// Output slots written in-place by C++ engine
#define COMET_FIELD_OUT_LEFT 26
#define COMET_FIELD_OUT_TOP 27
#define COMET_FIELD_OUT_WIDTH 28
#define COMET_FIELD_OUT_HEIGHT 29

COMET_LAYOUT_API void comet_layout_solve_batch(float* buffer, int32_t length);

// Results
COMET_LAYOUT_API float comet_layout_box_get_width(CometLayoutBoxHandle handle);
COMET_LAYOUT_API float comet_layout_box_get_height(CometLayoutBoxHandle handle);
COMET_LAYOUT_API float comet_layout_box_get_left(CometLayoutBoxHandle handle);
COMET_LAYOUT_API float comet_layout_box_get_top(CometLayoutBoxHandle handle);
COMET_LAYOUT_API void comet_layout_box_get_rect(CometLayoutBoxHandle handle, CometRect* outRect);

#ifdef __cplusplus
}
#endif
