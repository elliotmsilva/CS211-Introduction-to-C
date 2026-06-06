#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//create node struct
typedef struct Node {
	int data;
	struct Node* next;

} Node;

//global variable
//create ptr to front of linked list
Node *front = NULL;
int length = 0;

Node* createNode(int value){
	Node* newNode = (Node *)malloc(sizeof(Node));
	newNode->data = value;
	newNode->next = NULL;
	return newNode;
}

//insert function
void insert(int value){

	//if front is null, make node
	if(front==NULL){
		front = createNode(value);
		length++;
		return;
	}

	//otherwise, traverse list and see if value is there
	Node *ptr = front;
	while(ptr!=NULL){
		if(ptr->data == value){
			return;
		}
		ptr = ptr->next;
	}

	//value not there, create new node and add in ascending order
	Node *newNode = createNode(value);
	ptr = front;

	//front is larger than value to be added
	if(front->data > value) {
		newNode->next = front;
		front = newNode;
		length++;
		return;
	}

	//find where to add the node
	while(ptr->next!=NULL && ptr->next->data < value){
		ptr = ptr->next;
	}
	//while loop ends in correct spot to put node, add into list
	newNode->next = ptr->next;
	ptr->next = newNode;
	length++;
	return;

}

//delete function
void delete(int value){

	//list is empty, return
	if(front==NULL) return;

	//traverse list for value to delete
	Node *ptr = front;
	Node *prev = NULL;
	while(ptr!=NULL){
		
		if(ptr->data == value){
			
			//deleting front
			if(ptr==front) {
				front = ptr->next;
				free(ptr);

			//deleting end or middle
			} else {
				prev->next = ptr->next;
				free(ptr);
			}
			length--;
			return;
		}

		prev = ptr;
		ptr = ptr->next;
	}	
}

//print out list and length of it
void printLL(){

	printf("%d :", length);

	Node *ptr = front;
	while (ptr!=NULL){
		printf(" %d", ptr->data);
		ptr = ptr->next;
	}

	printf("\n");
	return;

}

//function to free up the list when done
void freeLL(){

	Node *ptr = front;
	while (ptr!=NULL){
		Node *temp = ptr;
		ptr = ptr->next;
		free(temp);

	}
	free(ptr);
	return;

}

//
// main function
//
int main(int argc, char *argv[]){

	char prompt[100];
	int value;
	int f;

	while(scanf("%s", prompt) != EOF){

		if(strcmp(prompt, "i")==0 || strcmp(prompt, "d")==0){
			f = scanf("%d", &value);
			if(f!=1) exit(EXIT_FAILURE);
		}


		if(strcmp(prompt, "i") == 0){
			insert(value);
			printLL();
		} else if (strcmp(prompt, "d")  == 0) {
			delete(value);
			printLL();
		}
	
	}

	if(front!=NULL)	freeLL();
	return EXIT_SUCCESS;

}









