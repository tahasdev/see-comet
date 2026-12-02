# Architectural Directory Map

This document indexes the curated, non-proprietary contracts and structural excerpts exposed in `web-native/` to illustrate **Comet**'s cross-language architecture.

---

## 1. Build & Toolchain (`apps/desktop/`)

- [CMakeLists.layout.engine.txt](apps/desktop/src/cmake/CMakeLists.layout.engine.txt) — Single-source-of-truth CMake definition shared between Desktop (`comet_layout.dll`) and Android/CMP (`libcomet_layout.so`).
- [CMakeLists.forge.txt](apps/desktop/src/cmake/CMakeLists.forge.txt) — C++20 `OBJECT` library architecture, `/MT` static runtime enforcement for Skia `m124`, Lexbor static integration, and `COMET_JNI_ENABLED` configuration.
- [build_forge.ps1](apps/desktop/build/build_forge.ps1) — Portable `clang-cl` + Ninja build orchestration script using environment variables (`$env:MSVC_DIR`, `$env:MINGW64_HOME`).

## 2. Kotlin Multiplatform ↔ Zero-Copy JNI Bridge (`apps/ready/`)

- [CometNativeLayoutBridge.kt](apps/ready/modules/shared/src/commonMain/kotlin/comet/layout/CometNativeLayoutBridge.kt) — KMP `expect object` contract for in-place batch layout solving.
- [CometNativeLayoutBridge.android.kt](apps/ready/modules/shared/src/androidMain/kotlin/comet/layout/CometNativeLayoutBridge.android.kt) — Android `actual` JNI binding (`solveBatchNative`, `solveBatchDirectNative`).
- [CometNativeLayoutBridge.jvm.kt](apps/ready/modules/shared/src/jvmMain/kotlin/comet/layout/CometNativeLayoutBridge.jvm.kt) — Desktop JVM `actual` JNI binding and dynamic library resolution.
- [CometBatchLayout.kt](apps/ready/modules/shared/src/commonMain/kotlin/comet/layout/CometBatchLayout.kt) — Flat float buffer wire protocol (`8`-float header + `32`-float / `128`-byte L1 cache-line node records).
- [CometLowering.kt](apps/ready/modules/shared/src/commonMain/kotlin/comet/layout/CometLowering.kt) — Compose modifier lowering data model (`VisualLayer`, `BackgroundLayer`, `BorderLayer`, `HitTestLayer`, `LoweredLayoutProperties`).

## 3. C++ DOD Layout Engine & W3C Core Contracts (`core/`)

- [comet_compose_solver.h](core/rendering/layout/compose/comet_compose_solver.h) — Data-Oriented `CometComposeSolver` API operating directly on flat float buffers without intermediate node allocations.
- [comet_layout_bridge.h](core/rendering/bridge/comet_layout_bridge.h) — C ABI (`COMET_LAYOUT_API`), intrinsic measurement callback, and batch buffer protocol constants.
- [comet_layout_bridge.cpp](core/rendering/bridge/comet_layout_bridge.cpp) — Zero-copy JNI entry points (`GetPrimitiveArrayCritical` and `GetDirectBufferAddress`).
- [layout_mode.h](core/rendering/layout/layout_mode.h) — Dual layout mode selector (`W3C_Standard` vs. `Strict_Linear_ON`).
- [flex.h](core/rendering/layout/flex.h) — CSS Flexbox layout entry point.
- [inline_formatting_context.h](core/rendering/layout/inline_formatting_context.h) — Inline Formatting Context (IFC), `InlineItem`, and `LineBox` structures.
- [document.h](core/dom/document.h) — Core DOM tree, layout, Skia `paint(SkCanvas*)`, hit-testing, focus, and scroll animation contract.
- [css_selector_engine.h](core/css/css_selector_engine.h) — CSS selector tokenizer and pseudo-element matching API.
- [event_dispatcher.h](core/events/event_dispatcher.h) — Pointer/keyboard event bubbling, hit-testing, focus traversal, and smooth scroll animator contract.
- [text_style.h](core/painting/text_style.h) — Typography, text run splitting, and text decoration definitions.

## 4. Desktop Host, Parity & Verification (`apps/browser/`, `apps/ready/`, `dev/`)

- [comet_app.h](apps/browser/src/comet_app.h) — Win32 + Skia (`SkSurface`, `SkCanvas`, `SkFontMgr`) desktop host interface.
- [comet_test_framework.h](apps/browser/tests/comet_test_framework.h) — C++ W3C conformance test harness macros and DOM query helpers.
- [CometDifferentialParityTest.kt](apps/ready/modules/shared/src/jvmTest/kotlin/comet/layout/CometDifferentialParityTest.kt) — Differential parity test harness comparing native layout output against Jetpack Compose's layout oracle.
- [CometVsComposeResizeBenchmarkTest.kt](apps/ready/modules/shared/src/jvmTest/kotlin/comet/benchmark/CometVsComposeResizeBenchmarkTest.kt) — Resize/re-layout benchmark harness structure.
- [visual_chrome_diff.py](dev/scripts/analysis/visual_chrome_diff.py) — Headless Chrome visual comparison capture pipeline.
