#include "terminal.h"
#include <iostream>
void TerminalDisplay::display() {
  setCursorPosition(0, 0);
  for (int y = 0; y < Height; y++, std::cout << '\n')
    for (int x = 0; x < Width; x++, std::cout << ' ')
      std::cout << characters[(int)(display_buffer[y][x] * (char_len - 2))];
}
void TerminalDisplay::setCursorPosition(int x, int y) {
  printf("\033[%d;%dH", y + 1, x + 1);
}
