# tclay

Thrust bindings for Clay (immediate-mode UI layout).

## Layout

```text
tclay/
├── build.thrust                  # Torio JIT build script; compiles libtclay.a
├── torio.yml                     # Torio library manifest
├── native/
│   ├── clay.c                    # #define CLAY_IMPLEMENTATION
│   ├── tclay_bridge.h/.c         # ABI conversion layer (unions, callbacks, render data)
│   └── vendor/clay/              # Clay 0.14 header and license
├── lib/
│   ├── tclay.thrust              # public high-level API
│   └── clay/
│       ├── raw.thrust            # direct Clay_* ABI bindings for union-free types
│       └── bridge.thrust         # marks the native bridge boundary
├── tests/                        # torio test suite
├── examples/minimal/             # minimal layout + command consumer
└── docs/CLAY_PARITY.md           # Clay 0.14 to tclay API mapping
```

## Torio usage

`tclay` is a normal Torio `type: library` project. When installed under `thirdparty/tclay`, import it with a relative path:

```thrust
import "../thirdparty/tclay/lib/tclay.thrust" as clay;
```

`torio build` and `torio test` execute `build.thrust` automatically. The script compiles `native/clay.c` and `native/tclay_bridge.c` into `<TORIO_OUT_DIR>/libtclay.a` and emits:

```console
torio:cc-arg=<absolute path>/libtclay.a
```

## Installation 

You just need to use the following command inside of your project root:

```console
torio add https://github.com/thrustlang/tclay --version 0.1.0
```

## Minimal example

```thrust
import "../thirdparty/tclay/lib/tclay.thrust" as clay;

fn main() s32 @public {
    var arena: clay::Arena = clay::createArena(clay::minMemorySize() as usize);
    
    var context: clay::Context = clay::initialize(
        arena,
        clay::dimensions(800.0, 600.0),
        clay::noopErrorHandler()
    );
    
    clay::setDefaultMeasureText();

    clay::beginLayout();

    var panel: clay::ElementConfig = clay::newElementConfig();
    
    panel->layout.sizing.width = clay::sizingFixed(320.0);
    panel->layout.sizing.height = clay::sizingFixed(140.0);
    panel->layout.padding = clay::paddingAll(16);
    
    panel->backgroundColor = clay::rgb(248.0, 249.0, 252.0);
    panel->cornerRadius = clay::cornerRadius(8.0);
    panel->border.color = clay::rgb(40.0, 44.0, 52.0);
    panel->border.width = clay::borderAll(1);

    clay::beginElement(clay::elementId(clay::staticString("panel")), panel);
    
    var title: clay::TextConfig = clay::newTextConfig();
    
    title->fontSize = 20;
    title->textColor = clay::rgb(20.0, 20.0, 24.0);
    
    clay::text(clay::staticString("Hello from tclay"), title);
    clay::endElement();

    var commands: clay::RenderCommands = clay::endLayout(0.016);
    
    var count: usize = clay::getRenderCommandCount(commands);
    var index: usize = 0;
    
    while index < count {
        var command: clay::RenderCommand = clay::getRenderCommand(commands, index);
        var kind: u8 = clay::getRenderCommandType(command);
        
        if kind == clay::RenderCommandKind=>Rectangle {
            var box: clay::BoundingBox = clay::getRenderCommandBoundingBox(command);
            var data: clay::RectangleRenderData = clay::getRectangleRenderData(command);
            
            if box->width == 320.0 && data->backgroundColor.r == 248.0 {
                // draw box with data->backgroundColor and data->cornerRadius
            }
        }
        
        index = index + 1;
    }

    clay::destroyArena(ref arena);
    return 0;
}
```

![tclay minimal example window](assets/minimal.png)

The complete runnable example is in `examples/minimal/main.thrust`.

## ARC compatibility

tclay is designed to be used with ARC enabled (`-safe -mode unstable`) without ARC rejecting or rewriting anything.

- Every tclay struct is `@unsafe`, so ARC treats it as unmanaged and never changes its layout or inserts box, retain, release, drop, or copy-constructor operations.

## Backends

Clay computes layout and emits render commands. A renderer backend draws those commands, and the native tclay library uses Clang on Unix and Windows. tclay includes the backend contract and handle API (`clay::Backend`, `createBackend`, `backendShouldClose`, `drawBackendCommands`, `presentBackendFrame`, `destroyBackend`). See [docs/BACKENDS.md](docs/BACKENDS.md) for Clang setup, platform builds, backend implementation, and renderer options such as SDL2, Cairo, raylib, GDI, and Direct2D.

## Testing

```console
torio test
```

The tests cover layout basics, all render command kinds, floating elements, scrolling, pointer/hover interaction, transitions, multiple contexts, low-level element APIs, raw bindings, ABI layout verification, ARC mode, and ASAN.

For ABI coverage details, see `docs/CLAY_PARITY.md`.
