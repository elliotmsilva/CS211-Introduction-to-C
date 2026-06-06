#include <stdio.h>
#include <ctype.h>
#include <string.h>

int palindromeCheck(char *string){

	/*if the string is empty, return true*/
	if (strlen(string)==0){
		return 1;
	}

	char *leftPtr = string;
	char *rightPtr = string + (strlen(string)-1);

	while (leftPtr < rightPtr){

		/*skip any non-alphabet characters*/
		while(!isalpha(*leftPtr) && leftPtr<rightPtr) {
			leftPtr++;
		}
		while(!isalpha(*rightPtr) && leftPtr<rightPtr){
			rightPtr--;
		}


		/*examine alphabet chara from the string and compare*/
		if(tolower(*leftPtr) != tolower(*rightPtr)){
			return 0;
		}

		leftPtr++;
		rightPtr--;

	}

	/*is a palindrome*/
	return 1;

}

int main(int argc, char *argv[]){

	if (argc!=2) {
		return 1;
	}

	if(palindromeCheck(argv[1])){
		puts("yes");
	} else {
		puts("no");
	}

	return 0;
}
