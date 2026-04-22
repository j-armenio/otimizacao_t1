//
// ===== T1 Otimização =====
//
// João Armênio Silveira GRR20211792
// Luan Carlos Maia Cruz GRR20203891
//

#include <stdio.h>
#include <stdlib.h>

int main() 
{
    // LEITURA:
    // c = qtd. de componentes
    // p = qld. de tipos de comprimidos
    int c, p;

    if (scanf("%d %d", &c, &p) != 2)
        return 1;
        
    // LEITURA: qtds diárias de componente
    int *qtd_diarias = malloc(c * sizeof(int));

    for (int i=0; i < c; i++) {
        scanf("%d", &qtd_diarias[i]);
    }

    // LEITURA: composições e o preço
    int *preco = malloc(p * sizeof(int));
    int **composicao = malloc(p * sizeof(int));
    for (int i=0; i < p; i++) 
        composicao[i] = malloc(c * sizeof(int));

    for (int i=0; i < p; i++) {
        for (int j=0; j < c; j++) {
            scanf("%d", &composicao[i][j]);
        }
        scanf("%d", &preco[i]);
    }

    // ESCRITA: Função objetivo
    printf("min: ");
    for (int i=0; i < p; i++)
        printf("%d x%d %s", preco[i], i+1, (i < p-1) ? "+ " : ";\n");
    printf("\n");

    // ESCRITA: restrições de qtd. mínimas diárias
    for(int j = 0; j < c; j++) {
        for(int i = 0; i < p; i++) {
            printf("%d x%d %s", composicao[i][j], i+1, (i < p-1) ? "+ " : "");
        }
        printf(">= %d;\n", qtd_diarias[j]);
    }
    printf("\n");

    // LEITURA: k = qtd. de limites de componentes
    int k;
    if (scanf("%d", &k) != 1) 
        return 1;

    // LEITURA e ESCRITA: componente limitado e seu limite, restrições de limite
    for (int m=0; m < k; m++) {
        int comp_limitado, limite;
        scanf("%d %d", &comp_limitado, &limite);
        
        for (int i=0; i < p; i++) {
            printf("%d x%d %s", composicao[i][comp_limitado-1], i+1, (i < p-1) ? "+ " : "");
        }
        printf("<= %d;\n", limite);
    }
    printf("\n");
 
    // ESCRITA: restrições de não-negatividade
    for (int i=0; i < p; i++) {
        printf("x%d >= 0;\n", i+1);
    }
    printf("\n");

    // Libera memória
    for (int i=0; i < p; i++)
        free(composicao[i]);
    free(composicao);
    free(qtd_diarias);
    free(preco);

    return 0;
}