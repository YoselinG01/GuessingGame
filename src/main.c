#include <stdio.h>
#include <unistd.h>
#include "../includes/peripherals/lcd.h"
#include "../includes/peripherals/game_logic.h"
#include "../lib/address_map_arm.h"
#include "../includes/hal/hal-api.h"

int main() {
    lcd_handle_t lcd = {0};

    // Initialize LCD
    if (lcd_init(&lcd) != 0) {
        printf("Failed to init LCD\n");
        return -1;
    }

    // Open HAL mapping for LW bridge peripherals
    hal_map_t hal_map = {0};
    if (hal_open(&hal_map) != 0) {
        printf("Failed to open HAL mapping\n");
        lcd_cleanup(&lcd);
        return -1;
    }

    // Start the game with real SW_BASE and KEY_BASE addresses
    start_game(&lcd,
               hal_get_virtual_addr(&hal_map, SW_BASE),
               hal_get_virtual_addr(&hal_map, KEY_BASE));

    // Close HAL mapping
    hal_close(&hal_map);

    // Clean up LCD
    lcd_cleanup(&lcd);

    printf("Game complete\n");
    return 0;
}


