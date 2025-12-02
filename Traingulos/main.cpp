#include <GL/freeglut.h> //LINUX
//#include <GL/glut.h> //WIND
#include <cmath>
#include <vector>
#include <iostream>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <fstream>

// =========================================================================
// VARIÁVEIS GLOBAIS E ESTRUTURAS
// =========================================================================

// Configuração inicial
int g_numTriangles = 100; // Começa com 100 triângulos
float g_angle = 0.0f;     // Ângulo de rotação global
const float g_rotationSpeed = 1.5f; // Velocidade de rotação em graus

// Variáveis de controle
bool g_useTexture = false; // Controle de toggle da textura (pressionar 'Q')
GLuint g_textureID;        // ID da textura no OpenGL
// 0: SEM LUZ, 1: OMNIDIRECIONAL, 2: SPOT
int g_lightMode = 0;

// Variáveis para cálculo de FPS (mantidas do exercício anterior)
int g_frameCount = 0;
double g_fps = 0.0;
std::chrono::high_resolution_clock::time_point g_lastTime;

// Variáveis para benchmark
bool g_isBenchmarking = false;
const int FPS_STOP_THRESHOLD = 10; // Limite de FPS para parar o teste
const int TRIANGLE_INCREMENT = 10000; // Incremento de triângulos por passo

// Estrutura para o triângulo
struct Triangle {
    float x, y;    // Posição
    float r, g, b; // Cor (será usada se a textura estiver desligada)
    float scale;   // Escala
    float rotOffset; // Offset de rotação individual
};

std::vector<Triangle> g_triangles;


// =========================================================================
// FUNÇÕES DE TEXTURA E SETUP
// =========================================================================

// TEXTURA DE EXEMPLO 2x2 CODIFICADA DIRETAMENTE:
// (Vermelho, Branco, Preto, Amarelo)
GLubyte textureData[] = {
    255, 0, 0,    255, 255, 255,
    0, 0, 0,      255, 255, 0
};

void setupTexture() {
    glGenTextures(1, &g_textureID);
    glBindTexture(GL_TEXTURE_2D, g_textureID);

    // Parâmetros de filtro e wrapping
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // Carrega os dados da textura
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, textureData);

    // Desvincula a textura
    glBindTexture(GL_TEXTURE_2D, 0);
}

float randomFloat(float min, float max) {
    return min + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (max - min)));
}

void update(int value) {
    // Atualiza o ângulo de rotação para criar a animação
    g_angle += g_rotationSpeed;
    if (g_angle > 360.0f) {
        g_angle -= 360.0f;
    }

    glutPostRedisplay(); // Marca a janela para ser redesenhada
    glutTimerFunc(16, update, 0); // Chama a função novamente em ~16ms (~60 FPS)
}

void initTriangles() {
    if (g_numTriangles <= 0) g_numTriangles = 1;

    g_triangles.clear();
    for (int i = 0; i < g_numTriangles; ++i) {
        Triangle t;
        // Posição aleatória
        t.x = randomFloat(-0.8f, 0.8f);
        t.y = randomFloat(-0.8f, 0.8f);
        // Cor aleatória
        t.r = randomFloat(0.1f, 1.0f);
        t.g = randomFloat(0.1f, 1.0f);
        t.b = randomFloat(0.1f, 1.0f);
        // Escala e offset de rotação
        t.scale = randomFloat(0.1f, 0.3f);
        t.rotOffset = randomFloat(0.0f, 360.0f);
        g_triangles.push_back(t);
    }
}

// Função para salvar os dados coletados no arquivo CSV
void saveBenchmarkData(const std::vector<std::pair<int, double>>& data) {
    std::ofstream file("E:\\programming\\UEA\\ProjTriangulos\\benchmark_data.csv");

    // Cabeçalho
    file << "Triangulos,FPS\n";

    // Dados
    for (const auto& p : data) {
        file << p.first << "," << std::fixed << std::setprecision(2) << p.second << "\n";
    }

    file.close();
    std::cout << "\n======================================================\n";
    std::cout << ">>> DADOS SALVOS EM 'benchmark_data.csv' <<<\n";
    std::cout << "======================================================\n";
}

// Variável para armazenar os dados durante o benchmark
std::vector<std::pair<int, double>> g_benchmarkData;

// =========================================================================
// FUNÇÕES DE ILUMINAÇÃO
// =========================================================================

const char* getLightModeName() {
    switch (g_lightMode) {
        case 0: return "0: SEM LUZ";
        case 1: return "1: OMNIDIRECIONAL";
        case 2: return "2: SPOT";
        default: return "INDEFINIDO";
    }
}

