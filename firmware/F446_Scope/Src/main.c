#include <stdint.h>

#define DC_CODE 2048u
#define BIT(n) (1u << (n))
#define REG(addr) (*(volatile uint32_t *)(uintptr_t)(addr))
#define AHB1ENR REG(0x40023830u)
#define APB1ENR REG(0x40023840u)
#define APB2ENR REG(0x40023844u)
#define MODER   REG(0x40020000u)
#define AFRL    REG(0x40020020u)
#define UART_SR REG(0x40004400u)
#define UART_DR REG(0x40004404u)
#define UART_BRR REG(0x40004408u)
#define UART_CR1 REG(0x4000440Cu)
#define DAC_CR  REG(0x40007400u)
#define DAC_DHR REG(0x40007408u)  /* DHR12R1 */
#define ADC_SR  REG(0x40012000u)
#define ADC_CR2 REG(0x40012008u)
#define ADC_SMPR2 REG(0x40012010u)
#define ADC_DR  REG(0x4001204Cu)

static void board_init(void) {
    AHB1ENR |= BIT(0); /* GPIOA */
    (void)AHB1ENR;
    APB1ENR |= BIT(17) | BIT(29); /* UART2 and DAC */
    (void)APB1ENR;
    APB2ENR |= BIT(8); /* ADC1 */
    (void)APB2ENR;
    /* PA0/4 analog (11), PA2/3 AF (10), PA5 output (01); preserve debug pins. */
    MODER = (MODER & ~0xFF3u) | 3u | (2u<<4) | (2u<<6) | (3u<<8) | (1u<<10);
    AFRL = (AFRL & ~(0xFFu<<8)) | (0x77u<<8); /* AF7 for TX/RX */
    UART_BRR = 139u; /* round(16,000,000 / 115,200) at oversampling by 16 */
    UART_CR1 = BIT(13) | BIT(3) | BIT(2); /* enable, TX, RX */
}
static void put_byte(uint8_t b) {
    while (!(UART_SR & BIT(7))) {} /* TX register empty */
    UART_DR = b;
}
static void text_out(const char *p) {
    while (*p) put_byte((uint8_t)*p++);
}
static void number(uint32_t v) {
    char digits[10];
    unsigned i = 0;
    do { digits[i++] = (char)('0' + v%10u); v /= 10u; } while (v);
    while (i) put_byte((uint8_t)digits[--i]);
}
static void wait_loops(uint32_t n) {
    /* Rough delay only. Sample timing always comes from hardware timers. */
    for (volatile uint32_t i = 0; i < n; ++i) {}
}
static uint16_t read_once(void) {
    // Start ADC conversion
	ADC_CR2|=BIT(30);
    // Wait for conversion to finish

	while(ADC_SR & BIT(1)==0u){
		//wait
	}
    // Return ADC result

	return (uint16_t)ADC_DR;

}

static uint16_t mean32(void)
{
    uint32_t sum = 0;

    for (unsigned i = 0; i < 32; i++)
    {
        sum += read_once();
    }

    return (uint16_t)((sum + 16u) / 32u);
}

int main(void) {
    board_init();
    ADC_SMPR2 = 2u; /* sample 28 cycles, convert 12, ADC clock 8 MHz */
    DAC_CR = 1u;
    DAC_DHR = DC_CODE;
    ADC_CR2 = 1u;
    wait_loops(1000);
    for (;;) {
        uint16_t raw = mean32();
        text_out("raw="); number(raw);
        text_out(" mV="); number((raw*3300u+2047u)/4095u);
        text_out("\r\n");
        wait_loops(300000);
    }
}
