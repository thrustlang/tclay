# Clay 0.14 to tclay parity

This document maps the public Clay 0.14 API to `lib/tclay.thrust`.

## Core functions

| Clay 0.14 | tclay |
| --- | --- |
| `Clay_MinMemorySize` | `minMemorySize()` |
| `Clay_CreateArenaWithCapacityAndMemory` | `createArenaWithMemory(capacity, memory)` (plus `createArena(capacity)` allocating helper) |
| `Clay_Initialize` | `initialize(arena, dimensions, handler)` |
| `Clay_GetCurrentContext` | `getCurrentContext()` |
| `Clay_SetCurrentContext` | `setCurrentContext(context)` |
| `Clay_SetPointerState` | `setPointerState(position, isDown)` |
| `Clay_GetPointerState` | `getPointerState()` |
| `Clay_UpdateScrollContainers` | `updateScrollContainers(enableDragScrolling, scrollDelta, deltaTime)` |
| `Clay_GetScrollOffset` | `getScrollOffset()` |
| `Clay_SetLayoutDimensions` | `setLayoutDimensions(dimensions)` |
| `Clay_GetLayoutDimensions` | `getLayoutDimensions()` |
| `Clay_BeginLayout` | `beginLayout()` |
| `Clay_EndLayout` | `endLayout(deltaTime)` |
| `Clay_GetOpenElementId` | `getOpenElementId()` |
| `Clay_GetElementId` | `getElementId(value)` / `elementId(value)` |
| `Clay_GetElementIdWithIndex` | `getElementIdWithIndex(value, index)` / `elementIdWithIndex(value, index)` |
| `Clay_GetElementData` | `getElementData(id)` |
| `Clay_Hovered` | `hovered()` |
| `Clay_OnHover` | `onHover(callback, userData)` |
| `Clay_PointerOver` | `pointerOver(id)` |
| `Clay_GetPointerOverIds` | `getPointerOverIds()` |
| `Clay_GetScrollContainerData` | `getScrollContainerData(id)` plus `getScrollPosition` / `setScrollPosition` helpers |
| `Clay_SetMeasureTextFunction` | `setMeasureText(callback, userData)` |
| `Clay_SetQueryScrollOffsetFunction` | `setQueryScrollOffset(callback, userData)` |
| `Clay_RenderCommandArray_Get` | `getRenderCommand(commands, index)` and `getRenderCommandCount(commands)` |
| `Clay_SetDebugModeEnabled` | `setDebugModeEnabled(enabled)` |
| `Clay_IsDebugModeEnabled` | `isDebugModeEnabled()` |
| `Clay_SetCullingEnabled` | `setCullingEnabled(enabled)` |
| `Clay_SetExternalScrollHandlingEnabled` | `setExternalScrollHandlingEnabled(enabled)` |
| `Clay_GetMaxElementCount` | `getMaxElementCount()` |
| `Clay_SetMaxElementCount` | `setMaxElementCount(count)` |
| `Clay_GetMaxMeasureTextCacheWordCount` | `getMaxMeasureTextCacheWordCount()` |
| `Clay_SetMaxMeasureTextCacheWordCount` | `setMaxMeasureTextCacheWordCount(count)` |
| `Clay_ResetMeasureTextCache` | `resetMeasureTextCache()` |
| `Clay_EaseOut` | `easeOut(arguments)` |
| `Clay__OpenElement` | `openElement()` |
| `Clay__OpenElementWithId` | `openElementWithId(id)` |
| `Clay__ConfigureOpenElement` / `Clay__ConfigureOpenElementPtr` | `configureOpenElement(config)` |
| `Clay__CloseElement` | `closeElement()` |
| `Clay__OpenTextElement` | `text(value, config)` |
| `Clay__HashString` | `hashString(key, seed)` |
| `Clay__HashStringWithOffset` | `hashStringWithOffset(key, offset, seed)` |
| `Clay__debugViewHighlightColor` | `getDebugHighlightColor()` / `setDebugHighlightColor(color)` |
| `Clay__debugViewWidth` | `getDebugViewWidth()` / `setDebugViewWidth(width)` |

Additional tclay lifecycle helpers:

