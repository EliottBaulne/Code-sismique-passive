/**
 * @file shift_register.c
 * @brief Platform-agnostic logic. Only talks to SRC_port.h — no vendor HAL.
 */

#include "shift_register_cond.h"
#include "SRC_port.h"

/* Cached state. Bit 0 is shifted out first (reaches U5); bit 15 stays in U4. */
static uint16_t s_SRC_state = 0x0000;

static void SRC_pulse_clock(void)
{
    SRC_port_write(SRC_LINE_SHIFT_CLK, true);
    SRC_port_delay_short();
    SRC_port_write(SRC_LINE_SHIFT_CLK, false);
    SRC_port_delay_short();
}

static void SRC_pulse_latch(void)
{
    SRC_port_write(SRC_LINE_LATCH, true);
    SRC_port_delay_short();
    SRC_port_write(SRC_LINE_LATCH, false);
}

/*
 * Shift 16 bits out, MSB first. Because U4 is upstream of U5, the bits
 * destined for U5 (0..7) must travel the farthest, so we push them first.
 * Walking from bit 15 down to bit 0 achieves that.
 */
static void SRC_shift_out(uint16_t value)
{
    for (int i = 0; i < 16; ++i) {
        SRC_port_write(SRC_LINE_DATA, (value >> i) & 0x1);
        SRC_pulse_clock();
    }
    SRC_pulse_latch();
}

int SRC_init(void)
{
    int err = SRC_port_init();
    if (err != 0) {
        return err;
    }

    /* Register contents are random at power-on. Shift in zeros
     * to get a known state, then enable outputs. OE_N is already
     * high from SRC_port_init(), so outputs stay Hi-Z until now. */
    s_SRC_state = 0x0000;
    SRC_shift_out(s_SRC_state);

    SRC_port_write(SRC_LINE_OE_N, false);   /* enable outputs (active low) */
    return 0;
}

int SRC_set_pin(SRC_pin_t pin, bool level)
{
    if ((unsigned)pin > 15) {
        return -1;
    }

    const uint16_t mask = (uint16_t)(1u << pin);
    if (level) {
        s_SRC_state |= mask;
    } else {
        s_SRC_state &= (uint16_t)~mask;
    }

    SRC_shift_out(s_SRC_state);
    return 0;
}

bool SRC_get_pin(SRC_pin_t pin)
{
    if ((unsigned)pin > 15) {
        return false;
    }
    return ((s_SRC_state >> pin) & 0x1) != 0;
}

uint16_t SRC_get_state(void)
{
    return s_SRC_state;
}

int SRC_update_pins(uint16_t clear_mask, uint16_t set_mask)
{
    s_SRC_state = (uint16_t)((s_SRC_state & (uint16_t)~clear_mask) | set_mask);
    SRC_shift_out(s_SRC_state);
    return 0;
}

int SRC_write_all(uint16_t value)
{
    s_SRC_state = value;
    SRC_shift_out(s_SRC_state);
    return 0;
}

void SRC_output_enable(bool enable)
{
    SRC_port_write(SRC_LINE_OE_N, !enable);     /* active low */
}
