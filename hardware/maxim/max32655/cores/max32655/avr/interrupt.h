#ifndef _AVR_INTERRUPT_H_
#define _AVR_INTERRUPT_H_
#include "mxc_device.h"
#define cli() __disable_irq()
#define sei() __enable_irq()
#endif
