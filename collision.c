/*
 * collision.c - Implementação de funções de colisão
 */

#include "collision.h"
#include <stdlib.h>
#include <stdio.h>

/* Inicializa o topo da lista de colisões */
struct topoLista* initTopo(void) {
    struct topoLista* p = (struct topoLista*)malloc(sizeof(struct topoLista));
    if (p == NULL) {
        fprintf(stderr, "Erro: malloc falhou em initTopo\n");
        return NULL;
    }
    p->inicio = NULL;
    return p;
}

/* Aloca e retorna um novo nó da lista */
struct LISTA* alocaNo(void) {
    struct LISTA* novo = (struct LISTA*)malloc(sizeof(struct LISTA));
    if (novo == NULL) {
        fprintf(stderr, "Erro: malloc falhou em alocaNo\n");
        return NULL;
    }
    novo->anterior = NULL;
    novo->proximo = NULL;
    return novo;
}

/* Verifica se ponto está dentro do cubo (colisão) */
int isIn(float x, float y, float z, struct LISTA *cubo, float size_column) {
    int isInX = 0, isInY = 0, isInZ = 0;
    
    // Definir em X
    isInX = (cubo->x + 3 + size_column/2 >= x && x >= cubo->x - (3 + size_column/2));
    
    // Definir em Y  
    isInY = (cubo->z + 3 + size_column/2 >= y && y >= cubo->z - (3 + size_column/2));
    
    // Definir em Z
    isInZ = (cubo->y + 3 + size_column/2 >= z && z >= cubo->y - (3 + size_column/2));
    
    return (isInX && isInY && isInZ);
}

/* Verifica colisão recursiva */
int checkColision(float x, float y, float z, struct LISTA *lista, float size_column) {
    if (lista == NULL) {
        return 0;
    } else if (isIn(x, y, z, lista, size_column)) {
        printf("\n#=======================================#\n");
        printf("# EM X: %.2f\n", x);
        printf("# COLIDIDO COM CUBO EM: %.2f,%.2f,%.2f\n", 
               lista->x - (size_column/2), lista->z - (size_column/2), 
               lista->y - (size_column/2));
        printf("#=======================================#\n");
        return 1;
    } else {
        return checkColision(x, y, z, lista->proximo, size_column);
    }
}

/* Empilha um novo obstáculo na lista */
void empilharObstaculo(float x, float y, float z, struct topoLista* varTopo) {
    if (varTopo == NULL || varTopo->inicio == NULL) {
        return;
    }
    
    struct LISTA* temporario = alocaNo();
    if (temporario == NULL) {
        return;
    }
    
    temporario->x = x;
    temporario->y = y;  
    temporario->z = z;
    temporario->proximo = varTopo->inicio;
    temporario->anterior = NULL;
    
    // Conectar ao topo atual
    if (varTopo->inicio != NULL) {
        varTopo->inicio->anterior = temporario;
    }
    varTopo->inicio = temporario;
}

/* Remove e retorna o nó do topo */
struct LISTA* desempilhar(struct topoLista* varTopo) {
    if (varTopo == NULL || varTopo->inicio == NULL) {
        return NULL;
    }
    
    struct LISTA* temporario = varTopo->inicio;
    varTopo->inicio = varTopo->inicio->proximo;
    
    if (temporario->proximo != NULL) {
        temporario->proximo->anterior = NULL;
    }
    
    // Libera o nó removido
    free(temporario);
    temporario = NULL;
    
    return NULL;
}

/* Verifica todas as colisões */
int verificaColisoes(float x, float y, float z, struct LISTA** lista_colisao, float size_column) {
    if (lista_colisao == NULL || *lista_colisao == NULL) {
        return 0;
    }
    
    // Usa a primeira lista disponível (lista de obstáculos estáticos)
    int colisao = checkColision(x, y, z, (*lista_colisao)->inicio, size_column);
    return colisao;
}
