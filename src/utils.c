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
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

const char lc_cval[16] = "0123456789abcdef";

static int lc_val_pos(const char c) {
  for (int i = 0; i < 16; i++) {
    if (lc_cval[i] == c)
      return i;
  }

  return 0;
}

lc_rgb *lc_rgb_from_text(const char *str) {
  char *cp = (char *)str;
  char c;
  lc_rgb *rgb;

  if (strlen(str) < 7)
    return NULL;

  cp++; // skip #
  rgb = (lc_rgb *)malloc(sizeof(*rgb));

  for (int i = 0; i < 6; i++, cp++) {
    c = tolower(*cp);
    switch (i) {
      case 0:
        rgb->r = lc_val_pos(c) * 16;
        break;
      case 1:
        rgb->r += lc_val_pos(c);
      case 2:
        rgb->g = lc_val_pos(c) * 16;
        break;
      case 3:
        rgb->g += lc_val_pos(c);
      case 4:
        rgb->b = lc_val_pos(c) * 16;
        break;
      case 5:
        rgb->b += lc_val_pos(c);
      default:
        break;
    }
  }

  return rgb;
}

