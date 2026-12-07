/*
 * Copyright (c) 2025 CATIE
 *
 * SPDX-License-Identifier: Apache-2.0
 */


#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

// Recuperation de la LED depuis le Devicetree
static const struct gpio_dt_spec led =
    GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

int main(void)
{
    // Verification de la disponibilite de la LED
    if (!gpio_is_ready_dt(&led)) {
        return 0;
    }

    // Configuration de la LED en sortie
    gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);

    while (1) {
        // Inversion de l'etat de la LED
        gpio_pin_toggle_dt(&led);

        printk("LED toggle\n");

        // Attente de 500 ms
        k_msleep(500);
    }

    return 0;
}
