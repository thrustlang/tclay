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

#include "tclay_bridge.h"

#include <stdlib.h>

void Clay_SetExternalScrollHandlingEnabled(bool enabled);

_Static_assert(sizeof(TClaySizingAxis) == 16, "TClaySizingAxis layout changed");
_Static_assert(sizeof(TClaySizing) == 32, "TClaySizing layout changed");
_Static_assert(sizeof(TClayLayoutConfig) == 48, "TClayLayoutConfig layout changed");
_Static_assert(sizeof(TClayFloatingConfig) == 28, "TClayFloatingConfig layout changed");
_Static_assert(sizeof(TClayClipConfig) == 12, "TClayClipConfig layout changed");
_Static_assert(sizeof(TClayBorderConfig) == 28, "TClayBorderConfig layout changed");
_Static_assert(sizeof(TClayTransitionConfig) == 56, "TClayTransitionConfig layout changed");
_Static_assert(offsetof(TClayTransitionConfig, enter) == 24, "TClayTransitionConfig enter offset changed");
_Static_assert(offsetof(TClayTransitionConfig, exit) == 40, "TClayTransitionConfig exit offset changed");
_Static_assert(offsetof(TClayElementConfig, image) == 104, "TClayElementConfig image offset changed");
_Static_assert(offsetof(TClayElementConfig, transition) == 192, "TClayElementConfig transition offset changed");
_Static_assert(sizeof(TClayElementConfig) == 256, "TClayElementConfig layout changed");

static Clay_SizingAxis tclay_translate_sizing_axis(TClaySizingAxis axis) {
    Clay_SizingAxis translated = CLAY__DEFAULT_STRUCT;
    translated.type = (Clay__SizingType)axis.kind;

    if ((uint8_t)translated.type == (uint8_t)CLAY__SIZING_TYPE_PERCENT) {
        translated.size.percent = axis.percent;
    } else {
        translated.size.minMax.min = axis.min;
        translated.size.minMax.max = axis.max;
    }

    return translated;
}

static Clay_LayoutConfig tclay_translate_layout_config(TClayLayoutConfig layout) {
    Clay_LayoutConfig translated = CLAY__DEFAULT_STRUCT;

    translated.sizing.width = tclay_translate_sizing_axis(layout.sizing.width);
    translated.sizing.height = tclay_translate_sizing_axis(layout.sizing.height);
    translated.padding.left = layout.padding.left;
    translated.padding.right = layout.padding.right;
    translated.padding.top = layout.padding.top;
    translated.padding.bottom = layout.padding.bottom;
    translated.childGap = layout.childGap;
    translated.childAlignment.x = (Clay_LayoutAlignmentX)layout.childAlignment.x;
    translated.childAlignment.y = (Clay_LayoutAlignmentY)layout.childAlignment.y;
    translated.layoutDirection = (Clay_LayoutDirection)layout.layoutDirection;

    return translated;
}

static Clay_ElementDeclaration tclay_translate_element_config(const TClayElementConfig *config) {
    Clay_ElementDeclaration declaration = CLAY__DEFAULT_STRUCT;

    declaration.layout = tclay_translate_layout_config(config->layout);
    declaration.backgroundColor = config->backgroundColor;
    declaration.overlayColor = config->overlayColor;
    declaration.cornerRadius = config->cornerRadius;
    declaration.aspectRatio.aspectRatio = config->aspectRatio.aspectRatio;
    declaration.image.imageData = config->image.imageData;

    declaration.floating.offset = config->floating.offset;
    declaration.floating.expand = config->floating.expand;
    declaration.floating.parentId = config->floating.parentId;
    declaration.floating.zIndex = config->floating.zIndex;
    declaration.floating.attachPoints.element =
        (Clay_FloatingAttachPointType)config->floating.attachPoints.element;
    declaration.floating.attachPoints.parent =
        (Clay_FloatingAttachPointType)config->floating.attachPoints.parent;
    declaration.floating.pointerCaptureMode =
        (Clay_PointerCaptureMode)config->floating.pointerCaptureMode;
    declaration.floating.attachTo = (Clay_FloatingAttachToElement)config->floating.attachTo;
    declaration.floating.clipTo = (Clay_FloatingClipToElement)config->floating.clipTo;

    declaration.custom.customData = config->custom.customData;
    declaration.clip.horizontal = config->clip.horizontal;
    declaration.clip.vertical = config->clip.vertical;
    declaration.clip.childOffset = config->clip.childOffset;

    declaration.border.color = config->border.color;
    declaration.border.width = config->border.width;

    declaration.transition.handler = config->transition.handler;
    declaration.transition.duration = config->transition.duration;
    declaration.transition.properties =
        (Clay_TransitionProperty)config->transition.properties;
    declaration.transition.interactionHandling =
        (Clay_TransitionInteractionHandlingType)config->transition.interactionHandling;
    declaration.transition.enter.setInitialState =
        config->transition.enter.setInitialState;
    declaration.transition.enter.trigger =
        (Clay_TransitionEnterTriggerType)config->transition.enter.trigger;
    declaration.transition.exit.setFinalState =
        config->transition.exit.setFinalState;
    declaration.transition.exit.trigger =
        (Clay_TransitionExitTriggerType)config->transition.exit.trigger;
    declaration.transition.exit.siblingOrdering =
        (Clay_ExitTransitionSiblingOrdering)config->transition.exit.siblingOrdering;

    declaration.userData = config->userData;

    return declaration;
}

