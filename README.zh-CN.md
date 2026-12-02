<p align="center">
  <a href="./README.md">English</a> · <b>简体中文</b>
</p>

# void Image Viewer

一款 Windows 平台的轻量级图片查看器，支持 GIF / WEBP 动图。
尽可能快速地打开并显示 **BMP、GIF、ICO、PNG、JPG、TIF 和 WEBP** 图片，
并尽可能精确地播放 GIF / WEBP 动画。
同时内置 LibRaw 解码器，可直接打开 **CR2、CR3、NEF、ARW、RAF、ORF、DNG、RW2** 等相机 RAW 文件。
界面内置**英文与简体中文**双语，自动跟随系统语言显示。

<p align="center">
  <a href="./LICENSE"><img alt="协议：MIT" src="https://img.shields.io/badge/License-MIT-yellow.svg"></a>
  <a href="#download"><img alt="版本" src="https://img.shields.io/badge/version-1.0.0.17-blue"></a>
  <img alt="平台" src="https://img.shields.io/badge/platform-Windows_10%20%7C%2011-lightgrey">
  <img alt="体积" src="https://img.shields.io/badge/size-~1.7%20MB-green">
  <a href="https://voidimageviewer.com"><img alt="官网" src="https://img.shields.io/badge/website-voidimageviewer.com-14b8a6"></a>
</p>

