#include <stdio.h>
#include <string.h>
#include <stdlib.h> 

// para armazenar dados de validade
struct validade {
    char dataAbate[11];   //Quando o animal foi abatido 
    int diasValidade;    // Tempo de conservação em dias
};

// para identificar o produto
struct tipoCarne {
    char tipo[20];   // Ex: Bovino, Suíno
    char corte[30];  // Ex: Picanha, Asa
};

// struct principal 
struct lote {
    struct tipoCarne info;
    float peso; // peso da peça de carne 
    struct validade data;
};

void trocar(struct lote *a, struct lote *b) {
    struct lote temp = *a;
    *a = *b;
    *b = temp;
}

// Organiza o vetor por peso (crescente)
void selectionSort(struct lote vetor[], int tamanho) {
    int i, j, min_idx;

    for (i = 0; i < tamanho - 1; i++) {
        min_idx = i; 
        
        for (j = i + 1; j < tamanho; j++) {
            if (vetor[j].peso < vetor[min_idx].peso) {
                min_idx = j; 
            }
        }
        if (min_idx != i) {
            trocar(&vetor[min_idx], &vetor[i]);
        }
    }
}

// Função para exibir os dados 
void listar(struct lote vetor[], int tamanho) {
    printf("\n--- RELATORIO DE ESTOQUE (ORDENADO POR PESO) ---\n");
    printf("%-10s | %-12s | %-10s | %-10s | %-10s\n", "TIPO", "CORTE", "PESO", "ABATE","VALIDADE");
    printf("------------------------------------------------------------------\n");

    for (int i = 0; i < tamanho; i++) {
        printf("%-10s | %-12s | %-7.2fkg | %-10s | %-10d\n", 
               vetor[i].info.tipo, 
               vetor[i].info.corte, 
               vetor[i].peso, 
               vetor[i].data.dataAbate,
               vetor[i].data.diasValidade);
    }
}

int main() {
    struct lote estoque[5] = {
        {{"Bovino", "Picanha"}, 5.50, {"10/05/2026", 30}},
        {{"Frango", "Asa"}, 12.30, {"12/05/2026", 15}},
        {{"Suino", "Costela"}, 8.20, {"11/05/2026", 20}},
        {{"Bovino", "Maminha"}, 3.15, {"09/05/2026", 30}},
        {{"Frango", "Peito"}, 15.00, {"13/05/2026", 10}}
    };

    int n = 5; // Quantidade de itens no estoque

    selectionSort(estoque, n);   
   
    listar(estoque, n);

    return 0;
}
