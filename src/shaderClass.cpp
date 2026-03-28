#include "shaderClass.h"
#include <cstring>
#include <stdexcept>

//Odczyt danych z pliku
// Input:  const char* filename – ścieżka do pliku
// Output: std::string – zawartość pliku

std::string get_file_contents(const char *filename)
{
    std::FILE *fp = std::fopen(filename, "rb");
    if (fp)
    {
        std::string contents;
        std::fseek(fp, 0, SEEK_END);
        contents.resize(std::ftell(fp));
        std::rewind(fp);
        std::fread(&contents[0], 1, contents.size(), fp);
        std::fclose(fp);
        return contents;
    }
    throw std::runtime_error(std::string("Nie mozna otworzyc pliku: ") + filename + " (" + std::strerror(errno) + ")");
}

//Konstruktor Shadera - tworzy obiekt shadera, przypisuje do niego kod źródłowy oraz kompiluje go. Tworzy również shader program i przypisuje do niego shadery
//Input - const char* vertexPath, const char* vertexPath - ścieżki do kodu vertex i fragment shadera

Shader::Shader(const char* vertexPath, const char* fragmentPath)
{
    std::string vertexCode = get_file_contents(vertexPath);
    std::string fragmentCode = get_file_contents(fragmentPath);

    const char* vShaderCode = vertexCode.c_str(); //wskaznik do ciagu znakow (potrzebny do shaderSource)
    const char* fShaderCode = fragmentCode.c_str();

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vShaderCode, nullptr);
    glCompileShader(vertexShader);

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fShaderCode, nullptr);
    glCompileShader(fragmentShader);

    ID = glCreateProgram();
    glAttachShader(ID, vertexShader);
    glAttachShader(ID, fragmentShader);

    glLinkProgram(ID);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void Shader::Activate()
{
    glUseProgram(ID);
}

void Shader::Delete()
{
    glDeleteProgram(ID);
}
