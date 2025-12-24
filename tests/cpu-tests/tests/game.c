#include <trap.h>
#include <stdint.h>
#define MEM_START (0x80000000)
#define MEM_SIZE (1024 * 1024)
#define MEM_END  (MEM_START + MEM_SIZE)
#define VGA_START (0x20000000)
#define VGA_END  (0x20040000)
#define VGA_SIZE (VGA_END - VGA_START)
#define KBD_START (0x10000000)
#define KBD_SIZE (8)
#define KBD_END  (KBD_START + KBD_SIZE)

typedef struct {
  uint8_t r;
  uint8_t g;
  uint8_t b;
  uint8_t a;
} Color;

#define KEY_W (87)
#define KEY_Q (81)

int main() {
  // uint8_t* mem = (uint8_t*)MEM_START;
  volatile Color* vga = (Color*)VGA_START;
  uint8_t is_running = 0;

  Color pixel;
  pixel = (Color){255, 0, 255, 255};
  while (is_running) {
    uint32_t w = 256;
    uint32_t h = 256;
    for (uint32_t y = 0; y < h && is_running; y++) {
      for (uint32_t x = 0; x < w && is_running; x++) {
        vga[h*y + x] = pixel;
      }
    }
  }
  return 0;
}
