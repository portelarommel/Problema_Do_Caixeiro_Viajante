#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SEED 67 
#define BOUND 10000
#define TAM_GRAFO 10500

void gerador_instancias(int n, int **grafo);
void armazenador_em_csv(int n, int **grafo);


// Tamanho do Grafo a ser criado deverá ser passado via terminal 
// O Tamanho minímo aceitado pelo programa é 4

int main(int argc, char *argv[]){

	if(argc > 2) return -1;

	int n;

	if (argc == 2)
		n = atoi(argv[1]);
	else n = TAM_GRAFO;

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


// Preenche o grafo com números de 0 a N
void gerador_instancias(int n, int **grafo)
{
	srand(SEED);

	int *x = malloc(n * sizeof(int));
	int *y = malloc(n * sizeof(int));

	// Uma coordenada por vértice
	for (int i = 0; i < n; ++i)
	{
		x[i] = rand() % BOUND;
		y[i] = rand() % BOUND;
	}

	for (int i = 0; i < n; ++i)
	{
		grafo[i][i] = 0;

		for (int j = i + 1; j < n; ++j)
		{
			double dx = x[i] - x[j];
			double dy = y[i] - y[j];

			grafo[i][j] = (int)lround(sqrt(dx * dx + dy * dy));
			grafo[j][i] = grafo[i][j];
		}
	}

	free(x);
	free(y);
}

// Armazena o grafo criado em um csv

void armazenador_em_csv(int n, int **grafo)
{
	if (n < 2) return; 

	FILE *arquivo = fopen("grafos.csv", "w");
	if (arquivo == NULL) return;

	fprintf(arquivo, "-,");

	for(int i = 0; i < n; ++i){
		fprintf(arquivo, "%d", i);
		if (i == n) break;
		fprintf(arquivo, ",");
	}

	fprintf(arquivo, "\n");


	for(int i = 0; i < n; ++i){
		fprintf(arquivo, "%d,", i);
		for(int j = 0; j < n; ++j){
			
			fprintf(arquivo, "%d", grafo[i][j]);

			if (j == n - 1) break;
			fprintf(arquivo, ",");
		}
		fprintf(arquivo, "\n");
	}

	fclose(arquivo);
}
