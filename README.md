<p align="center">
  <b>English</b> · <a href="./README.zh-CN.md">简体中文</a>
</p>

# void Image Viewer

A lightweight image viewer for Windows with animated GIF / WEBP support.
Opens and displays **BMP, GIF, ICO, PNG, JPG, TIF and WEBP** images as fast as possible,
and animates GIF / WEBP files as accurately as possible.
Camera RAW files (**CR2, CR3, NEF, ARW, RAF, ORF, DNG, RW2** and more) open too, decoded by a bundled LibRaw build.
The interface ships in **English and 简体中文** — picked automatically to match your system language.

<p align="center">
  <a href="./LICENSE"><img alt="License: MIT" src="https://img.shields.io/badge/License-MIT-yellow.svg"></a>
  <a href="#download"><img alt="Version" src="https://img.shields.io/badge/version-1.0.0.17-blue"></a>
  <img alt="Platform" src="https://img.shields.io/badge/platform-Windows_10%20%7C%2011-lightgrey">
  <img alt="Size" src="https://img.shields.io/badge/size-~1.7%20MB-green">
  <a href="https://voidimageviewer.com"><img alt="Website" src="https://img.shields.io/badge/website-voidimageviewer.com-14b8a6"></a>
</p>

> 🌐 **voidimageviewer.com** — the multilingual website for this project, maintained by the
> fork owner. Get downloads for every architecture (plus a Simplified‑Chinese build), browse the
> release notes, read the format guides, and preview images **free in your browser** — no install,
> nothing uploaded.
>
> **[Visit the website →](https://voidimageviewer.com)** &nbsp;·&nbsp;
> **[Download](https://voidimageviewer.com/download)** &nbsp;·&nbsp;
> **[中文下载页](https://voidimageviewer.com/zh/download)**

---

## Table of contents

- [Why void Image Viewer](#why-void-image-viewer)
- [Features](#features)
- [Supported formats](#supported-formats)
- [Screenshots](#screenshots)
- [Download](#download)
- [Installation](#installation)
- [What's new in 1.0.0.17](#whats-new-in-1010017)
- [Building from source](#building-from-source)
- [The website](#the-website)
- [Credits & copyright](#credits--copyright)
- [License](#license)
- [Disclaimer](#disclaimer)

## Why void Image Viewer

void Image Viewer is built to disappear: a tiny, focused viewer that opens an image the instant
you ask for it, plays animations frame‑accurately, and gets out of your way. No bloat, no ads,
no sign‑up — just your pictures, rendered fast.

## Features

- **Instant opening** of BMP, GIF, ICO, PNG, JPG, TIF and WEBP files.
- **Accurate animation** for GIF and WEBP, with play / pause and frame control.
- **Zoom, rotate and fullscreen**, all driven by configurable keyboard and mouse shortcuts.
- **Slideshow mode** with a customizable rate, plus shuffle and "jump to" navigation.
- **Folder and playlist browsing**, natural sort, and next/previous preloading for snappy navigation.
- **Richer status bar**: current file position (for example `3 / 11`) and automatically scaled KB / MB / GB file sizes; Rename is also available from the right-click menu.
- **Portable or installed** — run it from a folder or a USB drive, or install with file associations.
- **Copy image / copy filename**, print, set as desktop background, and a detailed properties view.
- **Everything search integration** (optional) for locating and randomizing images across your drives.
- **Camera RAW support** for CR2, CR3, NEF, ARW, RAF, ORF, DNG and RW2 files — plus 17 more LibRaw-readable extensions (3FR, CRW, DCR, ERF, FFF, GPR, IIQ, KDC, MEF, MOS, MRW, NRW, PEF, RWL, SRW, X3F) — including Explorer file associations from *Options → General → Camera RAW*. RAW decoding is multi-threaded (OpenMP).
- **Bilingual interface** — English and Simplified Chinese built in; the UI language is picked automatically to match your system language (Chinese systems get 简体中文).

## Supported formats

The desktop viewer opens these formats natively, including animation where the format supports it:

| Format | Extension | Animated |
| :-- | :-- | :--: |
| Bitmap | `.bmp` | — |
| GIF | `.gif` | ✅ |
| Icon | `.ico` | — |
| PNG | `.png` | — |
| JPEG | `.jpg` / `.jpeg` | — |
| TIFF | `.tif` / `.tiff` | — |
| WebP | `.webp` | ✅ |
| Canon RAW | `.cr2` / `.cr3` | — |
| Nikon RAW | `.nef` | — |
| Sony RAW | `.arw` | — |
| Fujifilm RAW | `.raf` | — |
| Olympus RAW | `.orf` | — |
| Adobe DNG | `.dng` | — |
| Panasonic RAW | `.rw2` | — |

> RAW decoding uses LibRaw and produces an 8‑bit sRGB image with the camera white balance applied.
> In addition to the eight formats listed above, the viewer will open any other LibRaw‑readable
> RAW file: `.3fr .crw .dcr .erf .fff .gpr .iiq .kdc .mef .mos .mrw .nrw .pef .rwl .srw .x3f`.
> Quality, half‑size decoding and auto‑brightness are configurable in the ini file, and the
> decoder runs multi‑threaded (OpenMP) — see **[docs/RAW_SUPPORT.md](docs/RAW_SUPPORT.md)** for
> the full list, build notes and known limits.
>
> The **[website](https://voidimageviewer.com/supported-formats)** also hosts in‑depth guides and a
> free browser‑based preview for many modern web formats (WebP, AVIF, HEIC, SVG, TIFF, JPEG XL and
> more) so you can inspect a file before you install anything.

## Screenshots

**Main window**

![void Image Viewer main window](https://www.voidtools.com/voidImageViewer.Image.View10.gif)

**New in 1.0.0.17** *(Simplified Chinese UI shown)*

![New features in 1.0.0.17](docs/images/new-features-zh.png)

Full path in the title bar:

![Full path title bar](docs/images/new-feature-file-path-zh.png)

Rename in the right-click menu:

![Rename in the context menu](docs/images/new-feature-rename-zh.png)

File position and file size in the status bar:

![Status bar file position and size](docs/images/new-feature-status-zh.png)

**General options**

![void Image Viewer general options](docs/images/options-general-en.png)

**View options**

![void Image Viewer view options](https://www.voidtools.com/voidImageViewer.Options.View10.png)

**Controls options**

![void Image Viewer controls options](https://www.voidtools.com/voidImageViewer.Options.Controls10.png)

## Download

Pick whichever route suits you — both are free and open source.

- **From the website (recommended):** [voidimageviewer.com/download](https://voidimageviewer.com/download)
  offers installer and portable builds for x64, x86, ARM64 and ARM, plus a Simplified‑Chinese build,
  with checksums and step‑by‑step install instructions.
  中文用户可直接访问 [voidimageviewer.com/zh/download](https://voidimageviewer.com/zh/download)。
- **From the original upstream:** the canonical releases live on GitHub at
  [voidtools/voidImageViewer/releases](https://github.com/voidtools/voidImageViewer/releases) and are
  discussed on the official forum: <https://www.voidtools.com/forum/viewtopic.php?t=5623>.

## Installation

1. Download the **installer** (`.exe`) or the **portable** (`.zip`) build.
2. *Installer:* run it and optionally set void Image Viewer as your default image viewer.
   *Portable:* extract the `.zip` anywhere and run `Void.exe` — no admin rights, no registry changes.
3. To make it the default viewer, right‑click an image → **Open with** → **Choose another app** →
   **void Image Viewer** → tick **Always use this app**.

If Windows SmartScreen warns on first run, choose **More info → Run anyway**. The website's
[installation guide](https://voidimageviewer.com/installation) walks through this with screenshots.

## What's new in 1.0.0.17

- **File position in the status bar** — shows the current file's position in the folder or playlist, for example `3 / 11`.
- **Automatic file-size units** — files above 1 MB now show as `2.03 MB` and above 1 GB as `x.xx GB` instead of always using KB.
- **File modified time** — the status bar also shows the current file's last-modified date and time.
- **Slideshow indicator** — the title bar and status bar show a `▶` symbol while a slideshow is running.
- **Rename from the context menu** — the right-click menu now has Rename (F2).
- **Default shortcut changes** — `1` is now 1:1 and the default 1/2/3 window-preset shortcuts were removed; slideshow play/pause still defaults to Space and remains customizable in Options → Controls.
- **Explorer-style navigation direction** — the default sort is now name ascending, so Left/Right match what you see in Explorer.
- **Smoother wheel zoom on huge images** — zoom levels now use geometric steps instead of jumping by a huge factor on the first notch.
- **Fixed black frames on huge images** — fixed the black image shown for the first zoom levels on very large images such as a 948 MB TIFF.
- **Fixed version display** — the About dialog now correctly reports version 1.0.0.17.

## What's new in 1.0.0.16

- **Camera RAW support** — CR2, CR3, NEF, ARW, RAF, ORF, DNG, RW2 and more open directly, decoded by a bundled LibRaw build, with Explorer file associations in *Options → General → Camera RAW*. Decoding runs multi-threaded (OpenMP) for faster opening, especially on CR3.
- **Bilingual interface** — English and Simplified Chinese, picked automatically to match your system language.
- **RAW rotation fix** — rotating a camera RAW file now rotates the displayed image in memory instead of calling the shell, so no more "no application associated" error.
- **Pixel info toggle** — show POS/RGB readouts in the status bar via *View → Pixel Info*.
- **One-press escape** — an optional *Options → General* switch makes Esc quit the app straight from fullscreen instead of only leaving fullscreen.
- **Name sort by default** — navigation now sorts by name, matching Windows Explorer.
- **New homepage & donation** — [voidimageviewer.com](https://voidimageviewer.com) (Simplified Chinese users get [/zh](https://voidimageviewer.com/zh)); donations moved to [buymeacoffee.com/fj3704r](https://buymeacoffee.com/fj3704r). The About dialog now shows [service@voidimageviewer.com](mailto:service@voidimageviewer.com).
- **Installer improvements** — the installer bundles the OpenMP runtime and the version was bumped to 1.0.0.16. UI fixes and the full-path title bar option by hesphoros.

The full history lives in [`Changes.txt`](./Changes.txt).

## Building from source

The repository contains ready‑to‑open Visual Studio solutions:

- `vs2026/` and `vs2019/` — solution and project files for the matching toolsets
  (VS2019 builds full RAW support; OpenMP parallel decode is enabled in the vs2026 build).
- `libwebp/` — the bundled Google WebP library used for WEBP decoding and animation.
- `third_party/libraw/` — the bundled LibRaw sources for camera RAW decoding (imported via
  `raw.props`; the vs2026 build enables OpenMP parallel decode and needs
  `libomp140.x86_64.dll` next to the exe, or ship it in the installer).
- `src/` and `res/` — application source and resources; `nsis/` — the installer script.

Open the solution that matches your Visual Studio version, build, and run. The code is MIT licensed,
so you are free to read, modify and redistribute it.

## The website

[**voidimageviewer.com**](https://voidimageviewer.com) is the multilingual (English + 简体中文) website
maintained by this fork's owner. It brings everything together in one place:

- **Download center** — installer and portable builds for every architecture, plus a Simplified‑Chinese build, each with a SHA‑256 checksum.
- **Release notes** — a version‑by‑version changelog, readable in English and Chinese.
- **Format guides & online preview** — learn about WebP, AVIF, HEIC, SVG, TIFF, JPEG XL and more, then drag a file in to preview it entirely in your browser.
- **Installation guide, features, screenshots and FAQ** — everything you need to get started.

The software itself makes no network requests, and the online preview never uploads your files. For
questions about the website, see [voidimageviewer.com/contact](https://voidimageviewer.com/contact)
or email [service@voidimageviewer.com](mailto:service@voidimageviewer.com);
for the software, use the upstream channels below.

## Credits & copyright

- **void Image Viewer** — Copyright 2025 voidtools / David Carpenter. This repository is a fork; the
  original project and its official releases are maintained at
  [voidtools/voidImageViewer](https://github.com/voidtools/voidImageViewer) and the
  [voidtools forum](https://www.voidtools.com/forum/viewtopic.php?t=5623).
- **Fork modifications** — Copyright 2026 [fengjun8](https://github.com/fengjun8), also licensed
  under the MIT License (RAW support, bilingual UI, OpenMP decode and this website's build).
- **WebP** — Copyright (c) 2010, Google Inc. All rights reserved (bundled under `libwebp/`).
- **LibRaw** — Copyright © 2008-2025 LibRaw LLC, dual licensed under LGPL-2.1 / CDDL-1.0
  (bundled under `third_party/libraw/`, license texts included).
- **LLVM OpenMP runtime** — Copyright © 2003-2025 The LLVM Project contributors,
  Apache License 2.0 with LLVM Exceptions (`libomp140.x86_64.dll`).
- **This fork & website** — maintained by [fengjun8](https://github.com/fengjun8); the multilingual
  download site is at [voidimageviewer.com](https://voidimageviewer.com). Contact:
  [service@voidimageviewer.com](mailto:service@voidimageviewer.com).

The full text of both upstream licenses is in the [`LICENSE`](./LICENSE) file. The original copyright
notices above are retained as required by those licenses.

## License

Distributed under the **MIT License** — free for personal and commercial use. See
[`LICENSE`](./LICENSE) for details. The bundled WebP library remains under its own
( BSD‑style) Google copyright notice included in the same file.

## Disclaimer

This is a community fork and an accompanying independent website. The void Image Viewer software is
provided "as is", without warranty of any kind. Downloads from the website are verified against the
official GitHub release checksums before publishing; as with any executable, verify the checksum
before running. Please continue to support and report issues to the original upstream author.
