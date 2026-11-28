#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>


int main() {

    printf("Ola, mundo!\n");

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
