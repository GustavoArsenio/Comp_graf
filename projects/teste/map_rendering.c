/*
 * Map Rendering - Separado da lógica de colisão
 */

// Declaração do mapa estático
static int raw_map_x = 40, raw_map_z = 120;
static int raw_map[40][120];

// Função para desenhar o mapa no OpenGL
void drawMap() {
    if (raw_map == NULL) return;
    
    glBegin(GL_QUADS);
        for (int i = 0; i < raw_map_x; i++) {
            for (int j = 0; j < raw_map_z; j++) {
                if (raw_map[i][j]) {
                    glColor3f(1.0, 0.0, 0.0);  // Tijolos vermelhos
                    glVertex2f(i - raw_map_x/2.0f, j - raw_map_z/2.0f);
                } else {
                    glColor3f(0.9f, 0.9f, 0.9f);  // Chão cinza claro
                    glVertex2f(i - raw_map_x/2.0f, j - raw_map_z/2.0f);
                }
            }
        }
    glEnd();
}

// Configuração de iluminação separada  
void setupLighting() {
    const GLfloat light_ambient[]  = {1.0f, 1.0f, 1.0f, 1.0f};
    const GLfloat light_diffuse[]  = {1.0f, 1.0f, 1.0f, 1.0f};
    const GLfloat light_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    const GLfloat light_position[] = {2.0f, 5.0f, 5.0f, 1.0f};
    
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
}