uint32_t tclay_min_memory_size(void) {
    return Clay_MinMemorySize();
}

void tclay_create_arena(TClayArena *out, size_t capacity) {
    if (out == NULL) {
        return;
    }

    void *memory = capacity > 0 ? malloc(capacity) : NULL;
    Clay_Arena arena = Clay_CreateArenaWithCapacityAndMemory(capacity, memory);

    out->nextAllocation = arena.nextAllocation;
    out->capacity = arena.capacity;
    out->memory = arena.memory;
    out->owned = memory != NULL;
}

void tclay_create_arena_with_memory(TClayArena *out, size_t capacity, void *memory) {
    if (out == NULL) {
        return;
    }

    Clay_Arena arena = Clay_CreateArenaWithCapacityAndMemory(capacity, memory);

    out->nextAllocation = arena.nextAllocation;
    out->capacity = arena.capacity;
    out->memory = arena.memory;
    out->owned = false;
}

void tclay_destroy_arena(TClayArena *arena) {
    if (arena == NULL) {
        return;
    }

    void *currentContext = (void *)Clay_GetCurrentContext();
    uintptr_t memoryStart = (uintptr_t)arena->memory;
    uintptr_t memoryEnd = memoryStart + arena->capacity;
    uintptr_t contextAddress = (uintptr_t)currentContext;

    if (currentContext != NULL && contextAddress >= memoryStart && contextAddress < memoryEnd) {
        Clay_SetCurrentContext(NULL);
    }

    if (arena->owned && arena->memory != NULL) {
        free(arena->memory);
    }

    arena->nextAllocation = 0;
    arena->capacity = 0;
    arena->memory = NULL;
    arena->owned = false;
}

void tclay_make_error_handler(
    TClayErrorHandler *out,
    void (*callback)(Clay_ErrorData),
    void *userData
) {
    if (out == NULL) {
        return;
    }

    out->callback = callback;
    out->userData = userData;
}

void *tclay_initialize(
    const TClayArena *arena,
    const Clay_Dimensions *dimensions,
    const TClayErrorHandler *handler
) {
    Clay_Arena clayArena = CLAY__DEFAULT_STRUCT;
    Clay_ErrorHandler clayHandler = CLAY__DEFAULT_STRUCT;
    Clay_Dimensions clayDimensions = CLAY__DEFAULT_STRUCT;

    if (arena != NULL) {
        clayArena.nextAllocation = arena->nextAllocation;
        clayArena.capacity = arena->capacity;
        clayArena.memory = arena->memory;
    }
    if (dimensions != NULL) {
        clayDimensions = *dimensions;
    }
    if (handler != NULL) {
        clayHandler.errorHandlerFunction = handler->callback;
        clayHandler.userData = handler->userData;
    }

    return (void *)Clay_Initialize(clayArena, clayDimensions, clayHandler);
}

void *tclay_get_current_context(void) {
    return (void *)Clay_GetCurrentContext();
}

void tclay_set_current_context(void *context) {
    Clay_SetCurrentContext((Clay_Context *)context);
}

void tclay_set_pointer_state(const Clay_Vector2 *position, bool pointerDown) {
    Clay_Vector2 value = CLAY__DEFAULT_STRUCT;
    if (position != NULL) {
        value = *position;
    }
    Clay_SetPointerState(value, pointerDown);
}

void tclay_get_pointer_state(Clay_PointerData *out) {
    if (out != NULL) {
        *out = Clay_GetPointerState();
    }
}

void tclay_update_scroll_containers(
    bool enableDragScrolling,
    const Clay_Vector2 *scrollDelta,
    float deltaTime
) {
    Clay_Vector2 delta = CLAY__DEFAULT_STRUCT;
    if (scrollDelta != NULL) {
        delta = *scrollDelta;
    }
    Clay_UpdateScrollContainers(enableDragScrolling, delta, deltaTime);
}

