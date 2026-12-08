/*
 * LABIRINTO GLUT 3.7 - Versão Refatorada v2.1
 * 
 * Melhorias implementadas:
 * - Correção de vazamentos de memória na estrutura de lista
 * - Separação de responsabilidades entre colisão e rendering  
 * - Remoção de código morto
 * - Melhores nomes de variáveis
 */

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include "/tmp/gl-expl/windows.h"
#endif

#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
