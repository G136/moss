#include "vga.h"

void draw_wallpaper() {
  color16 palette[] = {
    BLUE,
    LBLUE,
    CYAN,
    LCYAN,
    GREEN,
    LGREEN,
    MAGENTA,
    LMAGENTA
  };
 
  for (dword x = 0; x < VGA_TEXT_WIDTH; x++) {
    for (dword y = 0; y < VGA_TEXT_HEIGHT; y++) {
      dword seed = y / 2 + ((y ^ 17) % 2) + (x % 2);
      vga_set_bg_col(palette[seed % 8], x, y);
      VGA_CHAR_AT(x, y) = ' ';

      if ((x ^ y) % 3 == 0) {
	vga_set_bg_col(palette[(seed + 7) % 8], x, y);
	vga_set_fg_col(palette[(seed + 1) % 8], x, y);
	VGA_CHAR_AT(x, y) = 0xB1;
      }
    }
  }
}

void draw_stripes() {
  color16 bg_stripes[5] = { LCYAN, LRED, WHITE, WHITE, CYAN };
  color16 fg_stripes[5] = { CYAN, WHITE, WHITE, LRED, LCYAN };
  
  dword stripe_cnt = sizeof(bg_stripes) / sizeof(color16);
  
  for (dword x = 0; x < VGA_TEXT_WIDTH; x++) {
    for (dword y = 0; y < VGA_TEXT_HEIGHT; y++) {
      dword progress = y / stripe_cnt;
      
      vga_set_bg_col(bg_stripes[progress], x, y);
      vga_set_fg_col(fg_stripes[progress], x, y);
      
      VGA_CHAR_AT(x, y) = 0xB1;
    }
  }
}

void draw_colors() {
  for (dword x = 0; x < VGA_TEXT_WIDTH; x++) {
    for (dword y = 0; y < VGA_TEXT_HEIGHT; y++) {
      /* vga_set_bg_col(x, x, y); */
      /* vga_set_fg_col(y, x, y); */
      vga_set_fg_col(x * 16 / VGA_TEXT_WIDTH,  x, y);
      vga_set_bg_col(y * 16 / VGA_TEXT_HEIGHT, x, y);
      VGA_CHAR_AT(x, y) = 0xB1;
    }
  }
}