void tclay_get_scroll_offset(Clay_Vector2 *out) {
    if (out != NULL) {
        *out = Clay_GetScrollOffset();
    }
}

void tclay_set_layout_dimensions(const Clay_Dimensions *dimensions) {
    Clay_Dimensions value = CLAY__DEFAULT_STRUCT;
    if (dimensions != NULL) {
        value = *dimensions;
    }
    Clay_SetLayoutDimensions(value);
}

void tclay_get_layout_dimensions(Clay_Dimensions *out) {
    if (out != NULL) {
        *out = Clay_GetLayoutDimensions();
    }
}

void tclay_begin_layout(void) {
    Clay_BeginLayout();
}

void tclay_end_layout(TClayRenderCommands *out, float deltaTime) {
    if (out == NULL) {
        return;
    }

    Clay_RenderCommandArray commands = Clay_EndLayout(deltaTime);
    out->capacity = commands.capacity;
    out->length = commands.length;
    out->internalArray = (void *)commands.internalArray;
}

uint32_t tclay_get_open_element_id(void) {
    return Clay_GetOpenElementId();
}

void tclay_get_element_id(Clay_ElementId *out, const Clay_String *idString) {
    if (out == NULL) {
        return;
    }

    Clay_String value = CLAY__DEFAULT_STRUCT;
    if (idString != NULL) {
        value = *idString;
    }
    *out = Clay_GetElementId(value);
}

void tclay_get_element_id_with_index(
    Clay_ElementId *out,
    const Clay_String *idString,
    uint32_t index
) {
    if (out == NULL) {
        return;
    }

    Clay_String value = CLAY__DEFAULT_STRUCT;
    if (idString != NULL) {
        value = *idString;
    }
    *out = Clay_GetElementIdWithIndex(value, index);
}

void tclay_hash_string(Clay_ElementId *out, const Clay_String *key, uint32_t seed) {
    if (out == NULL) {
        return;
    }

    Clay_String value = CLAY__DEFAULT_STRUCT;
    if (key != NULL) {
        value = *key;
    }
    *out = Clay__HashString(value, seed);
}

void tclay_hash_string_with_offset(
    Clay_ElementId *out,
    const Clay_String *key,
    uint32_t offset,
    uint32_t seed
) {
    if (out == NULL) {
        return;
    }

    Clay_String value = CLAY__DEFAULT_STRUCT;
    if (key != NULL) {
        value = *key;
    }
    *out = Clay__HashStringWithOffset(value, offset, seed);
}

void tclay_get_element_data(Clay_ElementData *out, const Clay_ElementId *id) {
    if (out == NULL) {
        return;
    }

    Clay_ElementId value = CLAY__DEFAULT_STRUCT;
    if (id != NULL) {
        value = *id;
    }
    *out = Clay_GetElementData(value);
}

bool tclay_hovered(void) {
    return Clay_Hovered();
}

void tclay_on_hover(void (*callback)(Clay_ElementId, Clay_PointerData, void *), void *userData) {
    Clay_OnHover(callback, userData);
}

bool tclay_pointer_over(const Clay_ElementId *elementId) {
    Clay_ElementId value = CLAY__DEFAULT_STRUCT;
    if (elementId != NULL) {
        value = *elementId;
    }
    return Clay_PointerOver(value);
}

void tclay_get_pointer_over_ids(Clay_ElementIdArray *out) {
    if (out != NULL) {
        *out = Clay_GetPointerOverIds();
    }
}

void tclay_get_scroll_container_data(Clay_ScrollContainerData *out, const Clay_ElementId *id) {
    if (out == NULL) {
        return;
    }

    Clay_ElementId value = CLAY__DEFAULT_STRUCT;
    if (id != NULL) {
        value = *id;
    }
    *out = Clay_GetScrollContainerData(value);
}

void tclay_set_measure_text(
    Clay_Dimensions (*callback)(Clay_StringSlice, Clay_TextElementConfig *, void *),
    void *userData
) {
    Clay_SetMeasureTextFunction(callback, userData);
}

void tclay_set_query_scroll_offset(Clay_Vector2 (*callback)(uint32_t, void *), void *userData) {
    Clay_SetQueryScrollOffsetFunction(callback, userData);
}

void *tclay_render_command_get(const TClayRenderCommands *commands, int32_t index) {
    if (commands == NULL) {
        return NULL;
    }

    Clay_RenderCommandArray array = CLAY__DEFAULT_STRUCT;
    array.capacity = commands->capacity;
    array.length = commands->length;
    array.internalArray = (Clay_RenderCommand *)commands->internalArray;
    return (void *)Clay_RenderCommandArray_Get(&array, index);
}

