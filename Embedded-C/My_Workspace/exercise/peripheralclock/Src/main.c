#include <stdio.h>
void char_to_bin(void);

void char_to_bin(void){

	char letter;
	letter = 'A';

	printf("The number %c is %i in binary", letter, letter);

}

int main(void){
	char_to_bin();
}
