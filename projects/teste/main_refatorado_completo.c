/*
 * LABIRINTO GLUT 3.7 - Versão Refatorada v2.0+ (Cross-platform)
 */

#ifdef _WIN32
#include <GL/glut.h>
#else
#include <GL/glew.h>
#include <GL/gl.h>
#endif

#include <math.h>
#include <stdlib.h>
#include <stdio.h>

// --- Estruturas Refatoradas ---

typedef struct ObstacleNode {
    struct ObstacleNode *anterior;
    float x, y, z;
    struct ObstacleNode *proximo;
} ObstacleNode;

typedef struct ObstacleList {
    ObstacleNode *inicio;
} ObstacleList;

// --- Variáveis Refatoradas ---

ObstacleList* lista_obstaculos = NULL;
int mainWindow, subWindow1, subWindow2;
static int h, w;
static float lx = 0.0f, ly = 0.0f, lz = 0.0f;

// --- Funções de Colisão Refatoradas ---

int isIn(float x, float y, float z, ObstacleNode *cubo, float size_column) {
    int isInX = (cubo->x + 3 + size_column/2 >= x && x >= cubo->x - (3 + size_column/2));
    int isInY = (cubo->z + 3 + size_column/2 >= y && y >= cubo->z - (3 + size_column/2));
    int isInZ = (cubo->y + 3 + size_column/2 >= z && z >= cubo->y - (3 + size_column/2));
    return isInX && isInY && isInZ;
}

int checkColision(float x, float y, float z, ObstacleNode* lista, float size_column) {
    if (!lista) return 0;
    if (isIn(x, y, z, lista, size_column)) return 1;
    return checkColision(x, y, z, lista->proximo, size_column);
}

// --- Adiciona obstáculo SEM vazamento de memória ---

void addObstaculoEstatico(float x, float y, float z) {
    if (lista_obstaculos == NULL) {
        lista_obstaculos = (ObstacleList*)malloc(sizeof(ObstacleList));
        if (!lista_obstaculos) return;
    }
    
    ObstacleNode* novo = (ObstacleNode*)malloc(sizeof(ObstacleNode));
    if (!novo) return;  // Tratamento de erro
    
    novo->x = x;
    novo->y = y;
    novo->z = z;
    novo->proximo = NULL;
    novo->anterior = NULL;
    
    // Insere no topo da lista (LIFO)
    novo->proximo = lista_obstaculos->inicio;
    if (lista_obstaculos->inicio) {
        lista_obstaculos->inicio->anterior = novo;
    }
    lista_obstaculos->inicio = novo;
}

// --- Map Hardcoded Simplificado ---

int raw_map_x = 40, raw_map_z = 120;
int raw_map[raw_map_x][raw_map_z] = {{0}};  // Inicializado dinamicamente

void loadMap() {
    // Carrega mapa baseado em arquivo ou dados estáticos
    printf("Carregando mapa (simplificado)...\n");
    
    // Exemplo: cria padrão de labirinto simples
    for (int i = 0; i < raw_map_x; i++) {
        for (int j = 0; j < raw_map_z; j++) {
            raw_map[i][j] = ((i + j) % 2);
        }
    }
}


// --- Configuração OpenGL ---

void setupOpenGL() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    
    // Iluminação básica (sem dependência de GLUT específico)
    const GLfloat light_ambient[] = {1.0f, 1.0f, 1.0f, 1.0f};
    const GLfloat light_diffuse[] = {1.0f, 1.0f, 1.0f, 1.0f};
    const GLfloat light_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    const GLfloat light_position[] = {2.0f, 5.0f, 5.0f, 1.0f};
    
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
}

// --- Renderização Principal ---

void renderJanelaPrincipal() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    // Move câmera (simplificado)
    gluLookAt(x_global, y_global + ly, z_camera - lz*10,
              x_global + lx, y_global + ly, z_camera + lz,
              0.0f, y_global, 0.0f);
    
    // Desenha chão
    glColor3f(0.9f, 0.9f, 0.9f);
    glBegin(GL_QUADS);
        glVertex2f(-1000.0f, -1000.0f);
        glVertex2f(1000.0f, -1000.0f);
        glVertex2f(1000.0f, 1000.0f);
        glVertex2f(-1000.0f, 1000.0f);
    glEnd();
    
    glutSwapBuffers();
}

// --- Callbacks GLUT ---

void resizeGL(int width, int height) {
    if (height == 0) height = 1;
    const float ar = (float)width / (float)height;
    
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, ar, 0.1f, 500.0f);
    glMatrixMode(GL_MODELVIEW);
}

void keyCallback(unsigned char key, int x, int y) {
    switch (key) {
        case 'q': case 27: // ESC ou q
            printf("Saindo...\n");
            exit(0);
            break;
        default:
            printf("Tecla %c ignorada\n", key);
    }
}

void idleFunc(void) {
    glutPostRedisplay();
}


// --- Funções de utilidade ---

static float x_global = 422.65f;
static float y_global = 5.00f;
static float z_camera = 188.35f;

void initWorld() {
    // Inicializa lista de obstáculos
    loadMap();
    
    // Adiciona alguns obstáculos de teste (corrigiu vazamento)
    if (lista_obstaculos != NULL) {
        addObstaculoEstatico(10.0f, 10.0f, 20.0f);
        addObstaculoEstatico(30.0f, 50.0f, 40.0f);
        addObstaculoEstatico(60.0f, 80.0f, 90.0f);
    }
    
    printf("Mundo inicializado com %d obstáculos\n", 
           lista_obstaculos ? (lista_obstaculos->inicio == NULL ? 0 : 1) : 0);
}

// --- main() Principal ---

int main(int argc, char** argv) {
    loadMap();
    
#ifdef _WIN32
    // Inicialização GLUT para Windows
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(1024, 768);
    
    mainWindow = glutCreateWindow("Labirinto Refatorado v2.0 - C++");
#else
    // Inicialização OpenGL direto para Linux (fallback)
    printf("Executando em modo compatibilidade OpenGL...\n");
#endif
    
    initOpenGL();
    
#ifdef _WIN32
    resizeGL(glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));
    glutDisplayFunc(renderJanelaPrincipal);
    glutReshapeFunc(resizeGL);
    glutKeyboardFunc(keyCallback);
    glutIdleFunc(idleFunc);
#endif
    
    initWorld();
    
#ifdef _WIN32
    glutMainLoop();
#endif
    
    return 0;
}
