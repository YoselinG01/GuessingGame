#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "lcd.h"

// Start the guess-the-number game using LCD and switches
void start_game(lcd_handle_t *lcd, void *sw_base, void *key_base);

#endif // GAME_LOGIC_H
