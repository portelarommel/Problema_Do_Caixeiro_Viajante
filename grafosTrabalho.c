#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
int main() {
    printf("Ola, mundo!\n");
    return 0;
}
// mínimo de 3 nós.
int* insercaoMaisBarata(int grafo[n][n], int n)
{ 
    int *vertices = (int *)calloc(n,sizeof(int));
    int *caminhoAtual = (int *)malloc((n+1)*sizeof(int));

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

    while (n_atual < n) //enquanto não tiver percorrido todos os vértices
    {
        int minimoAumento = INT_MAX;
        int minimoAtual = 0;
        int candidatoVertice;
        int candidatoPos;
        for(int i = 0; i <n; i++)
        {
            if(!vertices[i])
            {
                for(int j = 0 ; j< n_atual-1; j++)
                {
                    int verticeAtual = caminhoAtual[j];
                    int verticeProximo = caminhoAtual[j+1];
                    minimoAtual = grafo[verticeAtual][i] + grafo[i][verticeProximo] - grafo[verticeAtual][verticeProximo];
                    if (minimoAumento > minimoAtual)
                    {
                        minimoAumento = minimoAtual;
                        candidatoVertice = i;
                        candidatoPos = j;
                    }

                }
            }
        }
        vertices[candidatoVertice] = 1;
        for(int i = n_atual; i > candidatoPos+1; i--)
        {
            caminhoAtual[i] = caminhoAtual[i-1];
        }
        caminhoAtual[candidatoPos+1] = candidatoVertice;
        n_atual++;
    }
    caminhoAtual[n_atual] = caminhoAtual[0];
    free(vertices);
    return caminhoAtual;

}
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
        int verticeAtual = caminhoAtual[n_atual-1];
        int candidatoVertice;
        for(int i=0;i < n; i++)
        {
            if(!vertices[i])
            {
                int minimoValorAtual = grafo[verticeAtual][i];
                if(minimoValor > minimoValorAtual)
                {
                    candidatoVertice = i;
                    minimoValor = minimoValorAtual;
                }
            }

        }
        caminhoAtual[n_atual] = candidatoVertice;
        vertices[candidatoVertice] =1;
        n_atual++;

    }
    caminhoAtual[n_atual] = caminhoAtual[0];
    free(vertices);
    return caminhoAtual;

}
void inverterTrecho(int *caminhoAtual,int inicio, int fim)
{
    while(inicio <fim)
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

    bool melhorias;
    do
    {
        melhorias = false;
        for(int i=0; i < n-1 ;i++)
        {
            for(int j=i+2; j<n;j++)
            {
                if (i == 0 && j == n - 1) continue;
                int arestaAtual1 = grafo[caminhoAtual[i]][caminhoAtual[i+1]];
                int arestaAtual2 = grafo[caminhoAtual[j]][caminhoAtual[j+1]];

                int arestaPossivel1 = grafo[caminhoAtual[i]][caminhoAtual[j]];
                int arestaPossivel2 = grafo[caminhoAtual[i+1]][caminhoAtual[j+1]];

                int diferencaCusto = arestaAtual1 + arestaAtual2 - arestaPossivel1 - arestaPossivel2;
                if( diferencaCusto > 0 )
                {
                    inverterTrecho(caminhoAtual,i+1,j);
                    melhorias = true;
                }
            }
        }

    }while(melhorias);
    return caminhoAtual;
}