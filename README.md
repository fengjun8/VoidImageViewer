<p align="center">
  <b>English</b> · <a href="./README.zh-CN.md">简体中文</a>
</p>

# void Image Viewer

A lightweight image viewer for Windows with animated GIF / WEBP support.
Opens and displays **BMP, GIF, ICO, PNG, JPG, TIF and WEBP** images as fast as possible,
and animates GIF / WEBP files as accurately as possible.
Camera RAW files (**CR2, CR3, NEF, ARW, RAF, ORF, DNG, RW2** and more) open too, decoded by a bundled LibRaw build.

<p align="center">
  <a href="./LICENSE"><img alt="License: MIT" src="https://img.shields.io/badge/License-MIT-yellow.svg"></a>
  <a href="#download"><img alt="Version" src="https://img.shields.io/badge/version-1.0.0.15-blue"></a>
  <img alt="Platform" src="https://img.shields.io/badge/platform-Windows_10%20%7C%2011-lightgrey">
  <img alt="Size" src="https://img.shields.io/badge/size-~1.1%20MB-green">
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
- **Portable or installed** — run it from a folder or a USB drive, or install with file associations.
- **Copy image / copy filename**, print, set as desktop background, and a detailed properties view.
- **Everything search integration** (optional) for locating and randomizing images across your drives.
- **Camera RAW support** for CR2, CR3, NEF, ARW, RAF, ORF, DNG and RW2 files, including Explorer file associations from *Options → General → Camera RAW*.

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
> Quality, half‑size decoding and auto‑brightness are configurable in the ini file — see
> **[docs/RAW_SUPPORT.md](docs/RAW_SUPPORT.md)** for the full list, build notes and known limits.
>
> The **[website](https://voidimageviewer.com/supported-formats)** also hosts in‑depth guides and a
> free browser‑based preview for many modern web formats (WebP, AVIF, HEIC, SVG, TIFF, JPEG XL and
> more) so you can inspect a file before you install anything.

## Screenshots

**Main window**

![void Image Viewer main window](https://www.voidtools.com/voidImageViewer.Image.View10.gif)

**General options**

![void Image Viewer general options](https://www.voidtools.com/voidImageViewer.Options.General10.png)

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

## Building from source

The repository contains ready‑to‑open Visual Studio solutions:

- `vs2026/`, `vs2019/` and `vs2005/` — solution and project files for the matching toolsets.
- `libwebp/` — the bundled Google WebP library used for WEBP decoding and animation.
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
questions about the website, see [voidimageviewer.com/contact](https://voidimageviewer.com/contact);
for the software, use the upstream channels below.

## Credits & copyright

- **void Image Viewer** — Copyright 2025 voidtools / David Carpenter. This repository is a fork; the
  original project and its official releases are maintained at
  [voidtools/voidImageViewer](https://github.com/voidtools/voidImageViewer) and the
  [voidtools forum](https://www.voidtools.com/forum/viewtopic.php?t=5623).
- **WebP** — Copyright (c) 2010, Google Inc. All rights reserved (bundled under `libwebp/`).
- **This fork & website** — maintained by [fengjun8](https://github.com/fengjun8); the multilingual
  download site is at [voidimageviewer.com](https://voidimageviewer.com).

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
