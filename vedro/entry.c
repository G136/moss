#include "general.h"
#include "vga.h"
#include "drawing.h"
#include "printing.h"
#include "cpu.h"
#include "alloc.h"
#include "panic-and-assert.h"
#include "int.h"



static dword global = 0;
static void princ() {
  printf("%d ", global++);
}

static void timer_handler(int_context *context) {
  /* global = 0; */  
  /* princ(); */

  /* if (global < 67) { */
  /*   int_controller_daddy_eoi(); */

  /*   cpu_sti(); */
  /* } */
  /* cpu_ouroboros(); */


  // 20
  int_controller_mask_timer(true);

  printf("hold up!\n\r");
  for (dword i = 0; i < 1000; i++) { cpu_wait(); }

  cpu_sti();
  
  printf("hold up up!\n\r");
  for (dword i = 0; i < 1000; i++) { cpu_wait(); }
  printf("hold down!\n\r");
}

static void keyboard_handler(int_context *context, byte scancode) {
  printf("0x%x ", scancode);
  
  /* int_controller_daddy_eoi(); */
  
  /* cpu_sti(); */
  
  cpu_ouroboros();
}

void entry() {
  //draw_wallpaper();
  //draw_stripes();
  draw_colors();
  
  window_init(12,
	      3,
	      VGA_TEXT_WIDTH - 24,
	      VGA_TEXT_HEIGHT - 6);
  
  int_descriptor_table_init(false);
  int_controller_init(true);

  
  /* cpu_fun_registers(); */ // LOLLLLLLLLLLLLLLLLL
  
  /* cpu_fun_divide_by_zero(); */
  /* cpu_fun_int(); */
  /* cpu_sti(); */

  
  int_timer_handler = &timer_handler;
  int_controller_mask_timer(false);

  int_keyboard_handler = &keyboard_handler;
  int_controller_mask_keyboard(false);

  cpu_sti();
  
  cpu_ouroboros();
  while (true) { princ(); }
}
