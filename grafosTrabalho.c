#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h> 
#include <time.h>
#include <omp.h>

#define SEED 67
#define RESULTADOS      "resultados.csv"
#define ARQUIVO         "grafos.csv"
#define MAX_LINHA       100000

#define MAX_VERTICES    10000
#define MAX_ITERACOES   4

void le_do_csv(int n, int **grafo);
void print_grafo(int n, int **grafo);
int *insercaoMaisBarata(int n, int **grafo, int *custo,unsigned int *seed);
int *vizinhoMaisProximo(int n, int **grafo, int *custo,unsigned int *seed);
int *doisOpt(int n, int **grafo, int *custo,unsigned int *seed);

// Serão passados dois parâmetros via terminal
// O primeiro, q, é a quantidade de vezes que os três algoritmos serão rodados
// A segunda, opcional, w, é o tamanho do grafo de grafos.csv

int main(int argc, char *argv[]) {
	
	if (argc > 3) return -1;

	int w;
	int q;
	if (argc == 3)
	{
		w = atoi(argv[1]) + 1;
		q = atoi(argv[2]);
	}
	else {
		q = MAX_ITERACOES;
		w = MAX_VERTICES;
	}
	

	FILE*arquivo = fopen(RESULTADOS, "a");

	fprintf(arquivo, "algoritmo,");

	for(int i = 0; i < q; ++i)
		fprintf(arquivo, "tempo %d, custo %d,", i + 1, i + 1);

	fprintf(arquivo, "media tempo, media custo\n");

	for(int n = 0; n < w;){

		int custo1[q];
		int custo2[q];
		int custo3[q];

		if (n < 1000) n += 10;
		else if (n < 6000) n += 250;
		else n += 1000;

		fprintf(arquivo, "Quantidade de Vertices: %d\n", n);

		int **grafo = malloc(n * sizeof(int *));

		for (int i = 0; i < n; ++i){
			grafo[i] = malloc(n * sizeof(int));
		}

		le_do_csv(n, grafo);

		double t_segs_1[q];
		double t_segs_2[q];
		double t_segs_3[q];
	    #pragma omp parallel for num_threads(6) schedule(static)
		for(int i = 0; i < q; ++i){
            unsigned int s1 = SEED + i;
	        unsigned int s2 = SEED + i;
	        unsigned int s3 = SEED + i;

			struct timespec inicio, fim;
			clock_gettime(CLOCK_MONOTONIC, &inicio);
			int *caminho1 = insercaoMaisBarata(n, grafo, &custo1[i],&s1);
			clock_gettime(CLOCK_MONOTONIC, &fim);
			t_segs_1[i] = (fim.tv_sec - inicio.tv_sec) + (fim.tv_nsec - inicio.tv_nsec) / 1e9;
			free(caminho1);

			struct timespec inicio2, fim2;
			clock_gettime(CLOCK_MONOTONIC, &inicio2);
			int *caminho2 = vizinhoMaisProximo(n, grafo, &custo2[i],&s2);
			clock_gettime(CLOCK_MONOTONIC, &fim2);
			t_segs_2[i] = (fim2.tv_sec - inicio2.tv_sec) + (fim2.tv_nsec - inicio2.tv_nsec) / 1e9;
			free(caminho2);

			struct timespec inicio3, fim3;
			clock_gettime(CLOCK_MONOTONIC, &inicio3);
			int *caminho3 = doisOpt(n, grafo, &custo3[i],&s3);
			clock_gettime(CLOCK_MONOTONIC, &fim3);
			t_segs_3[i] = (fim3.tv_sec - inicio3.tv_sec) + (fim3.tv_nsec - inicio3.tv_nsec) / 1e9;
			free(caminho3);
		}

		double t_sum = 0;
		float c_sum = 0;

		fprintf(arquivo, "insercao mais barata,");

		for(int i = 0; i < q; ++i)
		{
			fprintf(arquivo, "%lf, %d,", t_segs_1[i], custo1[i]);
			t_sum += t_segs_1[i];
			c_sum += custo1[i];
		}

		fprintf(arquivo, "%lf, %.2f\n", t_sum/q, c_sum/q);


		t_sum = 0;
		c_sum = 0;

		fprintf(arquivo, "vizinho mais proximo,");
		
		for(int i = 0; i < q; ++i)
		{
			fprintf(arquivo, "%lf, %d,", t_segs_2[i], custo2[i]);
			t_sum += t_segs_2[i];
			c_sum += custo2[i];
		}

		fprintf(arquivo, "%lf, %.2f\n", t_sum/q, c_sum/q);

		t_sum = 0;
		c_sum = 0;

		fprintf(arquivo, "2-opt,");
		
		for(int i = 0; i < q; ++i)
		{
			fprintf(arquivo, "%lf, %d,", t_segs_3[i], custo3[i]);
			t_sum += t_segs_3[i];
			c_sum += custo3[i];
		}

		fprintf(arquivo, "%lf, %.2f\n", t_sum/q, c_sum/q);
        fflush(arquivo);
		printf("Terminado análise com grafo de %d vértices \n",n);


		for(int i = 0; i < n; ++i)
			free(grafo[i]);
		free(grafo);
		
	}

	fclose(arquivo);

    return 0;
}
bool simetrico(int n, int **grafo)
{
	for (int i = 0; i < n; i++)
		for (int j = i + 1; j < n; j++)
			if (grafo[i][j] != grafo[j][i])
				return false;
	return true;
}

