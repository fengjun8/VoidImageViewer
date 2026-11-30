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
// rawdec - platform independent Camera RAW decoder (LibRaw backend)
//
// This module has no dependency on the Windows API so it can be built and
// tested on any platform.  The Windows layer (raw_win32.c) turns the decoded
// BGRA bitmap into an HBITMAP.

#ifndef _RAWDEC_H_
#define _RAWDEC_H_

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// decoding quality (maps to LibRaw user_qual)
#define RAWDEC_QUALITY_LINEAR		0	// fastest, bilinear interpolation
#define RAWDEC_QUALITY_VNG			1
#define RAWDEC_QUALITY_PPG			2
#define RAWDEC_QUALITY_AHD			3	// default, good quality / speed balance
#define RAWDEC_QUALITY_DCB			4
#define RAWDEC_QUALITY_DHT			11
#define RAWDEC_QUALITY_AAHD			12

// error codes returned by rawdec_open/rawdec_load
#define RAWDEC_OK					0
#define RAWDEC_ERROR_OPEN			-1	// unsupported or corrupt file
#define RAWDEC_ERROR_UNPACK			-2	// raw data could not be unpacked
#define RAWDEC_ERROR_PROCESS		-3	// demosaic/color conversion failed
#define RAWDEC_ERROR_NO_MEMORY		-4
#define RAWDEC_ERROR_TOO_LARGE		-5	// image exceeds max_pixels
#define RAWDEC_ERROR_THUMB			-6

typedef struct rawdec_s rawdec_t;

typedef struct rawdec_options_s
{
	int half_size;		// 1 = skip half the pixels (fast preview)
	int quality;		// RAWDEC_QUALITY_*
	int use_camera_wb;	// 1 = as shot white balance (recommended)
	int auto_bright;	// 1 = scale brightness like a camera JPEG
	int highlight;		// 0 = clip, 1..9 = LibRaw highlight recovery modes
	int max_pixels;		// 0 = unlimited, otherwise reject larger images
} rawdec_options_t;

typedef struct rawdec_info_s
{
	int width;			// processed width, orientation not applied
	int height;			// processed height, orientation not applied
	int flip;			// LibRaw flip code: 0, 3, 5, 6
	int orientation;	// EXIF orientation 1..8 derived from flip
	int thumb_width;
	int thumb_height;
	int thumb_format;	// 0 = none, 1 = jpeg, 2 = rgb bitmap
	char make[64];
	char model[64];
	char timestamp[24];
	float iso;
	float shutter;
	float aperture;
	float focal_len;
} rawdec_info_t;

typedef struct rawdec_image_s
{
	unsigned char *pixels;	// BGRA, top-down, stride = width * 4
	int width;
	int height;
	int stride;
} rawdec_image_t;

// open a RAW file from memory.  The buffer must stay valid until rawdec_close.
rawdec_t *rawdec_open_buffer(const void *data, size_t size, int *err);
// open a RAW file from disk (UTF-8 path, POSIX only).
rawdec_t *rawdec_open_file(const char *filename, int *err);

int rawdec_get_info(rawdec_t *raw, rawdec_info_t *info);

// extract the embedded preview.  *jpeg is allocated with malloc and must be
// released with rawdec_free_buffer.  Returns RAWDEC_OK when a preview exists.
int rawdec_get_thumb(rawdec_t *raw, unsigned char **jpeg, size_t *size, int *format);

// decode the whole image.  The result is upright (EXIF orientation applied).
int rawdec_load(rawdec_t *raw, const rawdec_options_t *options, rawdec_image_t *image);

void rawdec_free_image(rawdec_image_t *image);
void rawdec_free_buffer(void *buffer);
void rawdec_close(rawdec_t *raw);

const char *rawdec_error_string(int err);
const char *rawdec_version(void);

void rawdec_options_default(rawdec_options_t *options);

#ifdef __cplusplus
}
#endif

#endif
