#include "printing.h"
#include "vga.h"

struct {
  dword x, y, w, h;
  struct {
    dword x, y;
  } cursor;
} window;

// https://gcc.gnu.org/onlinedocs/cpp/Swallowing-the-Semicolon.html
#define WINDOW_DO(STATEMENTS)						\
  do {									\
    for (window.cursor.x = 0;						\
	 window.cursor.x < window.w;					\
	 window.cursor.x++) {						\
      for (window.cursor.y = 0;						\
	   window.cursor.y < window.h;					\
           window.cursor.y++)						\
	{ STATEMENTS }							\
    }									\
  } while(0)

#define WINDOW_CURSOR_VGA_TEXT_X window.x + window.cursor.x
#define WINDOW_CURSOR_VGA_TEXT_Y window.y + window.cursor.y

#define WINDOW_CHAR_AT_CURSOR \
  VGA_CHAR_AT(WINDOW_CURSOR_VGA_TEXT_X, WINDOW_CURSOR_VGA_TEXT_Y)

void window_clear() {
  WINDOW_DO(WINDOW_CHAR_AT_CURSOR = ' ';);
  window.cursor.x = 0;
  window.cursor.y = 0;
}

void window_init(dword x, dword y, dword w, dword h) {
  window.x = x;
  window.y = y;
  window.w = w;
  window.h = h;

  WINDOW_DO(/*VGA_ATTR_AT(WINDOW_CURSOR_VGA_TEXT_X,
	      WINDOW_CURSOR_VGA_TEXT_Y) -= 16;*/
	    vga_set_bg_col(BLACK,
			   WINDOW_CURSOR_VGA_TEXT_X,
			   WINDOW_CURSOR_VGA_TEXT_Y);
	    vga_set_fg_col(WHITE,
			   WINDOW_CURSOR_VGA_TEXT_X,
			   WINDOW_CURSOR_VGA_TEXT_Y);
	    WINDOW_CHAR_AT_CURSOR =
	    (byte)(WINDOW_CURSOR_VGA_TEXT_X ^ WINDOW_CURSOR_VGA_TEXT_Y););
  window_clear();
}

void window_feed() {
  WINDOW_DO(
      if (window.cursor.y == window.h - 1) {
	WINDOW_CHAR_AT_CURSOR = ' ';
      } else {
	VGA_CHAR_AT(WINDOW_CURSOR_VGA_TEXT_X, WINDOW_CURSOR_VGA_TEXT_Y) =
	  VGA_CHAR_AT(WINDOW_CURSOR_VGA_TEXT_X, WINDOW_CURSOR_VGA_TEXT_Y + 1);
      });

  window.cursor.x = 0;
}


/* these two are here for silly reasons mostly */

void window_cursor_previous_line() {
  if (--window.cursor.y == -1) {
    window.cursor.x = 0;
    window.cursor.y = 0;
  }
}

void window_cursor_backward() {
  if (--window.cursor.x == -1) {
    window.cursor.x = window.w - 1;
    window_cursor_previous_line();
  }
}

/* ~ */

void window_cursor_next_line() {
  if (++window.cursor.y == window.h) {
    window_feed();
    window.cursor.y--;
  }
}

void window_cursor_forward() {
  if (++window.cursor.x == window.w) {
    window.cursor.x = 0;
    window_cursor_next_line();
  }
}
 

void putchar(char c) {
  WINDOW_CHAR_AT_CURSOR = c;
  window_cursor_forward();
}

// (like above but can handle escape sequences)
void printchar(char c) {
  switch (c) {
  case '\n':
    window_cursor_next_line();
    break;

  case '\r':
    window.cursor.x = 0;
    break;

  default:
    putchar(c);
    break;
  }
}

void print(const char *string) {
  for (; *string != '\0'; string++) {
    printchar(*string);
  }
}

void printnum(dword number, dword base) {
  char digits[] = "0123456789ABCDEFGHIJKLMOPQRSTUVWXYZ";

  /*
  for (; number > 0; number /= base) {
    putchar(digits[number % base]);
  }
  */

  if (number == 0) {
    putchar(digits[0]);
    return;
  }

  dword numlen = 0;
  dword number_number = number;

  for (dword counting_number = number;
       counting_number > 0;
       counting_number /= base) {
    numlen++;
    putchar(' ');
  }
  window_cursor_forward();

  for (; number > 0; number /= base) {
    window_cursor_backward();
    window_cursor_backward();
    putchar(digits[number % base]);
  }

  for (dword i = 0; i < numlen; i++) {
    window_cursor_forward();
  }
  window_cursor_backward();
}

void printf(const char* fmt, ...) {
  va_list args;
  va_start(args, fmt);

  for (; *fmt != '\0'; fmt++) {
    if (*fmt == '%') {
      fmt++;
      switch (*fmt) {
      case 'b':
	printnum(va_arg(args, dword), 0b10);
	break;
      case 'd':
	printnum(va_arg(args, dword), 10);
	break;
      case 'x':
	printnum(va_arg(args, dword), 0x10);
	break;
      case 'c':
	printchar((char)va_arg(args, dword));
	break;
      case 's':
	print(va_arg(args, const char*));
	break;
      default:
	// lol
	// PANIC("unknown format specifier"); // : %c [string]
	printchar(*fmt);
      }
    } else {
      printchar(*fmt);
    }
  }

  va_end(args);
}
