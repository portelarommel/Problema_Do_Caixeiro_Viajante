#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h>
#include <time.h>

#define RESULTADOS "resultados.csv"
#define ARQUIVO "grafos.csv"
#define MAX_LINHA 1024
#define MAX_PASSAGENS 10000 // Proteção contra loop infinito no 2-opt

// Coloque 1 para imprimir o custo do tour a cada passagem do 2-opt
#define DEBUG_2OPT 0

void le_do_csv(int n, int grafo[n][n]);
void print_grafo(int n, int grafo[n][n]);
bool simetrico(int n, int grafo[n][n]);
long custoTour(int n, int grafo[n][n], int *t);
int *insercaoMaisBarata(int n, int grafo[n][n]);
int *vizinhoMaisProximo(int n, int grafo[n][n]);
void doisOpt(int n, int grafo[n][n], int *caminhoAtual);

// Serão passados dois parâmetros via terminal
// O primeiro, n, é o tamanho do grafo de grafos.csv
// O segundo, q, é a quantidade de vezes que os três algoritmos serão rodados

int main(int argc, char *argv[]) {

	if (argc != 3) return -1;

	srand((unsigned)time(NULL));

	int n = atoi(argv[1]) + 1;
	int q = atoi(argv[2]);

	// Grafo na heap (evita estouro de pilha para n grande)
	int (*grafo)[n] = calloc((size_t)n * n, sizeof(int));
	if (grafo == NULL) return -3;

	le_do_csv(n, grafo);

	if (!simetrico(n, grafo))
		printf("Aviso: grafo assimetrico, o 2-opt usara o calculo completo (mais lento).\n");

	double t_segs_1[q];
	double t_segs_2[q];
	double t_segs_3[q];

	for(int i = 0; i < q; ++i){
		struct timespec inicio, fim;
		clock_gettime(CLOCK_MONOTONIC, &inicio);
		int *caminho1 = insercaoMaisBarata(n, grafo);
		clock_gettime(CLOCK_MONOTONIC, &fim);
		t_segs_1[i] = (fim.tv_sec - inicio.tv_sec) + (fim.tv_nsec - inicio.tv_nsec) / 1e9;
		free(caminho1);

		struct timespec inicio2, fim2;
		clock_gettime(CLOCK_MONOTONIC, &inicio2);
		int *caminho2 = vizinhoMaisProximo(n, grafo);
		clock_gettime(CLOCK_MONOTONIC, &fim2);
		t_segs_2[i] = (fim2.tv_sec - inicio2.tv_sec) + (fim2.tv_nsec - inicio2.tv_nsec) / 1e9;
		free(caminho2);

		// A construção inicial fica FORA da medição: mede-se só o 2-opt
		int *caminho3 = vizinhoMaisProximo(n, grafo);
		struct timespec inicio3, fim3;
		clock_gettime(CLOCK_MONOTONIC, &inicio3);
		doisOpt(n, grafo, caminho3);
		clock_gettime(CLOCK_MONOTONIC, &fim3);
		t_segs_3[i] = (fim3.tv_sec - inicio3.tv_sec) + (fim3.tv_nsec - inicio3.tv_nsec) / 1e9;
		free(caminho3);
	}


	FILE*arquivo = fopen(RESULTADOS, "w");

	if (arquivo == NULL) {
		free(grafo);
		return -2;
	}

	fprintf(arquivo, "algoritmo,");

	for(int i = 0; i < q; ++i)
		fprintf(arquivo, "tempo %d,", i + 1);

	fprintf(arquivo, "media\n");

	double sum = 0;
	fprintf(arquivo, "insercao mais barata,");

	for(int i = 0; i < q; ++i)
	{
		fprintf(arquivo, "%lf,", t_segs_1[i]);
		sum += t_segs_1[i];
	}

	fprintf(arquivo, "%lf\n", sum/q);


	sum = 0;
	fprintf(arquivo, "vizinho mais proximo,");

	for(int i = 0; i < q; ++i)
	{
		fprintf(arquivo, "%lf,", t_segs_2[i]);
		sum += t_segs_2[i];
	}

	fprintf(arquivo, "%lf\n", sum/q);

	sum = 0;
	fprintf(arquivo, "2-opt,");

	for(int i = 0; i < q; ++i)
	{
		fprintf(arquivo, "%lf,", t_segs_3[i]);
		sum += t_segs_3[i];
	}

	fprintf(arquivo, "%lf\n", sum/q);

	fclose(arquivo);
	free(grafo);

    return 0;
}

// Verifica se grafo[i][j] == grafo[j][i] para todo par
bool simetrico(int n, int grafo[n][n])
{
	for (int i = 0; i < n; i++)
		for (int j = i + 1; j < n; j++)
			if (grafo[i][j] != grafo[j][i])
				return false;
	return true;
}

// Custo total do tour (o caminho tem n+1 posições, com retorno ao início)
long custoTour(int n, int grafo[n][n], int *t)
{
	long c = 0;
	for (int i = 0; i < n; i++)
		c += grafo[t[i]][t[i + 1]];
	return c;
}

// Inserção mais barata, retorna o caminho encontrado pela heurística
// São necessários no mínimo 3 nós
int *insercaoMaisBarata(int n, int grafo[n][n])
{

	if (n < 3) return NULL;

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
        int candidatoVertice = -1;
        int candidatoPos = 0;


		// Cálculo da heurística da inserção mais barata
        for(int i = 0; i < n; i++)
        {
            if (vertices[i]) continue;

			// j vai até n_atual - 1 para considerar também a aresta de
			// fechamento (último vértice -> primeiro vértice)
			for(int j = 0 ; j < n_atual; j++)
			{
				int verticeAtual = caminhoAtual[j];
				int verticeProximo = caminhoAtual[(j + 1) % n_atual];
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
int *vizinhoMaisProximo(int n, int grafo[n][n])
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
        int candidatoVertice = -1;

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

// Melhora, no próprio vetor, o caminho recebido (n+1 posições, com retorno ao início)
void doisOpt(int n, int grafo[n][n], int *caminhoAtual)
{
    bool sim = simetrico(n, grafo);
    bool melhorias; // Falso ao final significa que a rota já está otimizada.
    int passagens = 0;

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
                    melhorias = true;
                }
            }
        }

        passagens++;
#if DEBUG_2OPT
        printf("passagem %d, custo %ld\n", passagens, custoTour(n, grafo, caminhoAtual));
#endif

    } while(melhorias && passagens < MAX_PASSAGENS);
}

void le_do_csv(int n, int grafo[n][n]){

	FILE *arquivo = fopen(ARQUIVO, "r");
	if (arquivo == NULL) {
		fprintf(stderr, "Erro: nao foi possivel abrir %s\n", ARQUIVO);
		return;
	}


	char linha[MAX_LINHA];
	int num_linha= 0;

	while(fgets(linha, sizeof(linha), arquivo) != NULL)
	{
		num_linha++;
		if (num_linha == 1) continue;

		if(num_linha - 2 == n) break;

		linha[strcspn(linha, "\r\n")] = '\0';

		char *LIXO = strtok(linha, ",");
		(void)LIXO;

		for(int i = 0; i < n; ++i)
		{
			char *aresta = strtok(NULL, ",");
			if (aresta == NULL) {
				fprintf(stderr, "Aviso: linha %d tem menos de %d colunas\n", num_linha, n);
				break;
			}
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
