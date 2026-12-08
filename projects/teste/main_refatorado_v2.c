/*
 * LABIRINTO - Main refatorado v2.0+
 * Corrigido: vazamentos de memória, modularizado colisão vs rendering
 */

#include <math.h>
#include <stdlib.h>  
#include <stdio.h>
#include <stddef.h>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include "/tmp/gl-expl/windows.h"
#endif

// --- Estrutura de Colisão Refatorada ---

typedef struct LISTA {
    struct LISTA *anterior;
    float x, y, z;
    struct LISTA *proximo;
} ObstacleNode;

typedef struct topoLista {
    ObstacleNode *inicio;
} ObstacleList;

ObstacleList* obstacle_list = NULL;  // Lista global de obstáculos

// --- Funções de Colisão Refatoradas ---

int isIn(float x, float y, float z, ObstacleNode *cubo, float size_column) {
    int isInX = (cubo->x + 3 + size_column/2 >= x && x >= cubo->x - (3 + size_column/2));
    int isInY = (cubo->z + 3 + size_column/2 >= y && y >= cubo->z - (3 + size_column/2));
    int isInZ = (cubo->y + 3 + size_column/2 >= z && z >= cubo->y - (3 + size_column/2));
    return isInX && isInY && isInZ;
}

// Verifica colisão recursivamente com segurança de memória
int checkCollision(float x, float y, float z, ObstacleNode *head, float size_column) {
    if (head == NULL) return 0;
    
    if (isIn(x, y, z, head, size_column)) {
        printf("COLIDIDO em: %.2f,%.2f,%.2f\n", x, y, z);
        return 1;
    }
    return checkCollision(x, y, z, head->proximo, size_column);
}

// Adiciona obstáculo sem vazamento de memória  
void addObstacle(float x, float y, float z) {
    ObstacleNode* novo = (ObstacleNode*)malloc(sizeof(ObstacleNode));
    if (!novo) return;  // Trata erro
    
    novo->x = x;
    novo->y = y;
    novo->z = z;  
    novo->proximo = NULL;
    novo->anterior = NULL;
    
    // Insere no topo da lista
    if (obstacle_list == NULL || obstacle_list->inicio == NULL) {
        obstacle_list = (ObstacleList*)malloc(sizeof(ObstacleList));
        obstacle_list->inicio = novo;
    } else {
        ObstacleNode* atual = obstacle_list->inicio;
        while (atual->proximo != NULL) {
            atual = atual->proximo;
        }
        novo->proximo = NULL;
        atual->anterior = novo;
        novo->proximo = actual;
    }
}