void tclay_open_element(void) {
    Clay__OpenElement();
}

void tclay_open_element_with_id(const Clay_ElementId *elementId) {
    Clay_ElementId value = CLAY__DEFAULT_STRUCT;
    if (elementId != NULL) {
        value = *elementId;
    }
    Clay__OpenElementWithId(value);
}

void tclay_configure_element(const TClayElementConfig *config) {
    if (config == NULL) {
        return;
    }

    Clay_ElementDeclaration declaration = tclay_translate_element_config(config);
    Clay__ConfigureOpenElementPtr(&declaration);
}

void tclay_close_element(void) {
    Clay__CloseElement();
}

void tclay_open_text_element(const Clay_String *text, const Clay_TextElementConfig *config) {
    Clay_String textValue = CLAY__DEFAULT_STRUCT;
    Clay_TextElementConfig configValue = CLAY__DEFAULT_STRUCT;

    if (text != NULL) {
        textValue = *text;
    }
    if (config != NULL) {
        configValue = *config;
    }
    Clay__OpenTextElement(textValue, configValue);
}

void tclay_set_transition_handler(
    TClayElementConfig *config,
    bool (*handler)(Clay_TransitionCallbackArguments),
    float duration,
    uint32_t properties
) {
    if (config == NULL) {
        return;
    }

    config->transition.handler = handler;
    config->transition.duration = duration;
    config->transition.properties = properties;
}

void tclay_set_transition_interaction(TClayElementConfig *config, uint8_t interactionHandling) {
    if (config == NULL) {
        return;
    }

    config->transition.interactionHandling = interactionHandling;
}

void tclay_set_transition_enter(
    TClayElementConfig *config,
    Clay_TransitionData (*setInitialState)(Clay_TransitionData, Clay_TransitionProperty),
    uint8_t trigger
) {
    if (config == NULL) {
        return;
    }

    config->transition.enter.setInitialState = setInitialState;
    config->transition.enter.trigger = trigger;
}

void tclay_set_transition_exit(
    TClayElementConfig *config,
    Clay_TransitionData (*setFinalState)(Clay_TransitionData, Clay_TransitionProperty),
    uint8_t trigger,
    uint8_t siblingOrdering
) {
    if (config == NULL) {
        return;
    }

    config->transition.exit.setFinalState = setFinalState;
    config->transition.exit.trigger = trigger;
    config->transition.exit.siblingOrdering = siblingOrdering;
}

void tclay_clear_transition(TClayElementConfig *config) {
    if (config == NULL) {
        return;
    }

    config->transition.handler = NULL;
    config->transition.duration = 0;
    config->transition.properties = 0;
    config->transition.interactionHandling = 0;
    config->transition.enter.setInitialState = NULL;
    config->transition.enter.trigger = 0;
    config->transition.exit.setFinalState = NULL;
    config->transition.exit.trigger = 0;
    config->transition.exit.siblingOrdering = 0;
}

uint8_t tclay_render_command_type(const void *command) {
    const Clay_RenderCommand *renderCommand = (const Clay_RenderCommand *)command;
    return (uint8_t)renderCommand->commandType;
}

void tclay_render_command_bounding_box(const void *command, Clay_BoundingBox *out) {
    if (out == NULL) {
        return;
    }

    const Clay_RenderCommand *renderCommand = (const Clay_RenderCommand *)command;
    *out = renderCommand->boundingBox;
}

uint32_t tclay_render_command_id(const void *command) {
    const Clay_RenderCommand *renderCommand = (const Clay_RenderCommand *)command;
    return renderCommand->id;
}

int16_t tclay_render_command_z_index(const void *command) {
    const Clay_RenderCommand *renderCommand = (const Clay_RenderCommand *)command;
    return renderCommand->zIndex;
}

void *tclay_render_command_user_data(const void *command) {
    const Clay_RenderCommand *renderCommand = (const Clay_RenderCommand *)command;
    return renderCommand->userData;
}

void tclay_render_command_text_data(const void *command, Clay_TextRenderData *out) {
    if (out == NULL) {
        return;
    }

    const Clay_RenderCommand *renderCommand = (const Clay_RenderCommand *)command;
    *out = renderCommand->renderData.text;
}

void tclay_render_command_rectangle_data(const void *command, Clay_RectangleRenderData *out) {
    if (out == NULL) {
        return;
    }

    const Clay_RenderCommand *renderCommand = (const Clay_RenderCommand *)command;
    *out = renderCommand->renderData.rectangle;
}

