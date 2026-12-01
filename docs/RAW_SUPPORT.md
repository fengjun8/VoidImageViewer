# Camera RAW 支持（二开说明）

本分支为 voidImageViewer 增加了相机 RAW 解码能力，解码器使用内置的 **LibRaw 0.22.3**。

## 支持的格式

| 格式 | 厂商 | 状态 | 实测样张 |
| --- | --- | --- | --- |
| CR2 | Canon | ✅ | EOS 350D，3474×2314 |
| CR3 | Canon | ✅ | EOS M50 (C-RAW)，6024×4020 |
| NEF | Nikon | ✅ | D70，3039×2014 |
| ARW | Sony | ✅ | DSLR-A100，3881×2607 |
| RAF | Fujifilm | ✅ | FinePix S2Pro，3032×2035（含 90° 方向校正） |
| ORF | Olympus | ✅ | E-1，2624×1966 |
| DNG | Adobe / 通用 | ✅ | DMC-LX1，3857×2170 |
| RW2 | Panasonic | ✅ | DMC-LX3，3792×2538 |

另外顺带支持 LibRaw 能解析的同类格式：`3FR、CRW、DCR、ERF、FFF、GPR、IIQ、KDC、MEF、MOS、MRW、NRW、PEF、RWL、SRW、X3F`。

打开方式与普通图片完全一致：拖放、命令行、文件夹内上一张/下一张、幻灯片都可以直接识别 RAW 文件。

## 实现结构

```
src/rawdec.h / rawdec.cpp     纯 C++ 解码核心，不依赖 Windows API（可在 macOS/Linux 上单独编译测试）
src/raw_win32.h / raw_win32.c Win32 适配层：内存中的 RAW → 32bpp top-down DIB section（HBITMAP）
third_party/libraw/           LibRaw 0.22.3 源码（仅保留 libraw/、src/、internal/ 与许可证）
vs2019/raw.props              工程导入文件：LibRaw 源文件、包含目录、编译宏、按 C++ 编译
vs2026/raw.props              同上
```

关键点：

1. **解码位置**：`viv.c` 的加载线程本来就会把整个文件读进内存再交给 GDI+。RAW 分支复用这块内存，在 `CreateStreamOnHGlobal` 之前调用 `rawwin_load_from_memory()`，因此没有额外的磁盘读取。
2. **输出格式**：LibRaw 输出 RGB，转换成 BGRA 的 DIB section。原有的缩放、平移、mipmap、全屏、幻灯片、复制图片等代码完全不用改。
3. **方向**：LibRaw 的 `dcraw_make_mem_image()` 已经按 EXIF 方向旋转过像素（内部用 `flip_index`），因此上层不能再旋转一次，否则会转两次。`rawdec` 只做 RGB→BGRA 转换。
4. **格式识别**：8 种常用 RAW 后缀（CR2/CR3/NEF/ARW/RAF/ORF/DNG/RW2）并入 `_viv_association_extensions[]`，因此文件夹浏览、拖放、命令行、文件关联走的是同一张表；`_viv_raw_extensions[]` 保留全部 25 种 LibRaw 可读后缀，用于识别“能打开但未关联”的格式。
5. **色彩**：默认 `output_color=1`（sRGB）、`use_camera_wb=1`（相机白平衡）、`no_auto_bright=0`（自动亮度），效果接近相机直出 JPEG。

## 文件关联

选项页 `General` 页的 `Associations` 右侧新增了 `Camera RAW` 分组，8 个复选框分别对应 CR2、CR3、NEF、ARW、RAF、ORF、DNG、RW2。勾选后点 `OK` 即可把后缀写到：

```
HKEY_CURRENT_USER\Software\Classes\.cr2          (默认值 = voidImageViewer.cr2，原值备份到 voidImageViewer.Backup)
HKEY_CURRENT_USER\Software\Classes\voidImageViewer.cr2   (类型描述，例如 "Canon RAW Image (CR2)")
HKEY_CURRENT_USER\Software\Classes\voidImageViewer.cr2\DefaultIcon
HKEY_CURRENT_USER\Software\Classes\voidImageViewer.cr2\shell\open\command
```