> 🌐 **voidimageviewer.com** —— 由本 fork 维护者打造的官方网站，支持中英双语。这里提供全架构下载包
> （含简体中文汉化版）、逐版本更新日志、格式指南，还能**在浏览器中免费在线预览**图片——无需安装，文件不会上传。
>
> **[访问官网 →](https://voidimageviewer.com)** &nbsp;·&nbsp;
> **[下载](https://voidimageviewer.com/zh/download)** &nbsp;·&nbsp;
> **[English download](https://voidimageviewer.com/download)**

---

## 目录

- [为什么选择 void Image Viewer](#为什么选择-void-image-viewer)
- [功能特性](#功能特性)
- [支持的格式](#支持的格式)
- [软件截图](#软件截图)
- [下载](#下载)
- [安装教程](#安装教程)
- [1.0.0.17 更新内容](#1010017-更新内容)
- [从源码构建](#从源码构建)
- [关于官网](#关于官网)
- [致谢与版权](#致谢与版权)
- [授权协议](#授权协议)
- [免责声明](#免责声明)

## 为什么选择 void Image Viewer

void Image Viewer 的目标是"隐形"：一个轻巧、专注的查看器，你要看什么，它就瞬间呈现；动画逐帧精准播放；
其余一律不打扰你。没有臃肿、没有广告、无需注册——只有你的图片，以及极快的渲染。

## 功能特性

- **秒开** BMP、GIF、ICO、PNG、JPG、TIF 和 WEBP 文件。
- **精准动画** 播放 GIF 与 WEBP，支持播放 / 暂停与逐帧控制。
- **缩放、旋转、全屏**，全部由可自定义的键盘与鼠标快捷键驱动。
- **幻灯片模式**，速率可调，附带随机播放与"跳转"导航。
- **文件夹与播放列表浏览**，支持自然排序，以及上/下一张预加载，切换更跟手。
- **状态栏信息更完整**：显示当前文件进度（如 `3 / 11`）与自动换算的 KB / MB / GB 文件大小；右键菜单可直接重命名。
- **便携或安装皆可**——从文件夹或 U 盘直接运行，或安装并注册文件关联。
- **复制图片 / 复制文件名**、打印、设为桌面背景，以及详细的属性查看。
- **Everything 搜索集成**（可选），跨全盘定位与随机浏览图片。
- **相机 RAW 支持**：CR2、CR3、NEF、ARW、RAF、ORF、DNG、RW2，另外还支持 LibRaw 可读的 17 种扩展名（3FR、CRW、DCR、ERF、FFF、GPR、IIQ、KDC、MEF、MOS、MRW、NRW、PEF、RWL、SRW、X3F），并可在 *选项 → 常规 → Camera RAW* 中一键关联到资源管理器。RAW 解码已启用多线程（OpenMP）。
- **双语界面** —— 内置英文与简体中文，自动跟随系统语言（中文系统显示简体中文）。

## 支持的格式

桌面查看器原生打开以下格式（若格式支持动画则一并支持）：

| 格式 | 扩展名 | 动画 |
| :-- | :-- | :--: |
| 位图 Bitmap | `.bmp` | — |
| GIF | `.gif` | ✅ |
| 图标 Icon | `.ico` | — |
| PNG | `.png` | — |
| JPEG | `.jpg` / `.jpeg` | — |
| TIFF | `.tif` / `.tiff` | — |
| WebP | `.webp` | ✅ |
| 佳能 Canon RAW | `.cr2` / `.cr3` | — |
| 尼康 Nikon RAW | `.nef` | — |
| 索尼 Sony RAW | `.arw` | — |
| 富士 Fujifilm RAW | `.raf` | — |
| 奥巴 Olympus RAW | `.orf` | — |
| Adobe DNG | `.dng` | — |
| 松下 Panasonic RAW | `.rw2` | — |

> RAW 解码基于 LibRaw，输出应用了相机白平衡的 8‑bit sRGB 图像。
> 除上表列出的 8 种格式外，还能打开其余 LibRaw 可读的 RAW 文件：
> `.3fr .crw .dcr .erf .fff .gpr .iiq .kdc .mef .mos .mrw .nrw .pef .rwl .srw .x3f`。
> 解码质量、半尺寸快速模式与自动亮度可在 ini 中调整，解码已启用多线程（OpenMP），
> 完整参数、构建说明与已知限制见 **[docs/RAW_SUPPORT.md](docs/RAW_SUPPORT.md)**。
>
> **[官网](https://voidimageviewer.com/zh/supported-formats)** 还提供多种现代网页图片格式（WebP、AVIF、HEIC、SVG、TIFF、JPEG XL 等）
> 的详细指南与免费在线预览，让你在安装之前就能先查看文件。

## 软件截图

**主窗口**

![void Image Viewer 主窗口](https://www.voidtools.com/voidImageViewer.Image.View10.gif)

**1.0.0.17 新功能**

![1.0.0.17 新功能概览](docs/images/new-features-zh.png)

完整路径标题栏：

![完整路径标题栏](docs/images/new-feature-file-path-zh.png)

右键菜单中的重命名：

![右键菜单重命名](docs/images/new-feature-rename-zh.png)

状态栏文件进度与文件大小：

![状态栏文件进度与大小](docs/images/new-feature-status-zh.png)

**常规选项**

![void Image Viewer 常规选项](docs/images/options-general-zh.png)

**视图选项**

![void Image Viewer 视图选项](https://www.voidtools.com/voidImageViewer.Options.View10.png)

**控制选项**

![void Image Viewer 控制选项](https://www.voidtools.com/voidImageViewer.Options.Controls10.png)

## 下载

以下两种途径任选其一，均免费且开源。

- **从官网下载（推荐）：** [voidimageviewer.com/zh/download](https://voidimageviewer.com/zh/download)
  提供 x64、x86、ARM64、ARM 的安装版与便携版，另有简体中文汉化版，并附带校验值与分步安装说明。
  English users can visit [voidimageviewer.com/download](https://voidimageviewer.com/download)。
- **来自原始上游：** 官方正式版发布于 GitHub 的
  [voidtools/voidImageViewer/releases](https://github.com/voidtools/voidImageViewer/releases)，
  并在官方论坛讨论：<https://www.voidtools.com/forum/viewtopic.php?t=5623>。

## 安装教程

1. 下载**安装版**（`.exe`）或**便携版**（`.zip`）。
2. *安装版：* 运行安装程序，可选择将 void Image Viewer 设为默认图片查看器。
   *便携版：* 将 `.zip` 解压到任意位置并运行 `Void.exe`——无需管理员权限，不改动注册表。
3. 若要设为默认查看器，右键图片 → **打开方式** → **选择其他应用** →
   **void Image Viewer** → 勾选**始终使用此应用**。

首次运行时若 Windows SmartScreen 出现提示，选择**更多信息 → 仍要运行**即可。官网的
[安装教程](https://voidimageviewer.com/zh/installation)配有截图分步演示。

## 1.0.0.17 更新内容

- **状态栏文件进度** —— 显示当前文件在文件夹/播放列表中的位置，例如 `3 / 11`。
- **文件大小自动换算** —— 超过 1 MB 显示为 `2.03 MB`、超过 1 GB 显示为 `x.xx GB`，不再只有 KB。
- **文件修改时间** —— 状态栏同时显示当前文件的修改日期与时间。
- **幻灯片播放指示** —— 幻灯片运行时，标题栏和状态栏会显示 `▶` 播放符号。
- **右键重命名** —— 右键菜单新增“重命名(R)”，与 F2 等效。
- **默认快捷键调整** —— `1` 改为 1:1，默认的 1/2/3 窗口预设快捷键已移除；幻灯片播放/暂停仍默认使用空格，可在 `选项 → 控制` 中自定义。
- **浏览方向与资源管理器一致** —— 默认按名称升序排序，左右方向键的上一张/下一张更符合直觉。
- **超大图滚轮缩放更平滑** —— 改为等比步进，不再“一动就放大几十倍”。
- **修复超大图黑屏** —— 修复 948 MB 级 TIFF 等超大图片在放大前几级时显示黑色的问题。
- **修复版本号显示** —— “关于”对话框中的版本号现在正确显示 1.0.0.17。

## 1.0.0.16 更新内容

- **相机 RAW 支持** —— CR2、CR3、NEF、ARW、RAF、ORF、DNG、RW2 等可直接打开，内置 LibRaw 解码，并可在 *选项 → 常规 → Camera RAW* 中关联到资源管理器。解码已启用多线程（OpenMP），CR3 尤其明显。
- **双语界面** —— 内置英文与简体中文，自动跟随系统语言。
- **RAW 旋转修复** —— 旋转 RAW 文件改为内存显示旋转，不再调用系统命令，不会再弹"没有关联的应用"错误框。
- **像素信息开关** —— 菜单 **查看 → 像素信息**，在状态栏显示 POS/RGB 读数。
- **Esc 一次退出** —— *选项 → 常规* 中可开启“全屏时按 Esc 直接退出”，不必先退出全屏再关程序。
- **默认按名称排序** —— 浏览顺序与 Windows 资源管理器一致。
- **新官网与捐赠渠道** —— 官网 [voidimageviewer.com](https://voidimageviewer.com)（中文用户访问 [/zh](https://voidimageviewer.com/zh)）；捐赠移至 [buymeacoffee.com/fj3704r](https://buymeacoffee.com/fj3704r)。“关于”对话框中的联系邮箱改为 [service@voidimageviewer.com](mailto:service@voidimageviewer.com)。
- **安装器改进** —— 安装包已包含 OpenMP 运行时；版本号升至 1.0.0.16。含 hesphoros 的界面修复与完整路径标题栏选项。

完整历史见 [`Changes.txt`](./Changes.txt)。

## 从源码构建

本仓库包含可直接打开的 Visual Studio 解决方案：

- `vs2026/` 与 `vs2019/` —— 对应各工具集的解决方案与项目文件
  （VS2019 可编译完整的 RAW 支持，OpenMP 并行解码在 vs2026 构建中启用）。
- `libwebp/` —— 内置的 Google WebP 库，用于 WEBP 解码与动画。
- `third_party/libraw/` —— 内置的 LibRaw 源码，用于相机 RAW 解码（经 `raw.props` 挂入工程；
  vs2026 构建已启用 OpenMP 并行解码，exe 旁边需要 `libomp140.x86_64.dll`，发布时随安装包分发）。
- `src/` 与 `res/` —— 应用源码与资源；`nsis/` —— 安装程序脚本。

打开与你 Visual Studio 版本匹配的解决方案，构建并运行即可。代码采用 MIT 协议，你可自由阅读、修改与再分发。

## 关于官网

[**voidimageviewer.com**](https://voidimageviewer.com) 是由本 fork 维护者打造的中英双语官网，把全部内容集中在一处：

- **下载中心** —— 各架构的安装版与便携版，另有简体中文汉化版，每份都附 SHA‑256 校验值。
- **更新日志** —— 逐版本变更历史，中英双语可读。
- **格式指南与在线预览** —— 了解 WebP、AVIF、HEIC、SVG、TIFF、JPEG XL 等格式，把文件拖进来即可完全在浏览器中预览。
- **安装教程、功能、截图与常见问题** —— 上手所需，一应俱全。

软件本身不发起任何网络请求，在线预览也绝不会上传你的文件。
关于官网的问题请访问 [voidimageviewer.com/zh/contact](https://voidimageviewer.com/zh/contact)，
或发送邮件至 [service@voidimageviewer.com](mailto:service@voidimageviewer.com)；
关于软件本身，请使用下方的上游渠道。

## 致谢与版权

- **void Image Viewer** —— Copyright 2025 voidtools / David Carpenter。本仓库为其 fork；
  原始项目及其官方正式版维护于
  [voidtools/voidImageViewer](https://github.com/voidtools/voidImageViewer)
  与 [voidtools 论坛](https://www.voidtools.com/forum/viewtopic.php?t=5623)。
- **Fork 修改内容** —— Copyright 2026 [fengjun8](https://github.com/fengjun8)，同样以 MIT 协议发布
  （RAW 支持、双语界面、OpenMP 解码与官网构建）。
- **WebP** —— Copyright (c) 2010, Google Inc. All rights reserved（内置于 `libwebp/`）。
- **LibRaw** —— Copyright © 2008-2025 LibRaw LLC，LGPL-2.1 / CDDL-1.0 双许可
  （内置于 `third_party/libraw/`，附完整许可文本）。
- **LLVM OpenMP 运行时** —— Copyright © 2003-2025 The LLVM Project contributors，
  Apache License 2.0 with LLVM Exceptions（`libomp140.x86_64.dll`）。
- **本 fork 与官网** —— 由 [fengjun8](https://github.com/fengjun8) 维护；多语言下载官网见
  [voidimageviewer.com](https://voidimageviewer.com)。联系方式：
  [service@voidimageviewer.com](mailto:service@voidimageviewer.com)。

两份上游协议的完整文本均保留在 [`LICENSE`](./LICENSE) 文件中。上述原始版权声明依协议要求予以保留。

## 授权协议

以 **MIT 协议**发布——个人与商业用途均免费。详见 [`LICENSE`](./LICENSE)。
内置的 WebP 库仍受其自身的（BSD 风格）Google 版权与许可约束，相关条款一并收录于同一文件。

## 免责声明

本仓库为社区 fork，并配有独立的官方网站。void Image Viewer 软件按"原样"提供，不附带任何形式的担保。
官网提供的下载在发布前均对照官方 GitHub 正式版校验值进行验证；如同任何可执行文件，运行前请务必核对校验值。
请继续支持上游原作者，并向其反馈问题。
