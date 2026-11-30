//
// Copyright 2026 voidImageViewer RAW support
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
// raw_win32 - Win32 glue between rawdec and voidImageViewer.
//
// The decoded image is handed back as a 32bpp top-down DIB section so the
// existing zoom/blit/mipmap code keeps working unchanged.

#ifndef _RAW_WIN32_H_
#define _RAW_WIN32_H_

#include <windows.h>

#include "rawdec.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rawwin_s rawwin_t;

// decode a RAW file that is already in memory.
int rawwin_load_from_memory(const void *data,size_t size,const rawdec_options_t *options,HBITMAP *phbitmap,int *pwide,int *phigh);

// fill in camera / orientation information for the status bar.
int rawwin_get_memory_info(const void *data,size_t size,rawdec_info_t *info);

// recommended pixel limit for the current process (Win32 has a 2GB address space).
int rawwin_default_max_pixels(void);

#ifdef __cplusplus
}
#endif

#endif
