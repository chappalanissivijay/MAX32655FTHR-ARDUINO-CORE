#include "itoa.h"

static void reverse(char *str, int len)
{
    int i = 0;
    int j = len - 1;
    while (i < j) {
        char tmp = str[i];
        str[i] = str[j];
        str[j] = tmp;
        i++;
        j--;
    }
}

char *ultoa(unsigned long value, char *string, int radix)
{
    if (string == 0 || radix < 2 || radix > 36) {
        return string;
    }

    int idx = 0;
    do {
        unsigned long rem = value % (unsigned long)radix;
        string[idx++] = (char)((rem < 10) ? ('0' + rem) : ('a' + rem - 10));
        value /= (unsigned long)radix;
    } while (value != 0);

    string[idx] = '\0';
    reverse(string, idx);
    return string;
}

char *ltoa(long value, char *string, int radix)
{
    if (string == 0 || radix < 2 || radix > 36) {
        return string;
    }

    if (radix == 10 && value < 0) {
        string[0] = '-';
        ultoa((unsigned long)(-(value + 1)) + 1UL, string + 1, radix);
        return string;
    }

    return ultoa((unsigned long)value, string, radix);
}
