#ifndef __PGMSPACE_H_
#define __PGMSPACE_H_ 1

#include <stdint.h>
#include <string.h>

#define PROGMEM
#define PGM_P       const char *
#define PGM_VOID_P  const void *
#define PSTR(s)     (s)

#define pgm_read_byte(addr)       (*(const uint8_t *)(addr))
#define pgm_read_word(addr)       (*(const uint16_t *)(addr))
#define pgm_read_dword(addr)      (*(const uint32_t *)(addr))
#define pgm_read_float(addr)      (*(const float *)(addr))
#define pgm_read_ptr(addr)        (*(const void * const *)(addr))

#define pgm_read_byte_near(addr)  pgm_read_byte(addr)
#define pgm_read_word_near(addr)  pgm_read_word(addr)
#define pgm_read_dword_near(addr) pgm_read_dword(addr)
#define pgm_read_float_near(addr) pgm_read_float(addr)
#define pgm_read_ptr_near(addr)   pgm_read_ptr(addr)

#define pgm_read_byte_far(addr)   pgm_read_byte(addr)
#define pgm_read_word_far(addr)   pgm_read_word(addr)
#define pgm_read_dword_far(addr)  pgm_read_dword(addr)
#define pgm_read_float_far(addr)  pgm_read_float(addr)
#define pgm_read_ptr_far(addr)    pgm_read_ptr(addr)

#define memcmp_P(a, b, n)     memcmp((a), (b), (n))
#define memcpy_P(dest, s, n)  memcpy((dest), (s), (n))
#define memccpy_P             memccpy
#define memmem_P              memmem
#define strcpy_P(dest, s)     strcpy((dest), (s))
#define strncpy_P(dest, s, n) strncpy((dest), (s), (n))
#define strcat_P(dest, s)     strcat((dest), (s))
#define strncat_P(dest, s, n) strncat((dest), (s), (n))
#define strcmp_P(a, b)        strcmp((a), (b))
#define strncmp_P(a, b, n)    strncmp((a), (b), (n))
#define strcasecmp_P(a, b)    strcasecmp((a), (b))
#define strncasecmp_P(a,b,n)  strncasecmp((a), (b), (n))
#define strlen_P(s)           strlen((s))
#define strnlen_P(s, n)       strnlen((s), (n))
#define strstr_P(a, b)        strstr((a), (b))
#define sprintf_P             sprintf
#define snprintf_P            snprintf
#define vsnprintf_P           vsnprintf

#endif
