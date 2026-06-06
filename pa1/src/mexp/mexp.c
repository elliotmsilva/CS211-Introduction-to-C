#include <stdlib.h>
#include <stdio.h>

int **createMatrix(int k){
	int **matrix;
	matrix = (int **)malloc(k * sizeof(int *));	
	for(int i = 0; i<k; i++){
		matrix[i] = (int *)malloc(k * sizeof(int));
	}
	return matrix;
}

void freeMatrix(int **matrix, int k){

	for(int i = 0; i<k; i++){
		free(matrix[i]);
	}
	free(matrix);
	return;
}

//copy matrix One into matrix Two
void matrixCopy(int **matrixOne, int **matrixTwo, int k){

	for(int i=0; i<k; i++){
		for(int j=0; j<k; j++){
			matrixOne[i][j] = matrixTwo[i][j];
		}
	}
	return;

}

//multiply the matrix by itself and store in result
void matrixMultiplication(int **matrixOne, int **matrixTwo, int **result, int k){

	for(int a=0; a<k; a++){
		for(int b=0; b<k; b++) {
			result[a][b] = 0;
			for(int c=0; c<k; c++) {
				result[a][b] += matrixOne[a][c] * matrixTwo[c][b];
			}
		}
	}
	return;

}

//mutiply the matrix by itself n-1 times
void matrixExponentiation(int **matrix, int **result, int k, int n){

	//base case, n=0, identity matrix
	if(n == 0){
		for (int i=0; i<k; i++){
			for(int j=0; j<k; j++){
				if(i==j){
					result[i][j] = 1;
				} else {
					result[i][j] = 0;
				}
			}
		}
		return;
	}

	//base case, n=1, leave matrix alone
	if(n == 1){
		return;
	}

	//general case, compute exponentiation
	int **matrixOne = createMatrix(k);	
	while( n > 1 ){
		matrixCopy(matrixOne, result, k);
		matrixMultiplication(matrixOne, matrix, result, k);
		n--;
	}
	freeMatrix(matrixOne, k);

}

int main(int argc, char **argv){

	//k = size of matrix, n = exponent to raise by
	unsigned int k, n;
	int f;

	FILE *file = fopen(argv[1], "r");
	if (file==NULL) exit(1);

	f = fscanf(file, "%u", &k);
	if (f!=1) exit(1);

	//create matrix and resulting matrix
	int **matrix = createMatrix(k);
	int **result = createMatrix(k);

	//put file integers into the matrix
	for(int i = 0; i<k; i++){
		for(int j = 0; j<k; j++){
			f = fscanf(file, "%d", &matrix[i][j]);
			result[i][j] = matrix[i][j];
			if (f!=1) exit(1);
		}
	}

	//read exponent
	f = fscanf(file, "%u", &n);
	if (f!=1) exit(1);

	//compute
	matrixExponentiation(matrix, result, k, n);

	//print out the resulting matrix
	for(int i = 0; i<k; i++){
		for(int j = 0; j<k; j++){
			if(j == k-1){
				printf("%d", result[i][j]);
			} else {
				printf("%d ", result[i][j]);
			}
		}
		putchar('\n');
	}

	//free matrix, close file, end program
	freeMatrix(matrix, k);
	freeMatrix(result, k);
	fclose(file);
	return EXIT_SUCCESS;
}
