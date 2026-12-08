/*
 * Renderizador de Janelas Separadas - GLUT Multi-window
 */

// Declaração das variáveis de posição da câmera 3D
float x_global = 422.65f;
float y_global = 5.00f; 
float z_camera = 188.35f;

// Configuração do minimapa
int subWindow1, subWindow2, mainWindow;
int border = 6;

// Renderizador principal da cena 3D
void renderScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    // Configura câmera
    gluLookAt(x_global, y_global + ly, z_camera - lz*10,
              x_global + lx, y_global + ly, z_camera + lz,
              0.0f, y_global, 0.0f);
    
    // Desenha chão
    glColor3f(0.9f, 0.9f, 0.9f);
    glBegin(GL_QUADS);
        glVertex2f(-1000, -1000);
        glVertex2f(1000, -1000);
        glVertex2f(1000, 1000);
        glVertex2f(-1000, 1000);
    glEnd();
    
    drawMap();  // Desenha obstáculos
    
    glutSwapBuffers();
}

// Renderizador da janela principal
void renderSceneMain() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    
    // Desenha cena 3D principal
    setupLighting();
    drawMap();
    
    glutSwapBuffers();
}

