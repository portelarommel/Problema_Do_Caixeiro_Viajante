#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h> 

#define ARQUIVO "grafos.csv"
#define MAX_LINHA 1024

void le_do_csv(int n, int grafo[n][n]);
void print_grafo(int n, int grafo[n][n]);

int main(int argc, char *argv[]) {

	if (argc != 2) return -1;

	int n = atoi(argv[1]) + 1;

	int grafo[n][n];

	le_do_csv(n, grafo);

    printf("Ola, mundo!\n");

	print_grafo(n, grafo);

    return 0;
}

// Inserção mais barata, retorna o caminho encontrado pela heurística
// São necessários no mínimo 3 nós
int* insercaoMaisBarata(int n, int grafo[n][n])
{

	if (n < 3) return 0; 

    int *vertices = (int *)calloc(n,sizeof(int));
    int *caminhoAtual = (int *)malloc((n+1)*sizeof(int));

	// Cria caminho aleatório com 3 vértices
    for (int i = 0; i < 3 && i < n; i++)
    {
        int aleatorio;
        do {

            aleatorio = rand() % n;

        } while (vertices[aleatorio]);
        vertices[aleatorio] = 1;
        caminhoAtual[i] = aleatorio;
    }

    int n_atual = 3;
 
	// Enquanto não tiver percorrido todos os vértices
    while (n_atual < n)
    {
        int minimoAumento = INT_MAX;
        int minimoAtual = 0;
        int candidatoVertice;
        int candidatoPos;


		// Cálculo da heurística da inserção mais barata
        for(int i = 0; i < n; i++)
        {
            if (vertices[i]) continue;
            
			for(int j = 0 ; j < n_atual - 1; j++)
			{
				int verticeAtual = caminhoAtual[j];
				int verticeProximo = caminhoAtual[j + 1];
				minimoAtual = grafo[verticeAtual][i] + grafo[i][verticeProximo] - grafo[verticeAtual][verticeProximo];

				if (minimoAumento > minimoAtual)
				{
					minimoAumento = minimoAtual;
					candidatoVertice = i;
					candidatoPos = j;
				}
			}        
        }

        vertices[candidatoVertice] = 1;

		// Insere o vértice escolhido no caminho
        for(int i = n_atual; i > candidatoPos + 1; i--)
        {
            caminhoAtual[i] = caminhoAtual[i - 1];
        }

        caminhoAtual[candidatoPos + 1] = candidatoVertice;
        n_atual++;
    }

    caminhoAtual[n_atual] = caminhoAtual[0];
    free(vertices);

    return caminhoAtual;
}

// Aplicação do algoritmo guloso vizinho mais próximo, retorna o caminho resultante do algoritmo
int* vizinhoMaisProximo(int n, int grafo[n][n])
{
    int *vertices = (int *)calloc(n,sizeof(int));
    int *caminhoAtual = (int *)malloc((n+1)*sizeof(int));

    int aleatorio = rand() % n;
    vertices[aleatorio] = 1;
    caminhoAtual[0] = aleatorio;
    int n_atual = 1;


    while(n_atual < n)
    {
        int minimoValor = INT_MAX;
        int verticeAtual = caminhoAtual[n_atual - 1];
        int candidatoVertice;

		// Busca pelo vértice não visitado com w de menor valor
        for(int i = 0;i < n; i++)
        {
            if(vertices[i]) continue;
            
			int minimoValorAtual = grafo[verticeAtual][i];

			if(minimoValor > minimoValorAtual)
			{
				candidatoVertice = i;
				minimoValor = minimoValorAtual;
			}

        }
		
        caminhoAtual[n_atual] = candidatoVertice;
        vertices[candidatoVertice] = 1;

        n_atual++;
    }

    caminhoAtual[n_atual] = caminhoAtual[0];

    free(vertices);

    return caminhoAtual;
}

void inverterTrecho(int *caminhoAtual, int inicio, int fim)
{
    while(inicio < fim)
    {
        int aux = caminhoAtual[inicio];
        caminhoAtual[inicio] = caminhoAtual[fim];
        caminhoAtual[fim] = aux;

        inicio++;
        fim--;
    }
}

int* doisOpt(int n, int grafo[n][n])
{
    int *caminhoAtual = vizinhoMaisProximo(n, grafo);

    bool melhorias; // Falso ao final significa que a rota já está otimizada.

    do {
        melhorias = false;
        for(int i = 0; i < n - 1 ; i++)
        {
			// Lógica de comparação entre pares de vértices
			// Compara W(A, B) + w(C, D) com W(A, C) + W(B, D)
            for(int j = i + 2; j < n; j++)
            {
                if (i == 0 && j == n - 1) continue;

                int arestaAtual1 = grafo[caminhoAtual[i]][caminhoAtual[i + 1]]; // A -> B
                int arestaAtual2 = grafo[caminhoAtual[j]][caminhoAtual[j + 1]]; // C -> D

                int arestaPossivel1 = grafo[caminhoAtual[i]][caminhoAtual[j]]; // A -> C
                int arestaPossivel2 = grafo[caminhoAtual[i + 1]][caminhoAtual[j + 1]]; // B -> D

                int diferencaCusto = arestaAtual1 + arestaAtual2 - (arestaPossivel1 + arestaPossivel2);

                if (diferencaCusto > 0)
                {
                    inverterTrecho(caminhoAtual, i + 1, j);
                    melhorias = true;
                }
            }
        }

    } while(melhorias);

    return caminhoAtual;
}

void le_do_csv(int n, int grafo[n][n]){
	
	FILE *arquivo = fopen(ARQUIVO, "r");
	if (arquivo == NULL) return;


	char linha[MAX_LINHA];
	int num_linha= 0;

	while(fgets(linha, sizeof(linha), arquivo) != NULL)
	{
		num_linha++;
		if (num_linha == 1) continue;

		if(num_linha - 2 == n) break;
			
		linha[strcspn(linha, "\r\n")] = '\0';

		char *LIXO = strtok(linha, ",");

		for(int i = 0; i < n; ++i)
		{
			char *aresta = strtok(NULL, ",");
			grafo[num_linha - 2][i] = atoi(aresta);
		}
	}

	fclose(arquivo);
}

void print_grafo(int n, int grafo[n][n]){
	for(int i = 0; i < n; ++i){
		for(int j = 0; j < n; ++j){
			printf("%d    ", grafo[i][j]);
		}
		printf("\n");
	}
	printf("\n");
}
