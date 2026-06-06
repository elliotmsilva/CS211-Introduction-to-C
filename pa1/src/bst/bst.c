#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//node struct containing data, left and right children
typedef struct Node {
	int data;
	struct Node *left;
	struct Node *right;

} Node;

//initialize root as null
Node *root = NULL;

void insertNode(int data) {

	//tree is empty, add root
	if(root==NULL){
		root = malloc(sizeof(Node));
		root->data = data;
		root->left = NULL;
		root->right = NULL;
		puts("inserted");
		return;

	//duplicate root, leave
	} else if (root->data == data) {
		puts("not inserted");
		return;
	}

	//traverse tree and find where to insert
	Node *ptr = root;
	Node *prev = NULL;
	while (ptr != NULL){
		if(ptr->data == data){
			puts("not inserted");
			return;

		//go to left child bc value to add is smaller
		} else if (ptr->data > data){
			prev = ptr;
			ptr =  ptr->left;

		//go to right child bc value to add is bigger
		} else if (ptr->data < data){
			prev = ptr;
			ptr = ptr->right;

		}
	}

	//ptr is out of the tree, prev is ready to get child node added
	//check whether to add left or right
	Node *newNode = (Node *)malloc(sizeof(Node));
	newNode->data = data;
	newNode->left = NULL;
	newNode->right = NULL;
	if (prev->data > data) {
		prev->left = newNode;
		puts("inserted");
		return;
	} else if (prev->data < data){
		prev->right = newNode;
		puts("inserted");
		return;
	}

}

//helper method for hibbardDeletion
Node* findMax(Node *node){

	while(node->right !=NULL){
		node = node->right;
	}
	return node;
		
}

Node* hibbardDeletion(Node *node, int data){

	//tree is empty, nothing to delete
	if(node==NULL){
		puts("absent");
		return NULL;
	}

	//tree is not empty, find node to delete
	if (data < node->data){
		node->left = hibbardDeletion(node->left, data);
	} else if (data > node->data){
		node->right = hibbardDeletion(node->right, data);

	//found node to delete, check children
	} else {
	
		//case 1; no children
		if (node->right==NULL && node->left==NULL){
			free(node);
			puts("deleted");
			return NULL;
		

		//case 2; one child
		} else if ((node->right == NULL) || (node->left == NULL)){
			Node *temp;
			if (node->right !=  NULL){
				temp = node->right;
			} else if ((node->left != NULL)) {
				temp = node->left;
			}
			puts("deleted");
			free(node);
			return temp;

		//case 3; two children
		} else {
			//find successor
			Node *successor = findMax(node->left);
			node->data = successor->data;
			node->left = hibbardDeletion(node->left, successor->data);
		}

	}
	return node;
}

void  searchNode(int data){

	//tree is empty, report absent
	if(root==NULL){
		puts("absent");
		return;
	}	

	//traverse the tree 
	Node *ptr = root;
	while (ptr!=NULL){

		//ptr landed on the value to find
		if(ptr->data == data){
			puts("present");
			return;

		//go to left child bc value to find is smaller
		} else if (ptr->data > data){
			ptr =  ptr->left;

		//go to right child bc value to find is bigger
		} else if (ptr->data < data){
			ptr = ptr->right;

		}
	}

	//traversed tree and didnt find value, so return absent
	puts("absent");
	return;

}

void printBST(Node *root){

	//tree empty, print newline in main()
	if(root==NULL){
		return;
	}

	//tree is not empty, recursively print each subtree
	printf("(");

	//go through left subtree first
	printBST(root->left);
	printf("%d", root->data);

	//then traverse right subtree
	printBST(root->right);
	printf(")");

}

void freeBST(Node *node){

	//nothing to free
	if (node==NULL) return;

	//recursively free tree in postOrder to free root last
	freeBST(node->left);
	freeBST(node->right);
	free(node);
}

//
// main function
//
int main(int argc, char *argv[]){

	char prompt[100];
	int data, f;

	//read from standard input
	while(scanf("%s", prompt) != EOF){

		if(strcmp(prompt, "p") == 0){
			if (root!=NULL) printBST(root);
			printf("\n");
			//dont let scanf for data, go to next while iteration
			continue;
		} 

		f = scanf("%d", &data);
		if (f!=1) exit(1);

		if(strcmp(prompt, "i") == 0){
			insertNode(data);
		}

		if(strcmp(prompt, "s") == 0){
			searchNode(data);
		}

		if(strcmp(prompt, "d") == 0){
			root = hibbardDeletion(root, data);
		}
		
	}

	//command line is done input, free tree and exit
	if(root!=NULL) freeBST(root);
	return EXIT_SUCCESS;
}













