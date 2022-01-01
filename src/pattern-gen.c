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

#include <libcaptcha.h>
#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <global.h>

lc_bmp * lc_generate_noise(lc_bmp *pattern, int w, int h) {
  lc_bmp *bmp = lc_create_3ch_bmp(w, h);
  int rsize = w * h + 1;
  int rp = 3, mp;
  char *bytes = malloc(rsize * sizeof(char));

  lc_random_bytes(bytes, rsize);

  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++, rp++) {

    if (rp >= rsize)
      rp = 3;

      if (pattern && *(pattern->buffer + y * w + x) != 0) {
         mp = bytes[rp];
         mp = (mp > 0x32 ? 0xFA : mp - 0xAA);

        *(bmp->buffer + (3 * (y * w + x)))     = mp;
        *(bmp->buffer + (3 * (y * w + x)) + 1) = bytes[rp - 2] + 0x8A;
        *(bmp->buffer + (3 * (y * w + x)) + 2) = bytes[rp - 1] + 0x8A;
      } else if (!pattern) {
        *(bmp->buffer + (3 * (y * w + x)))     = bytes[rp - 1];
        *(bmp->buffer + (3 * (y * w + x)) + 1) = bytes[rp - 2];
        *(bmp->buffer + (3 * (y * w + x)) + 2) = bytes[rp];
      }
    }
  }

  free(bytes);

  return bmp;
}