// Inserção mais barata, retorna o caminho encontrado pela heurística
// São necessários no mínimo 3 nós
int *insercaoMaisBarata(int n, int **grafo, int *custo, unsigned int *seed)
{
	*custo = 0;
	if (n < 3) return 0;

	int *vertices = (int *)calloc(n, sizeof(int));
	int *caminhoAtual = (int *)malloc((n + 1) * sizeof(int));

	// Cria caminho aleatório com 3 vértices (igual ao seu)
	for (int i = 0; i < 3 && i < n; i++)
	{
		int aleatorio;
		do {
			aleatorio = rand_r(seed) % n;
		} while (vertices[aleatorio]);
		vertices[aleatorio] = 1;
		caminhoAtual[i] = aleatorio;

		if (i > 0) *custo += grafo[caminhoAtual[i - 1]][caminhoAtual[i]];
	}

	*custo += grafo[caminhoAtual[2]][caminhoAtual[0]];

	int n_atual = 3;

	// ---- NOVO: cache de melhor inserção de cada vértice livre ----
	int *melhorCusto = (int *)malloc(n * sizeof(int));
	int *melhorPos   = (int *)malloc(n * sizeof(int));

	for (int i = 0; i < n; i++)
	{
		if (vertices[i]) continue;
		melhorCusto[i] = INT_MAX;
		for (int j = 0; j < n_atual; j++)
		{
			int a = caminhoAtual[j];
			int b = caminhoAtual[(j + 1) % n_atual];
			int c = grafo[a][i] + grafo[i][b] - grafo[a][b];
			if (c < melhorCusto[i]) { melhorCusto[i] = c; melhorPos[i] = j; }
		}
	}

	// ---- NOVO: laço principal em O(n) por iteração ----
	while (n_atual < n)
	{
		// 1) vértice livre com menor custo de inserção
		int candidatoVertice = -1;
		int minimoAumento = INT_MAX;
		for (int i = 0; i < n; i++)
		{
			if (!vertices[i] && melhorCusto[i] < minimoAumento)
			{
				minimoAumento = melhorCusto[i];
				candidatoVertice = i;
			}
		}
		int candidatoPos = melhorPos[candidatoVertice];

		vertices[candidatoVertice] = 1;
		*custo += minimoAumento;

		// 2) insere no caminho (igual ao seu)
		for (int i = n_atual; i > candidatoPos + 1; i--)
			caminhoAtual[i] = caminhoAtual[i - 1];
		caminhoAtual[candidatoPos + 1] = candidatoVertice;
		n_atual++;

		// 3) atualiza o cache dos vértices livres
		int a = caminhoAtual[candidatoPos];
		int v = candidatoVertice;
		int b = caminhoAtual[(candidatoPos + 2) % n_atual];

		for (int i = 0; i < n; i++)
		{
			if (vertices[i]) continue;

			if (melhorPos[i] == candidatoPos)
			{
				// A melhor aresta de i (a->b) foi removida: recalcula tudo
				melhorCusto[i] = INT_MAX;
				for (int j = 0; j < n_atual; j++)
				{
					int x = caminhoAtual[j];
					int y = caminhoAtual[(j + 1) % n_atual];
					int c = grafo[x][i] + grafo[i][y] - grafo[x][y];
					if (c < melhorCusto[i]) { melhorCusto[i] = c; melhorPos[i] = j; }
				}
			}
			else
			{
				// Arestas depois da inserção deslocaram uma posição
				if (melhorPos[i] > candidatoPos) melhorPos[i]++;

				// Compara só com as duas arestas novas (a->v e v->b)
				int c1 = grafo[a][i] + grafo[i][v] - grafo[a][v];
				int c2 = grafo[v][i] + grafo[i][b] - grafo[v][b];
				if (c1 < melhorCusto[i]) { melhorCusto[i] = c1; melhorPos[i] = candidatoPos; }
				if (c2 < melhorCusto[i]) { melhorCusto[i] = c2; melhorPos[i] = candidatoPos + 1; }
			}
		}
	}

	caminhoAtual[n_atual] = caminhoAtual[0];

	free(melhorCusto);
	free(melhorPos);
	free(vertices);

	return caminhoAtual;
}

