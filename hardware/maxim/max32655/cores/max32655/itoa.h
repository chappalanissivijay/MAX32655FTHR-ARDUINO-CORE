#ifndef _ITOA_H_
#define _ITOA_H_

#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

extern char *ltoa(long value, char *string, int radix);
extern char *ultoa(unsigned long value, char *string, int radix);

#ifdef __cplusplus
}
#endif

#endif
