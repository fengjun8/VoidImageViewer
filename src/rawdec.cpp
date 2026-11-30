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

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

#include "rawdec.h"

#include "libraw/libraw.h"

#ifdef _MSC_VER
// LibRaw uses htonl/ntohl from winsock2.h for byte swapping.
#pragma comment(lib,"ws2_32.lib")
#endif

struct rawdec_s
{
	libraw_data_t *lr;
	unsigned char *owned_buffer;		// set when the file was read by us
	size_t owned_buffer_size;
	int is_opened;
	int is_unpacked;
	rawdec_info_t info;
};

static void rawdec_copy_string(char *dst, size_t dst_size, const char *src)
{
	size_t i;

	if (!dst_size)
	{
		return;
	}

	if (!src)
	{
		src = "";
	}

	for(i = 0; (i + 1) < dst_size; i++)
	{
		if (!src[i])
		{
			break;
		}

		dst[i] = src[i];
	}

	dst[i] = 0;
}

static int rawdec_orientation_from_flip(int flip)
{
	// LibRaw flip: 0 = none, 3 = 180, 5 = 90 CCW, 6 = 90 CW.
	// Report the matching EXIF orientation so callers can display it.
	switch(flip)
	{
		case 3:
			return 3;

		case 5:
			return 8;

		case 6:
			return 6;

		default:
			return 1;
	}
}

static void rawdec_fill_info(rawdec_t *raw)
{
	libraw_data_t *lr;
	rawdec_info_t *info;

	lr = raw->lr;
	info = &raw->info;

	memset(info, 0, sizeof(rawdec_info_t));

	info->width = lr->sizes.iwidth;
	info->height = lr->sizes.iheight;

	if (info->width <= 0)
	{
		info->width = lr->sizes.width;
	}

	if (info->height <= 0)
	{
		info->height = lr->sizes.height;
	}

	info->flip = lr->sizes.flip;
	info->orientation = rawdec_orientation_from_flip(info->flip);

	info->thumb_width = lr->thumbnail.twidth;
	info->thumb_height = lr->thumbnail.theight;

	switch(lr->thumbnail.tformat)
	{
		case LIBRAW_THUMBNAIL_JPEG:
			info->thumb_format = 1;
			break;

		case LIBRAW_THUMBNAIL_BITMAP:
			info->thumb_format = 2;
			break;

		default:
			info->thumb_format = 0;
			break;
	}

	rawdec_copy_string(info->make, sizeof(info->make), lr->idata.make);
	rawdec_copy_string(info->model, sizeof(info->model), lr->idata.model);

	if (lr->other.timestamp > 0)
	{
		struct tm *tm_value;

		tm_value = localtime(&lr->other.timestamp);

		if (tm_value)
		{
			strftime(info->timestamp, sizeof(info->timestamp), "%Y-%m-%d %H:%M:%S", tm_value);
		}
	}

	info->iso = lr->other.iso_speed;
	info->shutter = lr->other.shutter;
	info->aperture = lr->other.aperture;
	info->focal_len = lr->other.focal_len;
}

rawdec_t *rawdec_open_buffer(const void *data, size_t size, int *err)
{
	rawdec_t *raw;
	int ret;

	if (err)
	{
		*err = RAWDEC_ERROR_OPEN;
	}

	if ((!data) || (!size))
	{
		return NULL;
	}

	raw = (rawdec_t *)calloc(1, sizeof(rawdec_t));

	if (!raw)
	{
		if (err)
		{
			*err = RAWDEC_ERROR_NO_MEMORY;
		}

		return NULL;
	}

	raw->lr = libraw_init(0);

	if (!raw->lr)
	{
		free(raw);

		if (err)
		{
			*err = RAWDEC_ERROR_NO_MEMORY;
		}

		return NULL;
	}

	ret = libraw_open_buffer(raw->lr, data, size);

	if (ret != LIBRAW_SUCCESS)
	{
		libraw_close(raw->lr);
		free(raw);

		if (err)
		{
			*err = RAWDEC_ERROR_OPEN;
		}

		return NULL;
	}

	raw->is_opened = 1;

	rawdec_fill_info(raw);

	if (err)
	{
		*err = RAWDEC_OK;
	}

	return raw;
}

