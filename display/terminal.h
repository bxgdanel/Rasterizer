#pragma once
#include "generic.h"

class TerminalDisplay : public GenericDisplay {
  char characters[15] = " .,-~:;=oO#$%@";

  void setCursorPosition(int x, int y);

public:
  int char_len = 15;
  TerminalDisplay(int _Width, int _Height) : GenericDisplay(_Width, _Height) {}
  void display();
};