void applyLightingMode() {
    // Desabilita tudo primeiro
    glDisable(GL_LIGHTING);
    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHT1);

    // Desabilita GL_COLOR_MATERIAL no modo SEM LUZ
    glDisable(GL_COLOR_MATERIAL);

    // A cor ambiente do material deve ser definida, senão o objeto fica preto
    GLfloat global_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);

    if (g_lightMode == 0) {
        // SEM LUZ: Apenas usa a cor difusa dos vértices (glShadeModel(GL_SMOOTH) faz a interpolação)
        return;
    }

    // --- MODO COM LUZ: Habilita Iluminação e Material ---
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL); // Habilita para que glColor3f funcione como cor do material

    // Define como as cores dos vértices afetam o material
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    if (g_lightMode == 1)
    {
        // 1: LUZ OMNIDIRECIONAL (Direcional/Posicional no infinito)
        glEnable(GL_LIGHT0);

        GLfloat light_pos[] = { 0.0f, 0.0f, 1.0f, 0.0f }; // W=0.0f indica luz direcional (omni)
        GLfloat light_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
        GLfloat light_diffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };

        glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
        glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    }
    else if (g_lightMode == 2)
    {
        // 2: LUZ SPOT (Posicional com direção e cone)
        glEnable(GL_LIGHT1);

        GLfloat light_pos[] = { 0.0f, 0.0f, 0.5f, 1.0f }; // W=1.0f indica luz posicional
        GLfloat light_diffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        GLfloat spot_direction[] = { 0.0f, 0.0f, -1.0f }; // Aponta para o plano XY

        glLightfv(GL_LIGHT1, GL_POSITION, light_pos);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, light_diffuse);

        // Parâmetros do Spot
        glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 45.0f); // Ângulo do cone (45 graus)
        glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, spot_direction);
        glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 10.0f); // Concentração do feixe
    }
}

// =========================================================================
// FUNÇÕES DE RENDERIZAÇÃO E FPS
// =========================================================================

void drawSingleTriangle(const Triangle& t) {
    glPushMatrix();
    glTranslatef(t.x, t.y, 0.0f);
    glRotatef(g_angle + t.rotOffset, 0.0f, 0.0f, 1.0f);
    glScalef(t.scale, t.scale, 1.0f);

    // A Normal é essencial para a luz. Deve ser definida sempre.
    glNormal3f(0.0f, 0.0f, 1.0f);

    if (g_useTexture) {
        // No modo Textura, a cor do vértice é a cor base da textura (branco)
        glColor3f(1.0f, 1.0f, 1.0f);
    } else {
        // No modo Cor (sem textura), a cor é a cor aleatória do triângulo
        glColor3f(t.r, t.g, t.b);
    }

    glBegin(GL_TRIANGLES);

    // Vértices do triângulo

    // Vértice 1: Cima
    glTexCoord2f(0.5f, 1.0f);
    // glColor3f(t.r, t.g, t.b); <--- REMOVIDO: A cor já foi definida antes de glBegin
    glVertex2f(0.0f, 0.3f);

    // Vértice 2: Inferior Esquerdo
    glTexCoord2f(0.0f, 0.0f);
    // glColor3f(t.r, t.g, t.b);
    glVertex2f(-0.3f, -0.3f);

    // Vértice 3: Inferior Direito
    glTexCoord2f(1.0f, 0.0f);
    // glColor3f(t.r, t.g, t.b);
    glVertex2f(0.3f, -0.3f);

    glEnd();
    glPopMatrix();
}

void calculateAndDisplayFPS() {
    g_frameCount++;
    auto currentTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsedTime = currentTime - g_lastTime;

    if (elapsedTime.count() >= 1.0) {
        g_fps = g_frameCount / elapsedTime.count();
        g_frameCount = 0;
        g_lastTime = currentTime;

        std::stringstream ss;
        ss << std::fixed << std::setprecision(2)
           << "FPS: " << g_fps
           << " | Triangulos: " << g_numTriangles
           << (g_useTexture ? " | TEXTURA LIGADA (Q)" : " | COR LIGADA (Q)") << " | MODO LUZ: " << getLightModeName();

        glutSetWindowTitle(ss.str().c_str());

        // Imprime os dados no console
        std::cout << g_numTriangles << "," << g_fps << (g_useTexture ? ",Textura" : ",Cor") << std::endl;
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    applyLightingMode();

    // LIGA/DESLIGA o modo de textura
    if (g_useTexture) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, g_textureID);
    } else {
        glDisable(GL_TEXTURE_2D);
    }

    // Desenha todos os triângulos
    for (const auto& t : g_triangles) {
        drawSingleTriangle(t);
    }

    // Desliga a textura e o modo GL_TEXTURE_2D
    glDisable(GL_TEXTURE_2D);

    glutSwapBuffers();
    calculateAndDisplayFPS();
}



