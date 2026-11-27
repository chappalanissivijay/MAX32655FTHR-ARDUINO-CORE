#include "dtostrf.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

char *dtostrf(double val, signed char width, unsigned char prec, char *sout)
{
    if (sout == NULL) {
        return NULL;
    }

    if (isnan(val)) {
        strcpy(sout, "nan");
        return sout;
    }
    if (isinf(val)) {
        strcpy(sout, (val < (double)0) ? "-inf" : "inf");
        return sout;
    }

    char fmt[20];
    snprintf(fmt, sizeof(fmt), "%%%d.%df", (int)width, (int)prec);
    sprintf(sout, fmt, val);
    return sout;
}
