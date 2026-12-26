#include <stdint.h>
void delay(int ms);
//Implementing a simple LED blinking logic using bare metal C

//Defining Register Clock for GPIOA
#define RCC_ADDR 0x40023800U
#define RCC_AHB1_OFF 0x30U
#define RCC_AHB1_ENR *((volatile uint32_t *)(0x40023800U + 0x30U))

//Defining Mode Register for GPIOA
#define GPIOA_ADDR 0x40020000U
#define GPIOA_MODE_OFF 0x00U
#define GPIOA_MODE_OUTR *((volatile uint32_t *)(0x40020000U + 0x00U))

//defining PA5 toggle mode
#define GPIOA_ODR_OFF 0x14U
#define GPIOA_ODR_EN *((volatile uint32_t *)(0x40020000U + 0x14U))


int main(void)
{
	//Enabling Clock
	RCC_AHB1_ENR |= (1 << 0);

	//Enabling General Purpose Output Mode for GPIOA
	GPIOA_MODE_OUTR &= ~(0b11 << (5 * 2));
	GPIOA_MODE_OUTR |= (0b01 << (5 * 2));


	//Toggling PA5 - LED2
	while(1)
	{
		GPIOA_ODR_EN |= (1U << 5);
		delay(500000);
		GPIOA_ODR_EN &= ~(1U << 5);
		delay(500000);
		GPIOA_ODR_EN |= (1U << 5);
		delay(500000);
		GPIOA_ODR_EN &= ~(1U << 5);
		delay(500000);
	}

}

void delay(int ms)
{
	volatile int i = 0;
	while(i < ms){
		i++;
	}
}