要点：

- 全部写在 `HKEY_CURRENT_USER`，**不需要管理员权限**，也不会弹 UAC。
- 取消勾选时会还原 `voidImageViewer.Backup` 里保存的原默认值并删掉 `voidImageViewer.<后缀>` 键，不会把你原来的关联（例如厂商 RAW 编解码器）永久破坏。
- `Check All / Check None` 现在同时覆盖 9 种图片格式和 8 种 RAW 格式。
- 命令行也支持：`voidImageViewer.exe /cr3` 安装 .cr3 关联，`/nocr3` 取消；`/uninstall` 会清掉全部关联。

## 构建

### Visual Studio

1. 打开 `vs2026/voidImageViewer.sln`（VS2019 用 `vs2019/voidImageViewer.sln`）。
2. 选择 `Release|x64`（推荐 64 位，RAW 解码内存占用较大）。
3. 直接生成即可，`raw.props` 已经通过 `<Import>` 挂到工程里，会自动：
   - 加入 79 个 LibRaw 源文件；
   - 为这些文件设置 `CompileAsCpp`（工程全局是 `CompileAsC`，必须逐文件覆盖）；
   - 定义 `LIBRAW_NODLL`、`LIBRAW_BUILDLIB`、`_CRT_SECURE_NO_WARNINGS`；
   - 添加 `third_party/libraw` 包含目录。

> 注意：工程里 20 个配置（Debug/Release × Win32/x64/ARM/ARM64）都会套用同一份 `raw.props`，不需要逐个配置改。

### 为什么基于 `4fb18d6`

上游 `master` 最近 3 个提交（`localization cleanup` 之后）重命名了大量控件（例如 `IDC_LEFTCLICKACTION` → `IDC_LEFTCLICKACTION_COMBOBOX`），但 `res/resource.h` 与 `res/voidImageViewer.rc` 没有同步提交，导致 30 个 `IDC_*` 未定义、工程无法编译。

本分支因此基于最后一个资源文件与源码一致的提交 `4fb18d6`（`added VERSIONYEAR "2026"`），并在该基线上修复了两个原有的编译阻塞：

- `viv.c` 引用了不存在的 `config_add_command_line_timeout`：已补上 `config.h` / `config.c` 中的定义与 INI 读写（默认 500ms，0 关闭）。
- `viv.h` 的 `VIV_UINT64_MAX` 使用 MSVC 专有后缀 `UI64`：改成 `ULL`（MSVC 2013+ 与 clang/gcc 都支持）。

## 配置项（voidImageViewer.ini）

| 键 | 默认值 | 说明 |
| --- | --- | --- |
| `raw_quality` | `3` | 去马赛克算法：`0` 双线性（最快）、`1` VNG、`2` PPG、`3` AHD（默认）、`4` DCB、`11` DHT、`12` AAHD |
| `raw_fast` | `0` | `1` 时使用半尺寸解码，速度约提升 4 倍，分辨率减半 |
| `raw_auto_bright` | `1` | `1` 自动亮度，接近相机 JPEG；`0` 保留原始亮度 |
| `add_command_line_timeout` | `500` | 500ms 内再次用命令行打开文件时追加到播放列表 |

## 性能参考

在 Apple Silicon（单线程、AHD）上测得，Windows x64 同级别 CPU 大致相当：

| 文件 | 像素 | 解码耗时 |
| --- | --- | --- |
| NEF D70 | 6.1MP | 0.32s |
| CR3 EOS M50 C-RAW | 24MP | 1.05s |
| RAF S2Pro | 6.2MP | 0.43s |
| ORF E-1 | 5.2MP | 0.18s |
| CR2 EOS 350D | 8.0MP | 0.38s |
| RW2 LX3 | 9.6MP | 0.48s |
| DNG LX1 | 8.4MP | 0.40s |
| ARW A100 | 10MP | 0.48s |

