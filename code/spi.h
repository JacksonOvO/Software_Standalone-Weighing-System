#ifndef spi_h
#define spi_h
#include "stm32f10x.h"


#define GPIO_CS	 		GPIOB
#define GPIO_Pin_CS 	GPIO_Pin_6

/* Exported macro ------------------------------------------------------------*/
/* Select SPI FLASH: Chip Select pin low  */
#define SPI_FLASH_CS_LOW()       GPIO_ResetBits(GPIO_CS, GPIO_Pin_CS)
/* Deselect SPI FLASH: Chip Select pin high */
#define SPI_FLASH_CS_HIGH()      GPIO_SetBits(GPIO_CS, GPIO_Pin_CS)

void Init_SPI(void);
u8 SPI_FLASH_SendByte(u8 byte);
void SST_Init(void);

#endif