- `destroyArena(arena)` frees an owned arena and clears the current context if it belongs to that arena.
- `isContextValid(context)` tests whether the context handle is non-null.
- `verifyAbiLayout()` checks the bridge-facing struct sizes against the native bridge.
- `noopErrorHandler()`, `errorHandler(callback, userData)`.
- `measureText(value, config, userData)` provides a general fallback text measurement callback (`@inline`, C convention) that estimates width as `length * fontSize * 0.5` and height as `fontSize`.
- `setDefaultMeasureText()` registers `measureText` as the active Clay text measurement callback.

## Macros and helpers

| Clay macro | tclay |
| --- | --- |
| `CLAY(...)` | `beginElement(id, config)` / `endElement()` (or `openElementWithId`, `configureOpenElement`, `closeElement`) |
| `CLAY_AUTO_ID(...)` | `beginAutoElement(config)` / `endElement()` (or `openElement`, `configureOpenElement`, `closeElement`) |
| `CLAY_ID` | `elementId(staticString("..."))` |
| `CLAY_IDI` | `elementIdWithIndex(staticString("..."), index)` |
| `CLAY_ID_LOCAL` | `localElementId(staticString("..."))` |
| `CLAY_IDI_LOCAL` | `localElementIdWithIndex(staticString("..."), index)` |
| `CLAY_STRING` / `CLAY_STRING_CONST` | `staticString(text)` / `stringFromRange(chars, length, true)` |
| `CLAY_SIZING_FIT` | `sizingFit(min, max)` |
| `CLAY_SIZING_GROW` | `sizingGrow(min, max)` |
| `CLAY_SIZING_FIXED` | `sizingFixed(size)` |
| `CLAY_SIZING_PERCENT` | `sizingPercent(fraction)` |
| `CLAY_CORNER_RADIUS` | `cornerRadius(radius)` |
| `CLAY_PADDING_ALL` | `paddingAll(value)` |
| `CLAY_BORDER_ALL` | `borderAll(width)` |
| `CLAY_BORDER_OUTSIDE` | `borderOutside(width)` |
| `CLAY_LAYOUT_DEFAULT` | `newLayout()` |
| `CLAY_TEXT` | `text(value, config)` |
| `CLAY_TEXT_CONFIG` | `newTextConfig()` then mutate fields / `TextConfig` literal |

## Types

