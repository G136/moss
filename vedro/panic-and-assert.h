#include "cpu.h"
#include "printing.h"

#define PANIC(...)				\
  do {						\
    cpu_cli();					\
    /* window_clear(); */			\
    print("!!!! ");				\
    printf(__VA_ARGS__);			\
    cpu_ouroboros();					\
  } while(0)

#define ASSERT(COND)						\
  do {								\
    if (!(COND)) {						\
      PANIC("ASSERT(%s) at %s:%d", #COND, __FILE__, __LINE__);	\
    }								\
  } while(0)
#ifdef NDEBUG
#define ASSERT(IGNORE) do {} while (0)
#endif
