#include "general.h"

extern void cpu_hlt();
extern void cpu_ouroboros();
extern void cpu_cli();
extern void cpu_sti();
extern byte cpu_in(word port);
extern void cpu_out(word port, byte data);
extern void cpu_wait();
extern void cpu_fun_int();
extern void cpu_fun_registers();
extern void cpu_fun_divide_by_zero();
