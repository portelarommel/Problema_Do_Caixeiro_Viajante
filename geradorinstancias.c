#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SEED 67 
#define BOUND 100

void gerador_instancias(int n, int **grafo);
void armazenador_em_csv(int n, int **grafo);


// Tamanho do Grafo a ser criado deverá ser passado via terminal 
// O Tamanho minímo aceitado pelo programa é 4

int main(int argc, char *argv[]){

	if(argc != 2) return -1;

	int n = atoi(argv[1]);

	if (n < 4) return -1;
    int **grafo = malloc(n * sizeof(int *));

		for (int i = 0; i < n; ++i){
			grafo[i] = malloc(n * sizeof(int));
		}

	for(int i = 0; i < n; ++i)
		for(int j = 0; j < n; ++j)
			grafo[i][j] = 0;

	gerador_instancias(n, grafo);

	armazenador_em_csv(n, grafo);
   
    for(int i = 0; i < n; ++i)
			free(grafo[i]);
		free(grafo);

	return 0;
}


// Preenche o grafo com números de 0 a 999
void gerador_instancias(int n, int **grafo)
{
	srand(SEED);

	for(int i = 0; i < n; ++i)
	{
		for(int j = i; j < n; ++j)
		{
			if (j < i) break;

			int bound = 1000;

			int xa = rand() % BOUND;
			int xb = rand() % BOUND;
			int ya = rand() % BOUND;
			int yb = rand() % BOUND;
			
			grafo[i][j] = sqrt(pow((xa - xb), 2) + pow((ya - yb), 2));

		}
	}

}

// Armazena o grafo criado em um csv

void armazenador_em_csv(int n, int **grafo)
{
	if (n < 2) return; 

	FILE *arquivo = fopen("grafos.csv", "w");
	if (arquivo == NULL) return;

	fprintf(arquivo, "-,");

	for(int i = 0; i < n + 1; ++i){
		fprintf(arquivo, "%d", i);
		if (i == n) break;
		fprintf(arquivo, ",");
	}

	fprintf(arquivo, "\n");


	for(int i = 0; i < n; ++i){
		fprintf(arquivo, "%d,", i);
		for(int j = 0; j < n; ++j){
			
			if (j == i) fprintf(arquivo, "0, %d", grafo[i][j]);
			else fprintf(arquivo, "%d", grafo[i][j]);

			if (j == n - 1) break;
			fprintf(arquivo, ",");
		}
		fprintf(arquivo, "\n");
	}

	fprintf(arquivo, "%d,", n);
	for(int i = 0; i < n + 1; ++i){
		fprintf(arquivo, "0");
		if (i == n) break;
		fprintf(arquivo, ",");
	}

	fprintf(arquivo, "\n");

	fclose(arquivo);
}
