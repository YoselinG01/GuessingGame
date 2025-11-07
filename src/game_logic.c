#include "../includes/peripherals/game_logic.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "../lib/address_map_arm.h"  // For SW_BASE

#define MAX_TRIES 5

// Read switch input: SW0=1, SW1=2, ..., SW9=10
static int read_switch_value(void *sw_base) {
    volatile unsigned int *sw_ptr = (volatile unsigned int *)sw_base;
    unsigned int sw_val = *sw_ptr & 0x3FF; // Only SW0-SW9

    for (int i = 0; i < 10; i++) {
        if (sw_val & (1 << i)) return i + 1; // SW0=1, SW1=2, etc.
    }

    return 0; // No switch pressed
}

// Wait for KEY0 press
static void wait_for_key0(void *key_base) {
    volatile unsigned int *key_ptr = (volatile unsigned int *)key_base;
    while (!(*key_ptr & 0x1)) {  // KEY0 is LSB
        usleep(100000);           // 0.1s delay to prevent busy wait
    }
    // Wait for release
    while (*key_ptr & 0x1) {
        usleep(100000);
    }
}

void start_game(lcd_handle_t *lcd, void *sw_base, void *key_base) {
    if (!lcd || !lcd->initialized || !sw_base || !key_base) return;

    srand(time(NULL));
    int target = rand() % 10 + 1;  // Random number 1-10
    int guess = 0;
    int tries = 0;

    lcd_write_text(lcd, 0, 0, "Guess a number 1-10");

    while (tries < MAX_TRIES && guess != target) {
        lcd_write_text(lcd, 0, 20, "Set switch and press KEY0");

        // Wait for KEY0 press
        wait_for_key0(key_base);

        // Read switch input
        guess = read_switch_value(sw_base);

        char buffer[32];
        tries++;

        if (guess < target) {
            snprintf(buffer, sizeof(buffer), "TOO LOW! Try %d/%d", tries, MAX_TRIES);
        } else if (guess > target) {
            snprintf(buffer, sizeof(buffer), "TOO HIGH! Try %d/%d", tries, MAX_TRIES);
        } else {
            snprintf(buffer, sizeof(buffer), "CORRECT! YOU WIN!");
        }

        lcd_write_text(lcd, 0, 40, buffer);
        sleep(1);
    }

    if (guess != target) {
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "Game over! Number: %d", target);
        lcd_write_text(lcd, 0, 60, buffer);
    }
}
