#ifndef __UART_H
#define __UART_H

void uart_Init(void);
// ·¢ËÍÒ»¸ö×Ö·û
void uart_SendByte(uint8_t ch);
void uart_SendString(char *str,uint16_t lenth);

#endif
