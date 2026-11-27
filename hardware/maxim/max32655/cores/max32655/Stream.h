#ifndef Stream_h
#define Stream_h

#include <inttypes.h>
#include "Print.h"

enum LookaheadMode {
    SKIP_ALL,
    SKIP_NONE,
    SKIP_WHITESPACE
};

#define NO_IGNORE_CHAR '\x01'

class Stream : public Print {
protected:
    unsigned long _timeout;
    unsigned long _startMillis;
    int timedRead();
    int timedPeek();
    int peekNextDigit(LookaheadMode lookahead, bool detectDecimal);

public:
    virtual int available() = 0;
    virtual int read() = 0;
    virtual int peek() = 0;

    Stream() { _timeout = 1000; }

    void setTimeout(unsigned long timeout);
    unsigned long getTimeout(void) { return _timeout; }

    bool find(const char *target);
    bool find(const uint8_t *target) { return find((const char *)target); }
    bool find(const char *target, size_t length);
    bool find(const uint8_t *target, size_t length) { return find((const char *)target, length); }
    bool find(char target) { return find(&target, 1); }

    bool findUntil(const char *target, const char *terminator);
    bool findUntil(const uint8_t *target, const char *terminator)
    {
        return findUntil((const char *)target, terminator);
    }
    bool findUntil(const char *target, size_t targetLen, const char *terminate, size_t termLen);
    bool findUntil(const uint8_t *target, size_t targetLen, const char *terminate, size_t termLen)
    {
        return findUntil((const char *)target, targetLen, terminate, termLen);
    }

    long parseInt(LookaheadMode lookahead = SKIP_ALL, char ignore = NO_IGNORE_CHAR);
    float parseFloat(LookaheadMode lookahead = SKIP_ALL, char ignore = NO_IGNORE_CHAR);

    size_t readBytes(char *buffer, size_t length);
    size_t readBytes(uint8_t *buffer, size_t length) { return readBytes((char *)buffer, length); }
    size_t readBytesUntil(char terminator, char *buffer, size_t length);
    size_t readBytesUntil(char terminator, uint8_t *buffer, size_t length)
    {
        return readBytesUntil(terminator, (char *)buffer, length);
    }

    String readString();
    String readStringUntil(char terminator);

protected:
    long parseInt(char ignore) { return parseInt(SKIP_ALL, ignore); }
    float parseFloat(char ignore) { return parseFloat(SKIP_ALL, ignore); }

    struct MultiTarget {
        const char *str;
        size_t len;
        size_t index;
    };

    int findMulti(struct MultiTarget *targets, int tCount);
};

#undef NO_IGNORE_CHAR
#endif
