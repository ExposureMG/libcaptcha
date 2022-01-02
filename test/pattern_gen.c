/*
 *  This program is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU General Public License
 *  as published by the Free Software Foundation; either version 2
 *  of the License, or (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *  Author: g0tsu
 *  Email:  g0tsu at dnmx.0rg
 */

#include <stdio.h>
#include <assert.h>
#include <libcaptcha.h>
#include <errno.h>
#include <global.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"


static int create_shapes_pattern() {
  lc_bmp * text = lc_preset_text("../ttf/dejavu.ttf", "HELLOWORLD", 38, 50, 0, 10, 10);
  lc_bmp * fg = lc_generate_square_shapes(text->w, text->h, 2, 10);
  lc_bmp * bg = lc_generate_square_shapes(text->w, text->h, 2, 10);

  lc_colorize_sepia(bg);

  lc_bmp * cc = lc_pattern_apply(fg, text);
  lc_bmp * out = lc_pattern_merge(bg, cc, 0 , 0);

/*  lc_save_png("/tmp/out.png", out);*/

  lc_free(out);
  lc_free(cc);
  lc_free(bg);
  lc_free(fg);
  lc_free(text);
  return 0;
}

static int create_shapes_pattern_square() {
  lc_bmp * text = lc_preset_text("../ttf/dejavu.ttf", "HELLOWORLD", 38, 50, 0, 10, 10);
  lc_bmp * bmp = lc_preset_square(text, 1, 2);
/*  lc_save_png("/tmp/out.png", bmp);*/
  lc_free(bmp);
  lc_free(text);
  return 0;
}

int main() {
  assert(!create_shapes_pattern());
  assert(!create_shapes_pattern_square());
  return 0;
}