rawdec_t *rawdec_open_file(const char *filename, int *err)
{
	FILE *f;
	unsigned char *buffer;
	long file_size;
	size_t read_size;
	rawdec_t *raw;

	if (err)
	{
		*err = RAWDEC_ERROR_OPEN;
	}

	if (!filename)
	{
		return NULL;
	}

	f = fopen(filename, "rb");

	if (!f)
	{
		return NULL;
	}

	if ((fseek(f, 0, SEEK_END) != 0) || ((file_size = ftell(f)) <= 0) || (fseek(f, 0, SEEK_SET) != 0))
	{
		fclose(f);
		return NULL;
	}

	buffer = (unsigned char *)malloc((size_t)file_size);

	if (!buffer)
	{
		fclose(f);

		if (err)
		{
			*err = RAWDEC_ERROR_NO_MEMORY;
		}

		return NULL;
	}

	read_size = fread(buffer, 1, (size_t)file_size, f);
	fclose(f);

	if (read_size != (size_t)file_size)
	{
		free(buffer);
		return NULL;
	}

	raw = rawdec_open_buffer(buffer, (size_t)file_size, err);

	if (!raw)
	{
		free(buffer);
		return NULL;
	}

	raw->owned_buffer = buffer;
	raw->owned_buffer_size = (size_t)file_size;

	return raw;
}

int rawdec_get_info(rawdec_t *raw, rawdec_info_t *info)
{
	if ((!raw) || (!raw->is_opened) || (!info))
	{
		return RAWDEC_ERROR_OPEN;
	}

	*info = raw->info;

	return RAWDEC_OK;
}

int rawdec_get_thumb(rawdec_t *raw, unsigned char **out, size_t *out_size, int *out_format)
{
	libraw_processed_image_t *thumb;
	int ret;
	int lr_error;

	if (out)
	{
		*out = NULL;
	}

	if (out_size)
	{
		*out_size = 0;
	}

	if (out_format)
	{
		*out_format = 0;
	}

	if ((!raw) || (!raw->is_opened) || (!out) || (!out_size))
	{
		return RAWDEC_ERROR_THUMB;
	}

	ret = libraw_unpack_thumb(raw->lr);

	if (ret != LIBRAW_SUCCESS)
	{
		return RAWDEC_ERROR_THUMB;
	}

	lr_error = 0;
	thumb = libraw_dcraw_make_mem_thumb(raw->lr, &lr_error);

	if ((!thumb) || (thumb->data_size == 0))
	{
		if (thumb)
		{
			libraw_dcraw_clear_mem(thumb);
		}

		return RAWDEC_ERROR_THUMB;
	}

	*out = (unsigned char *)malloc(thumb->data_size);

	if (!*out)
	{
		libraw_dcraw_clear_mem(thumb);
		return RAWDEC_ERROR_NO_MEMORY;
	}

	memcpy(*out, thumb->data, thumb->data_size);
	*out_size = thumb->data_size;

	if (out_format)
	{
		*out_format = (thumb->type == LIBRAW_IMAGE_JPEG) ? 1 : 2;
	}

	libraw_dcraw_clear_mem(thumb);

	return RAWDEC_OK;
}

// Convert the RGB output of LibRaw into a top-down BGRA buffer.
// LibRaw already rotates the image according to the EXIF orientation
// (see LibRaw::copy_mem_image / flip_index), so no extra transform is done here.
static unsigned char *rawdec_convert(const unsigned char *src, int wide, int high)
{
	unsigned char *dst;
	size_t pixel_count;
	size_t i;

	if ((wide <= 0) || (high <= 0))
	{
		return NULL;
	}

	pixel_count = (size_t)wide * (size_t)high;

	if (pixel_count > ((size_t)-1) / 4)
	{
		return NULL;
	}

	dst = (unsigned char *)malloc(pixel_count * 4);

	if (!dst)
	{
		return NULL;
	}

	for(i = 0; i < pixel_count; i++)
	{
		dst[i * 4 + 0] = src[i * 3 + 2];
		dst[i * 4 + 1] = src[i * 3 + 1];
		dst[i * 4 + 2] = src[i * 3 + 0];
		dst[i * 4 + 3] = 255;
	}

	return dst;
}

