#include "int.h"
#include "int-trampoline-generatees.h"
#include "cpu.h"
#include "general.h"

#include "panic-and-assert.h"
#include "alloc.h"


void (*int_timer_handler)(int_context*) = nullptr;
void (*int_keyboard_handler)(int_context*, byte) = nullptr;

void int__universal_handler(int_context *context) {
  switch (context->vec) {
  case 0x20:
    if (int_timer_handler) {
      int_timer_handler(context);
      return;
    }
    break;
  case 0x21:
    if (int_keyboard_handler) {
      int_keyboard_handler(context, cpu_in(0x60));
      return;
    }
    break;
  }

  PANIC("unhandled interrupt 0x%x at 0x%x:0x%x\r\n\r\n"
	
	"eax: 0x%x\r\n"
	"ebx: 0x%x\r\n"
	"ecx: 0x%x\r\n"
	"edx: 0x%x\r\n"
	
	"esp: 0x%x\r\n"
	"ebp: 0x%x\r\n"
	"esi: 0x%x\r\n"
	"edi: 0x%x\r\n"
	
	" ds: 0x%x\r\n"
	" es: 0x%x\r\n"
	" fs: 0x%x\r\n"
	" gs: 0x%x\r\n\r\n"
	
	"err: 0x%x\r\n"
	"eff: 0b%b\r\n",
	
	context->vec, context->cs,  context->eip,
	context->eax, context->ebx, context->ecx, context->edx,
	context->esp, context->ebp, context->esi, context->edi,
	context->ds,  context->es,  context->fs,  context->gs,
	context->err, context->eflags);
}

			     /********************/
			     /* DESCRIPTOR TABLE */
			     /********************/

#define IDT_LEN 256
#define IDT_SIZE 8 * IDT_LEN


void int_descriptor_table_init(bool trap_gates) {
  int__descriptor* idt = alloc_forever(IDT_SIZE, 8);
  
  for (dword i = 0; i < IDT_LEN; i++) {
    idt[i] = (int__descriptor){	 
      .segment = 16,
      .fix0    = 0,
      .d       = 1,
      .fix1    = 0,
      .privlvl = 0,
      .present = 1,

      .offset0 = (dword) int__trampolines[i]  & 0xFFFF,
      .offset1 = (dword) int__trampolines[i] >> 16,

      .type    = trap_gates ? 0b111 : 0b110,
    };
  }

  int__dtd idtd = {
    .limit = IDT_SIZE - 1,
    .addr  = (dword) idt,
  };

  int__lidt(&idtd);
}

				/**************/
				/* CONTROLLER */
				/**************/

#define DADDY_PORT_COMMAND 0x20
#define DADDY_PORT_DATA    0x21

#define CHILD_PORT_COMMAND 0xA0
#define CHILD_PORT_DATA    0xA1

		       /* Initialization Command Words */

//    we are config  icw3
//                v  v 
#define ICW1 0b00010001
//                 ^  ^
//    edge triggered  icw4

// vector offsets
#define ICW2_DADDY 0x20
#define ICW2_CHILD 0x28

// cascade
#define ICW3_DADDY 0b100 // children mask
#define ICW3_CHILD 2     // where it is commected

// fully nested
#define ICW4 0b00000001
//                    ^ LOLLLLLLLLLLLLLLLLLLLLLLLLLLL

#define DADDY_INIT_MASK 0b11111111
#define CHILD_INIT_MASK 0b11111111


void int_controller_init(bool auto_eoi) {
  cpu_out(DADDY_PORT_COMMAND, ICW1);
  cpu_out(CHILD_PORT_COMMAND, ICW1);

  cpu_wait();

  cpu_out(DADDY_PORT_DATA, ICW2_DADDY);
  cpu_out(CHILD_PORT_DATA, ICW2_CHILD);

  cpu_wait();

  cpu_out(DADDY_PORT_DATA, ICW3_DADDY);
  cpu_out(CHILD_PORT_DATA, ICW3_CHILD);
  
  cpu_wait();
  
  cpu_out(DADDY_PORT_DATA, ICW4 | (auto_eoi ? 0b10 : 0));
  cpu_out(CHILD_PORT_DATA, ICW4 | (auto_eoi ? 0b10 : 0));

  cpu_wait();
  
  cpu_out(DADDY_PORT_DATA, DADDY_INIT_MASK);
  cpu_out(CHILD_PORT_DATA, CHILD_INIT_MASK);
}

void int_controller_daddy_eoi() {
  cpu_out(DADDY_PORT_COMMAND, 0x20);
}

/*
void int_controller_child_eoi() {
  int_controller_daddy_eoi();
  cpu_out(CHILD_PORT_COMMAND, 0x20);
}
*/

// enum
// fn* handlers[ENUM_COUNT]
// int_controller_connect(enum, handler)
/* void int_controller_timer_enable() */

void int_controller_mask_timer(bool do_masking) {
  byte mask = cpu_in(DADDY_PORT_DATA);
  
  cpu_out(DADDY_PORT_DATA, do_masking ? (mask | 0b1) : (mask & ~0b1));
}

void int_controller_mask_keyboard(bool do_masking) {
  byte mask = cpu_in(DADDY_PORT_DATA);

  cpu_out(DADDY_PORT_DATA, do_masking ? (mask | 0b10) : (mask & ~0b10));
}
