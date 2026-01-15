#include <stdint.h>

//USART registers for Arduino Uno R3
#define UCSR0A (*((volatile uint8_t *)0xC0))
#define UCSR0B (*((volatile uint8_t *)0xC1))
#define UCSR0C (*((volatile uint8_t *)0xC2))
#define UBRR0H (*((volatile uint8_t *)0xC5))
#define UBRR0L (*((volatile uint8_t *)0xC4))
#define UDR0   (*((volatile uint8_t *)0xC6))

void uart_setup(void) {
  UBRR0H = 0x00;
  UBRR0L = 103; // 9600 baud @ 16 MHz

  UCSR0C = 0x06;  
  UCSR0B = 0x18;   //TX + RX enable
}

void uart_tx(uint8_t data) {
  while (!(UCSR0A & (1 << 5)));   
  UDR0 = data;
}

void setup(void) {
  uart_setup();
}

void loop(void) {
  uart_tx('L');
  for (volatile long i = 0; i < 50000; i++); //Delay
}