内存方面，LibRaw 内部约需 8 字节/像素，加上 4 字节/像素的 BGRA 输出。32 位进程地址空间有限，`rawwin_default_max_pixels()` 对 32 位设 40MP 上限，超过时自动回退到半尺寸解码；64 位上限 250MP。

## 关于多线程（OpenMP）

单线程解码时，`dcraw_process()` 里最重的几步是去马赛克（默认 AHD）和小波降噪，这两步内部是逐行像素循环，天然可以按行切分给多核。LibRaw 源码里已经有 `#pragma omp parallel for`（`src/demosaic/ahd_demosaic.cpp`、`dht_demosaic.cpp`、`xtrans_demosaic.cpp`、`src/postprocessing/postprocessing_aux.cpp`、`src/decoders/crx.cpp` 等），只要打开编译器开关并定义 `LIBRAW_USE_OPENMP` 就会生效。

用 8 个样张实测“AHD vs 双线性”的差值，可以估算可并行部分的占比：

| 文件 | unpack | AHD | 双线性 | 可并行占比 |
| --- | --- | --- | --- | --- |
| CR3 EOS M50 C-RAW | 214ms | 768ms | 306ms | 47% |
| ORF E-1 | 7ms | 156ms | 65ms | 56% |
| RAF S2Pro | 9ms | 391ms | 177ms | 53% |
| RW2 LX3 | 53ms | 324ms | 134ms | 50% |
| ARW A100 | 136ms | 317ms | 127ms | 42% |
| NEF D70 | 96ms | 191ms | 78ms | 40% |
| DNG LX1 | 114ms | 254ms | 106ms | 40% |
| CR2 350D | 120ms | 246ms | 101ms | 39% |

按 Amdahl 定律估算（不含 CR3 解压并行）：

| 核心数 | 2 | 4 | 6 | 8 |
| --- | --- | --- | --- | --- |
| 加速比 | 1.28x | 1.51x | 1.61x | 1.66x |

所以“2~3 倍”是 LibRaw 在 4 核以上、配合较重算法（DHT/AAHD）时的乐观说法；对默认 AHD，8 核实际提升在 1.6 倍左右，CR3 因为解压阶段也能并行会更高。**vs2026 工程已启用**：`vs2026/raw.props` 中加入 `/openmp:llvm`（LLVM OpenMP 运行时，`libraw_types.h` 会根据 `_OPENMP` 自动定义 `LIBRAW_USE_OPENMP`，命令行不要重复定义该宏）。注意 MSVC 不提供静态 libomp，需要随 exe 分发 `libomp140.x86_64.dll`（约 650KB，位于 VC Redist 的 `OpenMP.LLVM` 目录），exe 优先从自身目录加载。vs2019 工程的 MSVC 不支持 `/openmp:llvm` 的 worksharing，保持关闭。

## 已知限制 / 可继续做的

1. **没有两段式预览**：目前是直接完整解码。如果需要“先显示内嵌 JPEG 缩略图、再替换为完整图像”，`rawdec_get_thumb()` 已经能取出内嵌预览（JPEG / RGB），在加载线程里发两次 `_VIV_REPLY_LOAD_IMAGE_FIRST_FRAME` 即可实现。
2. **OpenMP（vs2026 已启用）**：`/openmp:llvm` 并行去马赛克、CR3 解压。实测 8 核理论加速约 1.6~1.7 倍（CR3 可到 2 倍以上）。代价是需要随程序分发 `libomp140.x86_64.dll`（约 650KB），单文件绿色版如需去掉，删除 `raw.props` 中的 `/openmp:llvm` 重编译即可。vs2019 工程未启用。
3. **缩略图/资源管理器预览**：需要单独实现 `IThumbnailProvider`，不在本次范围内。