// Aplicação do algoritmo guloso vizinho mais próximo, retorna o caminho resultante do algoritmo
int *vizinhoMaisProximo(int n, int **grafo, int *custo,unsigned int *seed)
{
	*custo = 0;

    int *vertices = (int *)calloc(n,sizeof(int));
    int *caminhoAtual = (int *)malloc((n+1)*sizeof(int));

    int aleatorio = rand_r(seed) % n;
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

		*custo += minimoValor;
		
        caminhoAtual[n_atual] = candidatoVertice;
        vertices[candidatoVertice] = 1;

        n_atual++;
    }

    caminhoAtual[n_atual] = caminhoAtual[0];

	*custo += grafo[caminhoAtual[n_atual - 1]][caminhoAtual[0]];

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

int *doisOpt(int n, int **grafo, int *custo,unsigned int *seed)
{
    int *caminhoAtual = vizinhoMaisProximo(n, grafo, custo, seed);
    bool sim = simetrico(n, grafo);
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
                long diferencaCusto = (long)arestaAtual1 + arestaAtual2 - ((long)arestaPossivel1 + arestaPossivel2);

				// Grafo assimétrico: inverter o trecho muda o custo das arestas
				// internas, então o delta precisa considerá-las (custa O(n))
				if (!sim)
				{
					for (int k = i + 1; k < j; k++)
					{
						diferencaCusto += grafo[caminhoAtual[k]][caminhoAtual[k + 1]];
						diferencaCusto -= grafo[caminhoAtual[k + 1]][caminhoAtual[k]];
					}
				}

                if (diferencaCusto > 0)
                {
                    inverterTrecho(caminhoAtual, i + 1, j);
					*custo -= diferencaCusto;
                    melhorias = true;
                }
            }
        }

    } while(melhorias);

    return caminhoAtual;
}

void le_do_csv(int n, int **grafo){
	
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

void print_grafo(int n, int **grafo){
	for(int i = 0; i < n; ++i){
		for(int j = 0; j < n; ++j){
			printf("%d    ", grafo[i][j]);
		}
		printf("\n");
	}
	printf("\n");
}
