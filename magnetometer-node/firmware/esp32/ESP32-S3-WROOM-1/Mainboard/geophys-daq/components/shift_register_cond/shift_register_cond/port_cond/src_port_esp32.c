/**
 * @file SRC_port_esp32.c
 * @brief ESP32-S3 implementation of SRC_port.h.
 */

#include "SRC_port.h"

#include "driver/gpio.h"
#include "rom/ets_sys.h"

/* Pin assignment — matches the schematic. */
#define PIN_DATA       GPIO_NUM_40
#define PIN_SHIFT_CLK  GPIO_NUM_41
#define PIN_LATCH      GPIO_NUM_NC
#define PIN_OE_N       GPIO_NUM_NC

static gpio_num_t pin_of(SRC_line_t line)
{
    switch (line) {
        case SRC_LINE_DATA:      return PIN_DATA;
        case SRC_LINE_SHIFT_CLK: return PIN_SHIFT_CLK;
        case SRC_LINE_LATCH:     return PIN_LATCH;
        case SRC_LINE_OE_N:      return PIN_OE_N;
        default:                return GPIO_NUM_NC;
    }
}

int SRC_port_init(void)
{
    /* Étape 1 : configurer DATA/SHIFT_CLK en sortie d'abord,
     * car sr_set_pin() en dépend pour décaler les bits vers
     * le second registre qui pilote OE_N/LATCH. */
    const gpio_config_t cfg = {
        .pin_bit_mask = (1ULL << PIN_DATA)      |
                        (1ULL << PIN_SHIFT_CLK),
        .mode         = GPIO_MODE_OUTPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE,
    };
    esp_err_t err = gpio_config(&cfg);
    if (err != ESP_OK) {
        return err;
    }

    gpio_set_level(PIN_SHIFT_CLK, 0);
    gpio_set_level(PIN_DATA,      0);

    /* Étape 2 : maintenant que DATA/CLK peuvent réellement
     * commuter, pousser l'état sûr dans le second SR. */
    sr_set_pin(2, 1);  /* OE_N (active low) → sorties désactivées */
    sr_set_pin(1, 0);  /* LATCH */

    return ESP_OK;
}

void SRC_port_write(SRC_line_t line, bool level)
{
    if (line == SRC_LINE_OE_N) {
    
        /* OE_N is connected to SR on the mainboard */;
        sr_set_pin(2, !level);  /* active low */    
    } else if (line == SRC_LINE_LATCH) {
        /* LATCH is connected to SR on the mainboard */;
        sr_set_pin(1, level);
    } else {

       gpio_set_level(pin_of(line), level ? 1 : 0);
    }

}

void SRC_port_delay_short(void)
{
    ets_delay_us(1);
}
