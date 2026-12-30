/*
 * MIT License
 *
 * Copyright (c) 2026 Stevens Benavides
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#ifndef TCLAY_BRIDGE_H
#define TCLAY_BRIDGE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "vendor/clay/clay.h"

typedef struct TClaySizingAxis {
    float min;
    float max;
    float percent;
    uint8_t kind;
} TClaySizingAxis;

typedef struct TClaySizing {
    TClaySizingAxis width;
    TClaySizingAxis height;
} TClaySizing;

typedef struct TClayChildAlignment {
    uint8_t x;
    uint8_t y;
} TClayChildAlignment;

typedef struct TClayLayoutConfig {
    TClaySizing sizing;
    Clay_Padding padding;
    uint16_t childGap;
    TClayChildAlignment childAlignment;
    uint8_t layoutDirection;
} TClayLayoutConfig;

typedef struct TClayAspectRatioConfig {
    float aspectRatio;
} TClayAspectRatioConfig;

typedef struct TClayImageConfig {
    void *imageData;
} TClayImageConfig;

typedef struct TClayFloatingAttachPoints {
    uint8_t element;
    uint8_t parent;
} TClayFloatingAttachPoints;

typedef struct TClayFloatingConfig {
    Clay_Vector2 offset;
    Clay_Dimensions expand;
    uint32_t parentId;
    int16_t zIndex;
    TClayFloatingAttachPoints attachPoints;
    uint8_t pointerCaptureMode;
    uint8_t attachTo;
    uint8_t clipTo;
} TClayFloatingConfig;

typedef struct TClayCustomConfig {
    void *customData;
} TClayCustomConfig;

typedef struct TClayClipConfig {
    bool horizontal;
    bool vertical;
    Clay_Vector2 childOffset;
} TClayClipConfig;

typedef struct TClayBorderConfig {
    Clay_Color color;
    Clay_BorderWidth width;
} TClayBorderConfig;

typedef struct TClayTransitionEnterConfig {
    Clay_TransitionData (*setInitialState)(Clay_TransitionData, Clay_TransitionProperty);
    uint8_t trigger;
} TClayTransitionEnterConfig;

typedef struct TClayTransitionExitConfig {
    Clay_TransitionData (*setFinalState)(Clay_TransitionData, Clay_TransitionProperty);
    uint8_t trigger;
    uint8_t siblingOrdering;
} TClayTransitionExitConfig;

typedef struct TClayTransitionConfig {
    bool (*handler)(Clay_TransitionCallbackArguments);
    float duration;
    uint32_t properties;
    uint8_t interactionHandling;
    TClayTransitionEnterConfig enter;
    TClayTransitionExitConfig exit;
} TClayTransitionConfig;

typedef struct TClayElementConfig {
    TClayLayoutConfig layout;
    Clay_Color backgroundColor;
    Clay_Color overlayColor;
    Clay_CornerRadius cornerRadius;
    TClayAspectRatioConfig aspectRatio;
    TClayImageConfig image;
    TClayFloatingConfig floating;
    TClayCustomConfig custom;
    TClayClipConfig clip;
    TClayBorderConfig border;
    TClayTransitionConfig transition;
    void *userData;
} TClayElementConfig;

typedef struct TClayArena {
    uintptr_t nextAllocation;
    size_t capacity;
    char *memory;
    bool owned;
} TClayArena;

typedef struct TClayErrorHandler {
    void (*callback)(Clay_ErrorData);
    void *userData;
} TClayErrorHandler;

typedef struct TClayRenderCommands {
    int32_t capacity;
    int32_t length;
    void *internalArray;
} TClayRenderCommands;

uint32_t tclay_min_memory_size(void);
void tclay_create_arena(TClayArena *out, size_t capacity);
void tclay_create_arena_with_memory(TClayArena *out, size_t capacity, void *memory);
void tclay_destroy_arena(TClayArena *arena);
void tclay_make_error_handler(
    TClayErrorHandler *out,
    void (*callback)(Clay_ErrorData),
    void *userData
);
void *tclay_initialize(
    const TClayArena *arena,
    const Clay_Dimensions *dimensions,
    const TClayErrorHandler *handler
);
void *tclay_get_current_context(void);
void tclay_set_current_context(void *context);

void tclay_set_pointer_state(const Clay_Vector2 *position, bool pointerDown);
void tclay_get_pointer_state(Clay_PointerData *out);
void tclay_update_scroll_containers(
    bool enableDragScrolling,
    const Clay_Vector2 *scrollDelta,
    float deltaTime
);
void tclay_get_scroll_offset(Clay_Vector2 *out);
void tclay_set_layout_dimensions(const Clay_Dimensions *dimensions);
void tclay_get_layout_dimensions(Clay_Dimensions *out);
void tclay_begin_layout(void);
void tclay_end_layout(TClayRenderCommands *out, float deltaTime);
uint32_t tclay_get_open_element_id(void);
void tclay_get_element_id(Clay_ElementId *out, const Clay_String *idString);
void tclay_get_element_id_with_index(
    Clay_ElementId *out,
    const Clay_String *idString,
    uint32_t index
);
void tclay_hash_string(Clay_ElementId *out, const Clay_String *key, uint32_t seed);
void tclay_hash_string_with_offset(
    Clay_ElementId *out,
    const Clay_String *key,
    uint32_t offset,
    uint32_t seed
);
void tclay_get_element_data(Clay_ElementData *out, const Clay_ElementId *id);
bool tclay_hovered(void);
void tclay_on_hover(void (*callback)(Clay_ElementId, Clay_PointerData, void *), void *userData);
bool tclay_pointer_over(const Clay_ElementId *elementId);
void tclay_get_pointer_over_ids(Clay_ElementIdArray *out);
void tclay_get_scroll_container_data(Clay_ScrollContainerData *out, const Clay_ElementId *id);
void tclay_set_measure_text(
    Clay_Dimensions (*callback)(Clay_StringSlice, Clay_TextElementConfig *, void *),
    void *userData
);
void tclay_set_query_scroll_offset(Clay_Vector2 (*callback)(uint32_t, void *), void *userData);
void *tclay_render_command_get(const TClayRenderCommands *commands, int32_t index);

void tclay_open_element(void);
void tclay_open_element_with_id(const Clay_ElementId *elementId);
void tclay_configure_element(const TClayElementConfig *config);
void tclay_close_element(void);
void tclay_open_text_element(const Clay_String *text, const Clay_TextElementConfig *config);
void tclay_set_transition_handler(
    TClayElementConfig *config,
    bool (*handler)(Clay_TransitionCallbackArguments),
    float duration,
    uint32_t properties
);
void tclay_set_transition_interaction(TClayElementConfig *config, uint8_t interactionHandling);
void tclay_set_transition_enter(
    TClayElementConfig *config,
    Clay_TransitionData (*setInitialState)(Clay_TransitionData, Clay_TransitionProperty),
    uint8_t trigger
);
void tclay_set_transition_exit(
    TClayElementConfig *config,
    Clay_TransitionData (*setFinalState)(Clay_TransitionData, Clay_TransitionProperty),
    uint8_t trigger,
    uint8_t siblingOrdering
);
void tclay_clear_transition(TClayElementConfig *config);

uint8_t tclay_render_command_type(const void *command);
void tclay_render_command_bounding_box(const void *command, Clay_BoundingBox *out);
uint32_t tclay_render_command_id(const void *command);
int16_t tclay_render_command_z_index(const void *command);
void *tclay_render_command_user_data(const void *command);
void tclay_render_command_text_data(const void *command, Clay_TextRenderData *out);
void tclay_render_command_rectangle_data(const void *command, Clay_RectangleRenderData *out);
void tclay_render_command_image_data(const void *command, Clay_ImageRenderData *out);
void tclay_render_command_custom_data(const void *command, Clay_CustomRenderData *out);
void tclay_render_command_clip_data(const void *command, Clay_ClipRenderData *out);
void tclay_render_command_overlay_color_data(
    const void *command,
    Clay_OverlayColorRenderData *out
);
void tclay_render_command_border_data(const void *command, Clay_BorderRenderData *out);

void tclay_set_debug_mode_enabled(bool enabled);
bool tclay_is_debug_mode_enabled(void);
void tclay_set_culling_enabled(bool enabled);
void tclay_set_external_scroll_handling_enabled(bool enabled);
int32_t tclay_get_max_element_count(void);
void tclay_set_max_element_count(int32_t maxElementCount);
int32_t tclay_get_max_measure_text_cache_word_count(void);
void tclay_set_max_measure_text_cache_word_count(int32_t maxMeasureTextCacheWordCount);
void tclay_reset_measure_text_cache(void);
bool tclay_ease_out(const Clay_TransitionCallbackArguments *arguments);
void tclay_get_debug_highlight_color(Clay_Color *out);
void tclay_set_debug_highlight_color(const Clay_Color *color);
uint32_t tclay_get_debug_view_width(void);
void tclay_set_debug_view_width(uint32_t width);

size_t tclay_sizeof_element_config(void);
size_t tclay_offsetof_element_config_transition(void);
size_t tclay_sizeof_layout_config(void);
size_t tclay_sizeof_sizing_axis(void);
size_t tclay_sizeof_floating_config(void);
size_t tclay_sizeof_clip_config(void);
size_t tclay_sizeof_border_config(void);
size_t tclay_sizeof_transition_config(void);
size_t tclay_sizeof_arena(void);
size_t tclay_sizeof_error_handler(void);
size_t tclay_sizeof_render_commands(void);
size_t tclay_sizeof_text_config(void);

#endif
