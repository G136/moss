#include "general.h"


#pragma once

typedef struct {
  // cs eip
  dword edi, esi, ebp, esp, ebx, edx, ecx, eax;
  dword gs : 16, : 16; //// ORDER ???????????????
  dword fs : 16, : 16;
  dword es : 16, : 16;
  dword ds : 16, : 16;
  dword vec;
  dword err;
  dword eip;
  dword cs : 16, : 16;
  //dword : 16, cs : 16;
  dword eflags;
} int_context;

static_assert(sizeof(int_context) == (8 + 4 + 3 + 1 + 1) * 4);


typedef enum {
  TIMER,
  KEYBOARD,
  DEVICE_COUNT
} int_irq;

/* typedef void (*)(int_context*) int_handler_timer; */
/* typedef void (*)(int_context*, byte) int_handler_keyboard; */
extern void (*int_timer_handler)(int_context*);
extern void (*int_keyboard_handler)(int_context*, byte);

			     /********************/
			     /* DESCRIPTOR TABLE */
                             /********************/

//
void int__universal_handler(int_context* context);
//

void int_descriptor_table_init(bool trap_gates);


extern void int__lidt(void *addr);


typedef struct {
  word  offset0 : 16;
  word  segment : 16;
  byte  fix0    :  8;
  byte  type    :  3;
  byte  d       :  1;
  byte  fix1    :  1;
  byte  privlvl :  2;
  byte  present :  1;
  word  offset1 : 16;
} int__descriptor;

static_assert(sizeof(int__descriptor) == sizeof(qword));


typedef struct __attribute__((packed)) {
  word  limit : 16;
  dword addr  : 32;
} int__dtd;

static_assert(sizeof(int__dtd) == sizeof(word) + sizeof(dword));


				/**************/
				/* CONTROLLER */
				/**************/

void int_controller_init(bool auto_eoi);

void int_controller_daddy_eoi();
void int_controller_child_eoi();

void int_controller_mask_timer(bool do_masking);
void int_controller_mask_keyboard(bool do_masking);
