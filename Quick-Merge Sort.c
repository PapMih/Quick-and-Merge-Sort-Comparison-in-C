/*
   Name: Michail Papageorgiou
   AM: 7110132300201
   Project 3
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the clear command based on the operating system
#ifdef _WIN32
    #define CLEAR_COMMAND "cls"    // Windows command to clear the screen
#else
    #define CLEAR_COMMAND "clear"  // Linux/Unix command to clear the screen
#endif



int main(void){

	FILE *fp; //Pointer to txt file	
	char choice = 'n';
	
	while (choice != 's') {
        // Display menu
        printf("\nPlease make a choice:\n\n");
        printf("- Type 'r' make a txt with 1000 random integers.\n");
		printf("- Type 'q' for quick sort.\n");
        printf("- Type 'm' for merge sort.\n");
        printf("- Type 's' to quit.\n");
        printf("\nNote: Invalid input will be ignored (previous action remains 'n').\n");
        printf("\nPrevious Action: %c\n", choice);

        if (choice != 's') {
            printf("New Action: ");
            fflush(stdin);  // Clear the input buffer
            choice = getchar();
            getchar();      // Discard the newline character

            system(CLEAR_COMMAND); // Clear the console

            // Handle user choice
            if (choice == 's') {
                printf("\nQUIT\n");
            } 
            else if (choice == 'r') {
                printf("\nNEW TXT FILE WITH 1000 RANDOM INTEGERS\n");
                if(!random(fp)){ //If random function returns 0 the programm stops
                	printf("Could not open the file");
                	return; 
				}
            } 
            else if (choice == 'q') {
                printf("\nQUICK SORT\n");
                int *buffer = (int*)malloc(1000 * sizeof(int));
				int i;
				fp = fopen("randoms.txt", "r");
				
				if(fp == NULL){
					printf("Failure in opening the random.txt file. \n");
				}
				
				for(i = 0 ; i < 1000 ; i++){
					fscanf(fp, "%d", &buffer[i]) ;
				}
			
				fclose(fp); 
				double start = clock();
				quickSort(buffer, 0, 999); // Call quicksort function
				double end = clock();
				printf("Quick Sort completed in %.4f seconds.\n", (end - start) / CLOCKS_PER_SEC);
				free(buffer);
            } 
            else if (choice == 'm') {
                printf("\nMERGE SORT\n");
                int *buffer = (int*)malloc(1000 * sizeof(int));
				int i;
				fp = fopen("randoms.txt", "r");
				
				if(fp == NULL){
					printf("Failure in opening the random.txt file. \n");
				}
				
				for(i = 0 ; i < 1000 ; i++){
					fscanf(fp, "%d", &buffer[i]) ;
				}
			
				fclose(fp); 
				double start = clock();
				mergeSort(buffer, 0, 999); // Call quicksort function
				double end = clock();
				printf("Merge Sort completed in %.4f seconds.\n", (end - start) / CLOCKS_PER_SEC);
				free(buffer);
            } else {
                choice = 'n'; // No valid action
                printf("\nInvalid choice.\n");
            }
        }
    }
    return 0;
}

int random(FILE *fp){
		
		fp = fopen("randoms.txt", "w"); //Open file
		if(fp == NULL)
		{
			return 0;
		}else{
			srand(time(NULL));	
			int randomNumber;
			int i;
			for (i = 0 ; i < 1000 ;i++){
				randomNumber = rand() % 1000000 + 1; //A random number between 1 and 1000000
				fprintf(fp,"%d \n", randomNumber );
			}
			fclose(fp); 
			return 1;
		}	
}

void quickSort(int *a, int p, int r) {
	int i;
	int q;
	if (p < r){
		q = partition(a, p, r);
		quickSort(a, p, q - 1);
		quickSort(a, q + 1, r);
	}
	
	FILE *fpQuick; //Pointer to txt file
	fpQuick = fopen("quicksort.txt", "w");	
	
	for (i = 0 ; i < 1000 ;i++){
		fprintf(fpQuick,"%d \n", *(a + i));
	}
	
	fclose(fpQuick);
}

int partition(int *a, int p, int r){
	int x = *(a + r);
	int i = p - 1;
	int j;
	int temp;
	for (j = p ; j <= r - 1 ; j++){
		if (*(a + j) <= x) {
			i = i + 1;
			temp = *(a + i);
			*(a + i) = *(a + j);
			*(a + j) = temp;
		}
	}
	temp = *(a + i + 1);
	*(a + i + 1) = *(a + r);
	*(a + r) = temp;
	
	
	return (i + 1);
}

void mergeSort(int *a, int p, int r) {
	int i;
	int q;
	if (p < r){
		q = ((p + r) / 2);
		mergeSort(a, p, q);
		mergeSort(a, q + 1, r);
		merge(a, p ,q, r);
	}
	
	FILE *fpMerge; //Pointer to txt file
	fpMerge = fopen("mergesort.txt", "w");	
	
	for (i = 0 ; i < 1000 ;i++){
		fprintf(fpMerge,"%d \n", *(a + i));
	}
	
	fclose(fpMerge);
}

void merge(int *a, int p, int q, int r){
	int n1 = q - p + 1;
	int n2 = r - q;
	
	int *le = (int*)malloc((n1 + 1) * sizeof(int));
	int *ri = (int*)malloc((n2 + 1) * sizeof(int));
	
	int i, j, k;
	
	for(i = 0 ; i < n1 ; i++){
		*(le + i) = *(a + p + i);
	}
	
	for(j = 0 ; j < n2 ; j++){
		*(ri + j) = *(a + q + 1 + j);
	}
	
	*(le + n1) = 100000000 ;// Bigger than the max of integers which can be 1000000
	*(ri + n2) = 100000000 ;// Bigger than the max of integers which can be 1000000

	i = 0;
	j = 0;
	
	for(k = p ; k <= r ; k++){
		if(*(le + i) <= *(ri + j)){
			*(a + k) = *(le + i);
			i = i + 1;
		}else if (*(a + k) = *(ri + j)){
			j = j + 1;
		}
	}
	
	free(le);
    free(ri);
}




