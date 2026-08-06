/**
 * @file shift_register_cond.h
 * @brief Driver for the daisy-chained 74HC595 pair (U4 + U5).
 *
 * This header is 100% platform-independent. Porting to a new MCU only
 * requires providing an implementation of sr_port.h.
 *
 */

#ifndef SHIFT_REGISTER_COND_H
#define SHIFT_REGISTER_COND_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    /* U5 outputs — bits 0..7 (bit 0 travels farthest) */
    NC0        = 0,
    NC1        = 1,
    NC2        = 2,
    NC3        = 3,
    NC4        = 4,
    NC5        = 5,
    A02        = 6,
    NC7        = 7,

    /* U7 outputs — bits 8..15 */
    A00        = 8,
    A01        = 9,
    A12        = 10,
    A10        = 11,
    A11        = 12,
    A22        = 13,
    A20        = 14,
    A21        = 15,
} src_pin_t;

int      SRC_init(void);
int      SRC_set_pin(src_pin_t pin, bool level);
bool     SRC_get_pin(src_pin_t pin);
uint16_t SRC_get_state(void);
int      SRC_update_pins(uint16_t clear_mask, uint16_t set_mask);
int      SRC_write_all(uint16_t value);
void     SRC_output_enable(bool enable);

#endif /* shift_register_cond.h */
