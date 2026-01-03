#include <am.h>
#include "trap.h"
#include <klib-macros.h>

unsigned int read_mvendorid() {
  unsigned int mvendorid;
  __asm__ volatile ("csrr %0, mvendorid" : "=r"(mvendorid));
  return mvendorid;
}

int main(const char *args) {
  const char *fmt = "RV32E designed by ";
  unsigned int mvendorid = read_mvendorid();
  char ch0 = (mvendorid >>  0) & 0xff;
  char ch1 = (mvendorid >>  8) & 0xff;
  char ch2 = (mvendorid >> 16) & 0xff;
  char ch3 = (mvendorid >> 24) & 0xff;

  putstr(fmt);
  putch(ch0);
  putch(ch1);
  putch(ch2);
  putch(ch3);
  putch('\n');
  check(ch0 == 'b');
  check(ch1 == 'e');
  check(ch2 == 'k');
  check(ch3 == 'a');
  return 0;
}
