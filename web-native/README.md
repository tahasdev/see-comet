# Web Native

## Overview

**Web Native** began with a focused engineering question: how can a single C++20 core unify W3C and Compose-style linear layouts for HTML/XML/JSX and declarative UIs across platforms with minimal FFI overhead?

Public contracts, wire protocols, and build topology only — core internals are omitted. See [README_DIR.md](README_DIR.md) for the file map.

---

## Architecture

Instead of crossing the JNI boundary per node—which introduces allocation and marshaling bottlenecks—Web Native serializes UI trees into a **cache-line-aligned flat float buffer** (an 8-float header followed by 32-float / 128-byte node records) and solves layout in-place via a **zero-copy JNI** bridge (`GetPrimitiveArrayCritical` / `DirectByteBuffer`) backed by a C++20 Data-Oriented Design (DOD) solver and Skia (`m124`).

---

## Tech Stack

| Layer                 | Technology                                                                     | Role                                            |
| :-------------------- | :----------------------------------------------------------------------------- | :---------------------------------------------- |
| **Core Engine**       | C++20                                                                          | DOD Compose Solver, Flexbox, W3C Grid, IFC      |
| **Multiplatform**     | Native Hosts, SDL3, Compose Multiplatform                                      | Cross-platform hosts, UI adapters & lowering    |
| **FFI / Bridge**      | Zero-Copy JNI & C ABI                                                          | Single-crossing flat float buffer transport     |
| **2D Graphics**       | Skia (`m124`), Comet Skyn, Direct2D (Windows), DirectWrite, FreeType, HarfBuzz | Canvas rendering, typography, snapshot export   |
| **GPU / Shaders**     | WGSL & Tint                                                                    | Compiles WGSL to Vulkan, DirectX, and Metal     |
| **HTML5 & CSS Parser** | Lexbor (Static C)                                                             | HTML5/CSS parsing & DOM construction            |
| **CSS Engine**        | Custom C++ Selector & Length Engine                                            | Combinators, pseudo-elements, responsive styles |
| **Build & Toolchain** | CMake, Ninja, `clang-cl` (`/MT`)                                               | Shared Desktop (`.dll`) & Android (`.so`) build |

---

## Architecture Matrix

<table>
  <thead>
    <tr>
      <th rowspan="2" align="left">Platform</th>
      <th colspan="2" align="center">Host</th>
      <th colspan="3" align="center">Rendering</th>
      <th colspan="3" align="center">Layout</th>
    </tr>
    <tr>
      <th align="center">Native</th>
      <th align="center">SDL3</th>
      <th align="center">Skia</th>
      <th align="center">Native</th>
      <th align="center">Skyn</th>
      <th align="center">Linear (DOD)</th>
      <th align="center">Flex</th>
      <th align="center">W3C (Grid / IFC)</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><strong>Windows</strong></td>
      <td align="center">✔</td>
      <td align="center">✔</td>
      <td align="center">✔</td>
      <td align="center"></td>
      <td align="center">✔</td>
      <td align="center">✔</td>
      <td align="center">✔</td>
      <td align="center">✔</td>
    </tr>
    <tr>
      <td><strong>Android</strong></td>
      <td align="center">✔</td>
      <td align="center">✔</td>
      <td align="center">✔</td>
      <td align="center">✔</td>
      <td align="center"></td>
      <td align="center">✔</td>
      <td align="center">✔</td>
      <td align="center">✔</td>
    </tr>
    <tr>
      <td><strong>Linux</strong></td>
      <td align="center"></td>
      <td align="center">✔</td>
      <td align="center"></td>
      <td align="center"></td>
      <td align="center">✔</td>
      <td align="center">✔</td>
      <td align="center"></td>
      <td align="center"></td>
    </tr>
    <tr>
      <td><strong>macOS</strong></td>
      <td align="center"></td>
      <td align="center">✔</td>
      <td align="center"></td>
      <td align="center"></td>
      <td align="center">✔</td>
      <td align="center">✔</td>
      <td align="center"></td>
      <td align="center"></td>
    </tr>
    <tr>
      <td><strong>iOS</strong></td>
      <td align="center"></td>
      <td align="center"></td>
      <td align="center"></td>
      <td align="center"></td>
      <td align="center"></td>
      <td align="center"></td>
      <td align="center"></td>
      <td align="center"></td>
    </tr>
  </tbody>
</table>

> **GPU / Shader Pipeline:** Unified **WGSL** shader base compiled via **Tint** to **Vulkan**, **DirectX**, and **Metal** across Windows, Android, Linux, and macOS.

---

## Verification

- **W3C Conformance Suite:** C++ test harness validating W3C box model, Flexbox, Grid, and event dispatch behavior ([comet_test_framework.h](apps/browser/tests/comet_test_framework.h)).
- **Differential Parity (Compose Oracle):** JVM tests verifying geometry parity and resize performance against Jetpack Compose ([CometDifferentialParityTest.kt](apps/ready/modules/shared/src/jvmTest/kotlin/comet/layout/CometDifferentialParityTest.kt), [CometVsComposeResizeBenchmarkTest.kt](apps/ready/modules/shared/src/jvmTest/kotlin/comet/benchmark/CometVsComposeResizeBenchmarkTest.kt)).
- **Visual Chrome Diffing:** Automated headless Chrome snapshot pipeline for pixel-level layout comparison ([visual_chrome_diff.py](dev/scripts/analysis/visual_chrome_diff.py)).

---

## Project Assistance

If you find **Web Native** useful and want to support the project:

- Leave a [GitHub Star](https://github.com/tahasdev/see-comet).
- Share or write about Web Native on [X (Twitter)](http://x.com/), [Dev.to](https://dev.to/), [Medium](https://medium.com/), or your blog.

Together, we can make **Web Native** better!

## Contributing

First off, thanks for taking the time to contribute! Contributions are what make the open-source community such an amazing place to learn, inspire, and create. Any contributions you make will benefit everybody else and are greatly appreciated.

Please note that this repository serves as an architectural showcase and interface reference rather than a runnable build tree. If you have feedback on the public contracts or architecture, feel free to open an issue or reach out.

## Authors & Contributors

For a full list of all authors and contributors, see the [contributors page](https://github.com/tahasdev/see-comet/graphs/contributors).

---

## License

Web Native is available under either the **GNU Affero General Public License v3.0** ([LICENSE](LICENSE)) or a **Commercial License**.

- **Open-Source (GNU AGPLv3):** Permits use in open-source projects, subject to full source code disclosure for derivative and integrated works, including network-accessible deployments. Pursuant to AGPLv3 Section 7, the **Web Native** name and associated marks may not be used to endorse or promote derived products without prior written authorization.
- **Commercial License:** Commercial use, closed-source integration, redistribution, or deployment without open-source disclosure under GNU AGPLv3 requires a separate written commercial license. Unauthorized commercial use is not permitted. For commercial licensing inquiries, contact [cometsw@hotmail.com](mailto:cometsw@hotmail.com).
