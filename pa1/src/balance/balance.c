#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXSIZE 1000

//struct implementation of a stack object
typedef struct {
	int top;
	char charArray[MAXSIZE];
} StackObject;

//initialize a stack
void createStack(StackObject *stack){
	stack->top = -1;
}

//check if the stack is empty or full
int isEmpty(StackObject *stack){
	if(stack->top == -1) {return 1;}
	else {return 0;}
}

int isFull(StackObject *stack){
	if(stack->top == MAXSIZE-1) {return 1;}
	else {return 0;}
}

//push item onto the stack
void push(StackObject *stack, char character){
	
	//stack is full, overflow so exit
	if(isFull(stack)){
		exit(EXIT_FAILURE);
	}
	//stack is not full, increment top and make new top the added character
	else {
		stack->top++;
		stack->charArray[stack->top] = character;
	}
}

//remove items off the stack
char pop(StackObject *stack){

	//stack is empty, error and exit
	if(isEmpty(stack)){
		exit(EXIT_FAILURE);
	}

	//stack isnt empty, decrement top
	int oldTop = stack->top;
	stack->top--;
	return stack->charArray[oldTop];

}

//
// actual functions to check the balance
//
int checkDelimiter(char dopen, char dclose){
	
	if(dopen == '(' && dclose == ')') {return 1;}
	else if(dopen == '[' && dclose == ']') {return 1;}
	else if(dopen == '{' && dclose == '}') {return 1;}
	else {return 0;}
}
void printRemaining(StackObject *stack){
	
	printf("open: ");
	
	//begin at the top of the stack, and pull each item and reverse it to get the necessary delimiters
	for(int i=stack->top; i>=0; i--){
		char dopen = stack->charArray[i];
		char dclose;

		if(dopen == '('){
			dclose = ')';
		}
		if(dopen == '['){
			dclose = ']';
		}
		if(dopen == '{'){
			dclose = '}';
		}
		printf("%c", dclose);
	}
	printf("\n");
}

void checkBalance(char *string){
				
	//create the stack	
	StackObject stack;
	createStack(&stack);

	//iterate over the string from command line until null terminator
	for(int i=0; string[i]!='\0'; i++){

		char currentChar = string[i];

		if(string[i] == '(' || string[i] == '[' || string[i] == '{'){
			push(&stack, currentChar);

		} else if (string[i] == ')' || string[i] == ']' || string[i] == '}'){
		
			//check whether or not stack is empty
			//if it is empty, print the index and unexpected closer
			if(isEmpty(&stack)){
				printf("%d: %c\n", i, currentChar);
				exit(EXIT_FAILURE);
			}

			//check whether item we popped has matching delimiter
			char topChar = pop(&stack);
			if(!checkDelimiter(topChar, currentChar)){
				printf("%d: %c\n", i, currentChar);
				exit(EXIT_FAILURE);
			
			}				
		}
	}

	//got through entire input but stack is not empty, print necessary delimiters and error
	if(!isEmpty(&stack)){
		printRemaining(&stack);
		exit(EXIT_FAILURE);
	}

}

//
// main func
//
int main(int argc, char *argv[]){

	if(argc!=2) {
		return 1;
	}

	checkBalance(argv[1]);
	
	//no errors were found when balance checking, so return successful
	return EXIT_SUCCESS;

}
