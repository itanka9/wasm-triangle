#include <stdint.h>
// #include <math.h>

// Типы для WebGL
typedef int32_t GLint;
typedef uint32_t GLuint;
typedef uint32_t GLenum;
typedef float GLfloat;


// Импортируемые функции WebGL
extern void clearColor(float r, float g, float b, float a);
extern void clear(uint32_t mask);
extern uint32_t createProgram(void);
extern uint32_t createShader(uint32_t type);
extern void shaderSource(uint32_t shader, const char* source);
extern void compileShader(uint32_t shader);
extern void attachShader(uint32_t program, uint32_t shader);
extern void linkProgram(uint32_t program);
extern void useProgram(uint32_t program);
extern uint32_t getAttribLocation(uint32_t program, const char* name);
extern uint32_t getUniformLocation(uint32_t program, const char* name);
extern void enableVertexAttribArray(uint32_t index);
extern void vertexAttribPointer(uint32_t index, int32_t size, uint32_t type, 
                               int32_t normalized, int32_t stride, const void* pointer);
extern void drawArrays(uint32_t mode, int32_t first, int32_t count);
extern void bufferData(uint32_t target, uint32_t size, const void* data, uint32_t usage);
extern void uniformMatrix4fv(int32_t location, int32_t count, int32_t transpose, const float* value);
extern uint32_t createBuffer(void);
extern void bindBuffer(uint32_t target, uint32_t buffer);
extern uint32_t requestAnimationFrame(void (*callback)(void));
extern float cosf(float x);
extern float sinf(float x);

// Константы WebGL
#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_ARRAY_BUFFER 0x8892
#define GL_STATIC_DRAW 0x88E0
#define GL_FLOAT 0x1406
#define GL_TRIANGLES 0x0004
#define GL_COLOR_BUFFER_BIT 0x00004000

// Глобальные переменные
static GLuint program;
static GLuint vbo;
static float rotation_angle = 0.0f;

static GLint rotation_loc = 0;

// Вершины треугольника
static float vertices[] = {
     0.0f,  0.5f, 0.0f,  // верхняя вершина
    -0.5f, -0.5f, 0.0f,  // левая нижняя
     0.5f, -0.5f, 0.0f   // правая нижняя
};

// Вершинный шейдер
static const char* vertex_shader_source =
    "attribute vec3 aPos;\n"
    "uniform mat4 rotation;\n"
    "void main() {\n"
    "   gl_Position = rotation * vec4(aPos, 1.0);\n"
    "}\0";

// Фрагментный шейдер  
static const char* fragment_shader_source =
    "precision mediump float;\n"
    "void main() {\n"
    "   gl_FragColor = vec4(0.2, 0.8, 0.6, 1.0);\n"
    "}\0";

// Компиляция шейдера
GLuint compile_shader(GLuint type, const char* source) {
    GLuint shader = createShader(type);
    shaderSource(shader, source);
    compileShader(shader);
    return shader;
}

// Создание шейдерной программы
GLuint create_shader_program() {
    GLuint vertex_shader = compile_shader(GL_VERTEX_SHADER, vertex_shader_source);
    GLuint fragment_shader = compile_shader(GL_FRAGMENT_SHADER, fragment_shader_source);
    
    GLuint shader_program = createProgram();
    attachShader(shader_program, vertex_shader);
    attachShader(shader_program, fragment_shader);
    linkProgram(shader_program);
    useProgram(shader_program);
    
    return shader_program;
}

// Инициализация WebGL
void init_webgl() {
    // Создаем шейдерную программу
    program = create_shader_program();
    
    // Создаем и настраиваем буфер вершин
    vbo = createBuffer();
    bindBuffer(GL_ARRAY_BUFFER, vbo);
    bufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    // Настраиваем атрибуты вершин
    GLuint pos_attrib = getAttribLocation(program, "aPos");
    enableVertexAttribArray(pos_attrib);
    vertexAttribPointer(pos_attrib, 3, GL_FLOAT, 0, 0, 0);

    rotation_loc = getUniformLocation(program, "rotation");
}

void render();

// Функция рендеринга
void render_frame() {
    requestAnimationFrame(render);

    // Обновляем угол вращения
    rotation_angle += 0.01f;
    if (rotation_angle > 2 * 3.14159f) {
        rotation_angle = 0.0f;
    }
    
    // Матрица вращения
    float cos_a = cosf(rotation_angle);
    float sin_a = sinf(rotation_angle);
    float rotation_matrix[] = {
        cos_a, -sin_a, 0.0f, 0.0f,
        sin_a,  cos_a, 0.0f, 0.0f,
        0.0f,    0.0f, 1.0f, 0.0f,
        0.0f,    0.0f, 0.0f, 1.0f
    };
    
    // Очищаем экран
    clearColor(0.1f, 0.1f, 0.1f, 1.0f);
    clear(GL_COLOR_BUFFER_BIT);
    
    // Устанавливаем uniform матрицу вращения
    uniformMatrix4fv(rotation_loc, 1, 0, rotation_matrix);
    
    // Рисуем треугольник
    drawArrays(GL_TRIANGLES, 0, 3);
}

// Экспортируемые функции
[[clang::export_name("init")]]
void init() {
    init_webgl();
}

[[clang::export_name("render")]]
void render() {
    render_frame();
}