int rawdec_load(rawdec_t *raw, const rawdec_options_t *options, rawdec_image_t *image)
{
	libraw_data_t *lr;
	libraw_processed_image_t *processed;
	rawdec_options_t defaults;
	unsigned long long pixel_count;
	int lr_error;
	int ret;

	if ((!raw) || (!raw->is_opened) || (!image))
	{
		return RAWDEC_ERROR_OPEN;
	}

	if (!options)
	{
		rawdec_options_default(&defaults);
		options = &defaults;
	}

	image->pixels = NULL;
	image->width = 0;
	image->height = 0;
	image->stride = 0;

	lr = raw->lr;

	pixel_count = (unsigned long long)raw->info.width * (unsigned long long)raw->info.height;

	if ((options->max_pixels > 0) && (pixel_count > (unsigned long long)options->max_pixels))
	{
		return RAWDEC_ERROR_TOO_LARGE;
	}

	lr->params.half_size = options->half_size ? 1 : 0;

	switch(options->quality)
	{
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 11:
		case 12:
			lr->params.user_qual = options->quality;
			break;

		default:
			lr->params.user_qual = RAWDEC_QUALITY_AHD;
			break;
	}

	if ((options->highlight >= 0) && (options->highlight <= 9))
	{
		}
	lr->params.use_camera_wb = options->use_camera_wb ? 1 : 0;
	lr->params.no_auto_bright = options->auto_bright ? 0 : 1;
	lr->params.output_bps = 8;
	lr->params.output_color = 1;	// sRGB
	lr->params.output_tiff = 0;

	ret = libraw_unpack(lr);

	if (ret != LIBRAW_SUCCESS)
	{
		return RAWDEC_ERROR_UNPACK;
	}

	raw->is_unpacked = 1;

	ret = libraw_dcraw_process(lr);

	if (ret != LIBRAW_SUCCESS)
	{
		return RAWDEC_ERROR_PROCESS;
	}

	lr_error = 0;
	processed = libraw_dcraw_make_mem_image(lr, &lr_error);

	if (!processed)
	{
		return RAWDEC_ERROR_PROCESS;
	}

	if ((processed->type != LIBRAW_IMAGE_BITMAP) || (processed->bits != 8) || (processed->colors < 3))
	{
		libraw_dcraw_clear_mem(processed);
		return RAWDEC_ERROR_PROCESS;
	}

	{
		size_t expected;

		expected = (size_t)processed->width * (size_t)processed->height * 3;

		if ((size_t)processed->data_size < expected)
		{
			libraw_dcraw_clear_mem(processed);
			return RAWDEC_ERROR_PROCESS;
		}
	}

	image->width = (int)processed->width;
	image->height = (int)processed->height;
	image->pixels = rawdec_convert(processed->data, image->width, image->height);

	libraw_dcraw_clear_mem(processed);

	if (!image->pixels)
	{
		return RAWDEC_ERROR_NO_MEMORY;
	}

	image->stride = image->width * 4;

	return RAWDEC_OK;
}

void rawdec_free_image(rawdec_image_t *image)
{
	if (image)
	{
		if (image->pixels)
		{
			free(image->pixels);
		}

		image->pixels = NULL;
		image->width = 0;
		image->height = 0;
		image->stride = 0;
	}
}

void rawdec_free_buffer(void *buffer)
{
	if (buffer)
	{
		free(buffer);
	}
}

void rawdec_close(rawdec_t *raw)
{
	if (raw)
	{
		if (raw->lr)
		{
			libraw_close(raw->lr);
		}

		if (raw->owned_buffer)
		{
			free(raw->owned_buffer);
		}

		free(raw);
	}
}

void rawdec_options_default(rawdec_options_t *options)
{
	if (options)
	{
		options->half_size = 0;
		options->quality = RAWDEC_QUALITY_AHD;
		options->use_camera_wb = 1;
		options->auto_bright = 1;
		options->highlight = 0;
		options->max_pixels = 0;
	}
}

const char *rawdec_error_string(int err)
{
	switch(err)
	{
		case RAWDEC_OK:
			return "ok";

		case RAWDEC_ERROR_OPEN:
			return "unsupported or corrupt file";

		case RAWDEC_ERROR_UNPACK:
			return "failed to unpack raw data";

		case RAWDEC_ERROR_PROCESS:
			return "failed to process image";

		case RAWDEC_ERROR_NO_MEMORY:
			return "out of memory";

		case RAWDEC_ERROR_TOO_LARGE:
			return "image is too large";

		case RAWDEC_ERROR_THUMB:
			return "no embedded preview";

		default:
			return "unknown error";
	}
}

const char *rawdec_version(void)
{
	return libraw_version();
}
