#include <stdint.h>

//USART registers for Arduino Uno R3
#define UCSR0A (*((volatile uint8_t *)0xC0))
#define UCSR0B (*((volatile uint8_t *)0xC1))
#define UCSR0C (*((volatile uint8_t *)0xC2))
#define UBRR0H (*((volatile uint8_t *)0xC5))
#define UBRR0L (*((volatile uint8_t *)0xC4))
#define UDR0   (*((volatile uint8_t *)0xC6))

//GPIO register for PORTB for the built-in LED
#define DDRB   (*((volatile uint8_t *)0x24))
#define PORTB  (*((volatile uint8_t *)0x25))

void uart_setup(void) {
  UBRR0H = 0x00;
  UBRR0L = 103;        // 9600 baud @ 16 MHz

  UCSR0C = 0x06;       
  UCSR0B = 0x18;       // RX + TX enable
}

uint8_t uart_rx(void) {
  while (!(UCSR0A & (1 << 7)));  
  return UDR0;
}

void setup(void) {
  uart_setup();
  DDRB |= (1 << 5);               
}

void loop(void) {
  uint8_t data = uart_rx();
   if (data == 'L') {
    PORTB |= (1 << 5);        // LED ON
    for (volatile long i = 0; i < 30000; i++);  // Delay
    PORTB &= ~(1 << 5);       // LED OFF
    for (volatile long i = 0; i < 30000; i++);  // Delay
  }
}