void tclay_render_command_image_data(const void *command, Clay_ImageRenderData *out) {
    if (out == NULL) {
        return;
    }

    const Clay_RenderCommand *renderCommand = (const Clay_RenderCommand *)command;
    *out = renderCommand->renderData.image;
}

void tclay_render_command_custom_data(const void *command, Clay_CustomRenderData *out) {
    if (out == NULL) {
        return;
    }

    const Clay_RenderCommand *renderCommand = (const Clay_RenderCommand *)command;
    *out = renderCommand->renderData.custom;
}

void tclay_render_command_clip_data(const void *command, Clay_ClipRenderData *out) {
    if (out == NULL) {
        return;
    }

    const Clay_RenderCommand *renderCommand = (const Clay_RenderCommand *)command;
    *out = renderCommand->renderData.clip;
}

void tclay_render_command_overlay_color_data(
    const void *command,
    Clay_OverlayColorRenderData *out
) {
    if (out == NULL) {
        return;
    }

    const Clay_RenderCommand *renderCommand = (const Clay_RenderCommand *)command;
    *out = renderCommand->renderData.overlayColor;
}

void tclay_render_command_border_data(const void *command, Clay_BorderRenderData *out) {
    if (out == NULL) {
        return;
    }

    const Clay_RenderCommand *renderCommand = (const Clay_RenderCommand *)command;
    *out = renderCommand->renderData.border;
}

void tclay_set_debug_mode_enabled(bool enabled) {
    Clay_SetDebugModeEnabled(enabled);
}

bool tclay_is_debug_mode_enabled(void) {
    return Clay_IsDebugModeEnabled();
}

void tclay_set_culling_enabled(bool enabled) {
    Clay_SetCullingEnabled(enabled);
}

void tclay_set_external_scroll_handling_enabled(bool enabled) {
    Clay_SetExternalScrollHandlingEnabled(enabled);
}

int32_t tclay_get_max_element_count(void) {
    return Clay_GetMaxElementCount();
}

void tclay_set_max_element_count(int32_t maxElementCount) {
    Clay_SetMaxElementCount(maxElementCount);
}

int32_t tclay_get_max_measure_text_cache_word_count(void) {
    return Clay_GetMaxMeasureTextCacheWordCount();
}

void tclay_set_max_measure_text_cache_word_count(int32_t maxMeasureTextCacheWordCount) {
    Clay_SetMaxMeasureTextCacheWordCount(maxMeasureTextCacheWordCount);
}

void tclay_reset_measure_text_cache(void) {
    Clay_ResetMeasureTextCache();
}

bool tclay_ease_out(const Clay_TransitionCallbackArguments *arguments) {
    Clay_TransitionCallbackArguments value = CLAY__DEFAULT_STRUCT;
    if (arguments != NULL) {
        value = *arguments;
    }
    return Clay_EaseOut(value);
}

void tclay_get_debug_highlight_color(Clay_Color *out) {
    if (out != NULL) {
        *out = Clay__debugViewHighlightColor;
    }
}

void tclay_set_debug_highlight_color(const Clay_Color *color) {
    if (color != NULL) {
        Clay__debugViewHighlightColor = *color;
    }
}

uint32_t tclay_get_debug_view_width(void) {
    return Clay__debugViewWidth;
}

void tclay_set_debug_view_width(uint32_t width) {
    Clay__debugViewWidth = width;
}

size_t tclay_sizeof_element_config(void) {
    return sizeof(TClayElementConfig);
}

size_t tclay_offsetof_element_config_transition(void) {
    return offsetof(TClayElementConfig, transition);
}

size_t tclay_sizeof_layout_config(void) {
    return sizeof(TClayLayoutConfig);
}

size_t tclay_sizeof_sizing_axis(void) {
    return sizeof(TClaySizingAxis);
}

size_t tclay_sizeof_floating_config(void) {
    return sizeof(TClayFloatingConfig);
}

size_t tclay_sizeof_clip_config(void) {
    return sizeof(TClayClipConfig);
}

size_t tclay_sizeof_border_config(void) {
    return sizeof(TClayBorderConfig);
}

size_t tclay_sizeof_transition_config(void) {
    return sizeof(TClayTransitionConfig);
}

size_t tclay_sizeof_arena(void) {
    return sizeof(TClayArena);
}

size_t tclay_sizeof_error_handler(void) {
    return sizeof(TClayErrorHandler);
}

size_t tclay_sizeof_render_commands(void) {
    return sizeof(TClayRenderCommands);
}

size_t tclay_sizeof_text_config(void) {
    return sizeof(Clay_TextElementConfig);
}
