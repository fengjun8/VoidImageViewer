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

#include <windows.h>
#include <string.h>

#include "raw_win32.h"

// Win32 builds only have a 2GB address space.  LibRaw needs roughly 8 bytes
// of internal buffers per pixel plus the 4 byte BGRA output, so keep a sane
// ceiling and let the caller fall back to half_size for huge sensors.
#define RAWWIN_MAX_PIXELS_32	40000000
#define RAWWIN_MAX_PIXELS_64	250000000

int rawwin_default_max_pixels(void)
{
	if (sizeof(void *) <= 4)
	{
		return RAWWIN_MAX_PIXELS_32;
	}

	return RAWWIN_MAX_PIXELS_64;
}

static HBITMAP rawwin_create_hbitmap(const rawdec_image_t *image)
{
	BITMAPINFO bitmap_info;
	HDC screen_dc;
	HBITMAP hbitmap;
	void *bits;
	int y;

	if ((!image->pixels) || (image->width <= 0) || (image->height <= 0))
	{
		return NULL;
	}

	memset(&bitmap_info,0,sizeof(bitmap_info));

	bitmap_info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bitmap_info.bmiHeader.biWidth = image->width;
	// negative height = top-down DIB, matches the BGRA buffer layout.
	bitmap_info.bmiHeader.biHeight = -image->height;
	bitmap_info.bmiHeader.biPlanes = 1;
	bitmap_info.bmiHeader.biBitCount = 32;
	bitmap_info.bmiHeader.biCompression = BI_RGB;
	bitmap_info.bmiHeader.biSizeImage = (DWORD)(image->stride * image->height);

	screen_dc = GetDC(NULL);

	// CreateDIBSection accepts a NULL DC for DIB_RGB_COLORS.
	hbitmap = CreateDIBSection(screen_dc,&bitmap_info,DIB_RGB_COLORS,&bits,NULL,0);

	if (screen_dc)
	{
		ReleaseDC(NULL,screen_dc);
	}

	if (!hbitmap)
	{
		return NULL;
	}

	for(y = 0; y < image->height; y++)
	{
		memcpy(((unsigned char *)bits) + ((size_t)y * image->width * 4),
			image->pixels + ((size_t)y * image->stride),
			(size_t)image->width * 4);
	}

	GdiFlush();

	return hbitmap;
}

int rawwin_load_from_memory(const void *data,size_t size,const rawdec_options_t *options,HBITMAP *phbitmap,int *pwide,int *phigh)
{
	rawdec_t *raw;
	rawdec_options_t actual_options;
	rawdec_image_t image;
	HBITMAP hbitmap;
	int err;
	int ret;

	if (phbitmap)
	{
		*phbitmap = NULL;
	}

	if (pwide)
	{
		*pwide = 0;
	}

	if (phigh)
	{
		*phigh = 0;
	}

	if ((!data) || (!size) || (!phbitmap))
	{
		return RAWDEC_ERROR_OPEN;
	}

	err = RAWDEC_OK;
	raw = rawdec_open_buffer(data,size,&err);

	if (!raw)
	{
		return err ? err : RAWDEC_ERROR_OPEN;
	}

	if (options)
	{
		actual_options = *options;
	}
	else
	{
		rawdec_options_default(&actual_options);
	}

	if (!actual_options.max_pixels)
	{
		actual_options.max_pixels = rawwin_default_max_pixels();
	}

	memset(&image,0,sizeof(image));

	ret = rawdec_load(raw,&actual_options,&image);

	if ((ret == RAWDEC_ERROR_TOO_LARGE) && (!actual_options.half_size))
	{
		// enormous sensor and not enough address space: decode at half size
		// instead of failing outright.
		actual_options.half_size = 1;
		rawdec_free_image(&image);
		ret = rawdec_load(raw,&actual_options,&image);
	}

	rawdec_close(raw);

	if (ret != RAWDEC_OK)
	{
		return ret;
	}

	hbitmap = rawwin_create_hbitmap(&image);

	if (pwide)
	{
		*pwide = image.width;
	}

	if (phigh)
	{
		*phigh = image.height;
	}

	rawdec_free_image(&image);

	if (!hbitmap)
	{
		return RAWDEC_ERROR_NO_MEMORY;
	}

	*phbitmap = hbitmap;

	return RAWDEC_OK;
}

int rawwin_get_memory_info(const void *data,size_t size,rawdec_info_t *info)
{
	rawdec_t *raw;
	int err;
	int ret;

	if ((!data) || (!size) || (!info))
	{
		return RAWDEC_ERROR_OPEN;
	}

	err = RAWDEC_OK;
	raw = rawdec_open_buffer(data,size,&err);

	if (!raw)
	{
		return err ? err : RAWDEC_ERROR_OPEN;
	}

	ret = rawdec_get_info(raw,info);

	rawdec_close(raw);

	return ret;
}
