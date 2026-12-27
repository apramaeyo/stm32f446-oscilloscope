
#include <stdint.h>

#define BIT(n) (1u << (n))
#define REG(addr) (*(volatile uint32_t *)(uintptr_t)(addr))
#define AHB1ENR REG(0x40023830u)
#define MODER   REG(0x40020000u)
#define ODR     REG(0x40020014u)

static void board_init(void) {
    AHB1ENR |= BIT(0);
    (void)AHB1ENR;
    MODER &= ~(3u << 10);
    MODER |= BIT(10);
}
static void wait_loops(uint32_t n) {
    /* Rough delay only. Sample timing always comes from hardware timers. */
    for (volatile uint32_t i = 0; i < n; ++i) {}
}
int main(void) {
    board_init();
    for (;;) {
    	ODR ^= BIT(5);
    	wait_loops(700000);
    }
}
