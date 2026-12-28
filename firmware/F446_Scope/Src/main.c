
#include <stdint.h>

#define BIT(n) (1u << (n))
#define REG(addr) (*(volatile uint32_t *)(uintptr_t)(addr))
#define USART2_BASE 0x40004400u
#define AHB1ENR REG(0x40023830u)
#define APB1ENR REG(0x40023840u)
#define MODER   REG(0x40020000u)
#define ODR     REG(0x40020014u)
#define AFRL    REG(0x40020020u)
#define UART_SR  REG(USART2_BASE + 0x00u)
#define UART_DR  REG(USART2_BASE + 0x04u)
#define UART_BRR REG(USART2_BASE + 0x08u)
#define UART_CR1 REG(USART2_BASE + 0x0Cu)

static void board_init(void) {
    AHB1ENR |= BIT(0); /* GPIOA */
    (void)AHB1ENR;
    APB1ENR |= BIT(17); /* UART2 */
    (void)APB1ENR;
    /* PA2/3 AF (10), PA5 output (01). */
    MODER = (MODER & ~((15u<<4)|(3u<<10))) | (2u<<4) | (2u<<6) | (1u<<10);
    AFRL = (AFRL & ~(0xFFu<<8)) | (0x77u<<8); /* AF7 for TX/RX */
    UART_BRR = 139u; /* round(16,000,000 / 115,200) at oversampling by 16 */
    UART_CR1 = BIT(13) | BIT(3) | BIT(2); /* enable, TX, RX */
}
static void put_byte(uint8_t b) {
	while((UART_SR & BIT(7))==0){
		//WAIT TILL TXE BUSY
	}
	UART_DR=b;
}
static void text_out(const char *p)
{
    while (*p != '\0')
    {
        put_byte((uint8_t)*p);

        p++;
    }
}

static void wait_loops(uint32_t n) {
    /* Rough delay only. Sample timing always comes from hardware timers. */
    for (volatile uint32_t i = 0; i < n; ++i) {}
}
int main(void) {
    board_init();
    for (;;) {
        ODR ^= BIT(5);
        text_out("F446 ready\r\n");
        wait_loops(700000);
    }
}
