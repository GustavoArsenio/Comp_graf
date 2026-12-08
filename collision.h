/*
 * collision.h - Funções de colisão e estrutura de dados
 * Separado do main para melhor organização
 */

#ifndef COLLISION_H
#define COLLISION_H

#include <GL/glut.h>

// Estrutura do nó da lista
struct LISTA {
    struct LISTA *anterior;
    float x, y, z;
    struct LISTA *proximo;
};

// Estrutura para o topo da lista
struct topoLista {
    struct LISTA *inicio;
};

extern struct topoLista* topo_lista;

/*
 * Inicializa a lista de colisão
 */
struct topoLista* initTopo(void);

/*
 * Aloca um novo nó da lista
 */
struct LISTA* alocaNo(void);

/*
 * Verifica se ponto está dentro do cubo (colisão)
 */
int isIn(float x, float y, float z, struct LISTA *cubo, float size_column);

/*
 * Verifica colisão recursiva
 */
int checkColision(float x, float y, float z, struct LISTA *lista, float size_column);

/*
 * Empilha um novo obstáculo na lista
 */
void empilharObstaculo(float x, float y, float z, struct topoLista* varTopo);

/*
 * Remove e retorna o nó do topo da lista
 */
struct LISTA* desempilhar(struct topoLista* varTopo);

/*
 * Verifica todos os obstáculos para colisão
 */
int verificaColisoes(float x, float y, float z, struct LISTA** lista_colisao, float size_column);

#endif /* COLLISION_H */
