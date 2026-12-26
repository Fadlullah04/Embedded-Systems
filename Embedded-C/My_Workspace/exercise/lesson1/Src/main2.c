#include <string.h>
#include <stdint.h>

//String literal - Constant data; stored in the flash memory(ROM)
const char *pMessage = "Hi there, Good Morning!";

//Another constant data here
const int number = 350;

//Not constant, stored in the SRAM
char myData[50];

int main(void){
	for(uint32_t i = 0; i < strlen(pMessage); i++){
		myData[i] = *(pMessage+i);
	}
	for(;;);
}