| Clay 0.14 | tclay |
| --- | --- |
| `Clay_String` | `String` |
| `Clay_StringSlice` | `StringSlice` |
| `Clay_Context` | `Context` (opaque handle value) |
| `Clay_Arena` | `Arena` (adds `owned` flag) |
| `Clay_Dimensions` | `Dimensions` |
| `Clay_Vector2` | `Vector2` |
| `Clay_Color` | `Color` |
| `Clay_BoundingBox` | `BoundingBox` |
| `Clay_ElementId` | `ElementId` |
| `Clay_ElementIdArray` | `ElementIdArray` |
| `Clay_CornerRadius` | `CornerRadius` |
| `Clay_LayoutDirection` | `LayoutDirection` |
| `Clay_LayoutAlignmentX` | `AlignX` |
| `Clay_LayoutAlignmentY` | `AlignY` |
| `Clay__SizingType` | `SizingKind` |
| `Clay_ChildAlignment` | `ChildAlignment` |
| `Clay_SizingMinMax` + `Clay_SizingAxis` union | `SizingAxis { min, max, percent, kind }` |
| `Clay_Sizing` | `Sizing` |
| `Clay_Padding` | `Padding` |
| `Clay_LayoutConfig` | `Layout` |
| `Clay_TextElementConfigWrapMode` | `TextWrap` |
| `Clay_TextAlignment` | `TextAlign` |
| `Clay_TextElementConfig` | `TextConfig` |
| `Clay_AspectRatioElementConfig` | `AspectRatioConfig` |
| `Clay_ImageElementConfig` | `ImageConfig` |
| `Clay_FloatingAttachPointType` | `FloatingAttachPoint` |
| `Clay_FloatingAttachPoints` | `FloatingAttachPoints` |
| `Clay_PointerCaptureMode` | `PointerCaptureMode` |
| `Clay_FloatingAttachToElement` | `AttachTo` |
| `Clay_FloatingClipToElement` | `ClipTo` |
| `Clay_FloatingElementConfig` | `Floating` |
| `Clay_CustomElementConfig` | `CustomConfig` |
| `Clay_ClipElementConfig` | `Clip` |
| `Clay_BorderWidth` | `BorderWidth` |
| `Clay_BorderElementConfig` | `Border` |
| `Clay_TransitionData` | `TransitionData` |
| `Clay_TransitionState` | `TransitionState` |
| `Clay_TransitionProperty` | `TransitionProperty` |
| `Clay_TransitionCallbackArguments` | `TransitionCallbackArguments` |
| `Clay_TransitionEnterTriggerType` | `TransitionEnterTrigger` |
| `Clay_TransitionExitTriggerType` | `TransitionExitTrigger` |
| `Clay_TransitionInteractionHandlingType` | `TransitionInteractionHandling` |
| `Clay_ExitTransitionSiblingOrdering` | `ExitTransitionSiblingOrdering` |
| `Clay_TransitionElementConfig` | `TransitionConfig` with `TransitionEnter` / `TransitionExit` and typed setters |
| `Clay_ElementDeclaration` | `ElementConfig` |
| `Clay_TextRenderData` | `TextRenderData` |
| `Clay_RectangleRenderData` | `RectangleRenderData` |
| `Clay_ImageRenderData` | `ImageRenderData` |
| `Clay_CustomRenderData` | `CustomRenderData` |
| `Clay_ClipRenderData` | `ClipRenderData` |
| `Clay_OverlayColorRenderData` | `OverlayColorRenderData` |
| `Clay_BorderRenderData` | `BorderRenderData` |
| `Clay_RenderData` union | typed `get*RenderData(command)` accessors |
| `Clay_RenderCommandType` | `RenderCommandKind` |
| `Clay_RenderCommand` | `RenderCommand` (opaque handle value) |
| `Clay_RenderCommandArray` | `RenderCommands` |
| `Clay_ScrollContainerData` | `ScrollContainerData` |
| `Clay_ElementData` | `ElementData` |
| `Clay_PointerDataInteractionState` | `PointerState` |
| `Clay_PointerData` | `PointerData` |
| `Clay_ErrorType` | `ErrorKind` |
| `Clay_ErrorData` | `ErrorData` |
| `Clay_ErrorHandler` | `ErrorHandler` |

## Intentional representation differences

- `SizingAxis` is flat (`min`, `max`, `percent`, `kind`) because Thrust has no C unions. The native bridge translates it to `Clay_SizingAxis` before calling Clay.
- `RenderCommand.renderData` is read through typed accessors (`getTextRenderData`, `getRectangleRenderData`, `getBorderRenderData`, `getImageRenderData`, `getCustomRenderData`, `getClipRenderData`, `getOverlayColorRenderData`) instead of exposing a union.
- `Context` and `RenderCommand` are opaque value handles (`@unsafe` structs containing a pointer) so consumers do not manage raw pointers under ARC.
- Transition callbacks are stored as callbacks inside `TransitionConfig` and configured with `setTransitionHandler`, `setTransitionInteraction`, `setTransitionEnter`, and `setTransitionExit`. `clearTransition` disables them.
- `ErrorHandler` is built with `errorHandler(callback, userData)` or `noopErrorHandler()`. Callbacks use the C ABI (`@public @convention("C")`).
- tclay exposes `RenderCommands` fields plus `getRenderCommandCount` / `getRenderCommand` instead of `Clay_RenderCommandArray_Get` directly.
- `raw.thrust` provides direct `Clay_*` bindings for union-free types and functions. Union-carrying types and element declaration helpers go through the high-level API and native bridge.

## Structs are ARC barriers

All tclay structs use `@unsafe`, so ARC ignores them and their fields completely:

- no ARC box/layout changes;
- no retain/release/drop/copy-constructor insertion;
- no ARC diagnostics generated inside `lib/tclay.thrust`, `lib/clay/raw.thrust`, or the native bridge boundary.
