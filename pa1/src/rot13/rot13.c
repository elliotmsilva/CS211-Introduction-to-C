#include <stdio.h>
#include <ctype.h>


void rot13(char *string){

	char chara = *string;

	while (chara != '\0'){
		
		if(isalpha(chara)){
			
			/*check where in the alphabet we are, remember using ascii*/
			if (tolower(chara) >= 'a' && tolower(chara) <= 'm'){
				putchar(chara+13);
					
			} else if (tolower(chara) >= 'n' && tolower(chara) <= 'z'){
				putchar(chara-13);

			}

		} else {
			/*character is not a letter, so print it*/
			putchar(chara);
		}

	/*iterate through string array*/
	string++;
	chara = *string;

	}

	putchar('\n');

}



int main(int argc, char *argv[]){

	/*not enough arguments, since argv[0] is program name, and argv[1] is the input*/
	if (argc!=2) {
		return 1;
	}
	
	/*run the program and exit*/
	rot13(argv[1]);
	return 0;

}