// =========================================================================
// FUNÇÃO DE BENCHMARK AUTOMÁTICO
// =========================================================================

void benchmarkLoop(int value) {
    if (!g_isBenchmarking) return;

    if (g_fps < FPS_STOP_THRESHOLD && g_numTriangles > 100) {
        g_isBenchmarking = false;

        saveBenchmarkData(g_benchmarkData);

        return;
    }

    if (g_fps > 1.0) { // Garante que o FPS foi medido (evita 0.0 na primeira chamada)
        g_benchmarkData.push_back({g_numTriangles, g_fps});
    }


    g_numTriangles += TRIANGLE_INCREMENT;
    initTriangles();


    glutTimerFunc(1000, benchmarkLoop, 0);
}


// =========================================================================
// CALLBACKS DO TECLADO
// =========================================================================

void keyboard(unsigned char key, int x, int y) {
    if (key == 'w' || key == 'W') {
        g_numTriangles += 10;
        initTriangles();
    } else if (key == 's' || key == 'S') {
        g_numTriangles -= 10;
        if (g_numTriangles < 1) g_numTriangles = 1;
        initTriangles();
    }
    // Tecla 'A' para diminuir o modo de luz
    else if (key == 'a' || key == 'A') {
        g_lightMode = (g_lightMode - 1 + 3) % 3; // 2 -> 1 -> 0 -> 2...
        std::cout << "MODO LUZ: " << getLightModeName() << "\n";
    }
    // Tecla 'D' para aumentar o modo de luz
    else if (key == 'd' || key == 'D') {
        g_lightMode = (g_lightMode + 1) % 3; // 0 -> 1 -> 2 -> 0...
        std::cout << "MODO LUZ: " << getLightModeName() << "\n";
    }
    // Tecla 'Q' para fazer o toggle da textura
    else if (key == 'q' || key == 'Q') {
        g_useTexture = !g_useTexture; // Inverte o estado
        std::cout << "MODO ALTERADO: " << (g_useTexture ? "TEXTURA" : "COR") << std::endl;
    }
    // Iniciar o benchmark
    else if (key == 'b' || key == 'B') {
        if (!g_isBenchmarking) {
            g_isBenchmarking = true;
            g_benchmarkData.clear();
            g_numTriangles = 100; // Reset para o valor inicial
            initTriangles();
            std::cout << "\n*** INICIANDO BENCHMARK AUTOMATICO... ***\n";
            std::cout << "Parada em FPS < " << FPS_STOP_THRESHOLD << "\n";
            glutTimerFunc(1000, benchmarkLoop, 0); // Espera 1s e inicia o loop
        }
    } else if (key == 'r' || key == 'R') // Resetar teste
    {
        g_numTriangles = 100;
        initTriangles();
    }
    glutPostRedisplay();
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    if (key == GLUT_KEY_UP) {
        g_numTriangles += 100;
        initTriangles();
    } else if (key == GLUT_KEY_DOWN) {
        g_numTriangles -= 100;
        if (g_numTriangles < 1) g_numTriangles = 1;
        initTriangles();
    } else if (key == GLUT_KEY_RIGHT) {
        g_lightMode = (g_lightMode + 1) % 3;
        std::cout << "MODO LUZ: " << getLightModeName() << "\n";
    }
    else if (key == GLUT_KEY_LEFT) {
        g_lightMode = (g_lightMode - 1 + 3) % 3;
        std::cout << "MODO LUZ: " << getLightModeName() << "\n";
    }
    glutPostRedisplay();
}


// =========================================================================
// FUNÇÃO MAIN
// =========================================================================

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("FPS vs Textura (Q para toggle)");

    // Configuração inicial do OpenGL
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);

    // HABILITA CÁLCULOS NECESSÁRIOS PARA ILUMINAÇÃO
    glEnable(GL_DEPTH_TEST); // Para garantir que a ordem de desenho seja correta
    glShadeModel(GL_SMOOTH);
    glEnable(GL_COLOR_MATERIAL); // Para que glColor3f afete o material

    // Inicializa texturas e triângulos
    setupTexture();
    srand(time(NULL));
    g_lastTime = std::chrono::high_resolution_clock::now();
    initTriangles();

    // Registra Callbacks
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(16, update, 0);

    // Imprime cabeçalho
    std::cout << "--- Dados para o Grafico: FPS vs Textura/Cor ---" << std::endl;
    std::cout << "Triangulos,FPS,Modo" << std::endl;
    std::cout << "--- Modo Interativo: Triangulos,FPS,Modo Textura,Modo Luz ---" << std::endl;
    std::cout << "Pressione 'B' para iniciar o Benchmark. Use A/D para mudar a luz." << std::endl;

    glutMainLoop();
    return 0;
}
