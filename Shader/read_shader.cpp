#include "read_shader.h"

std::string readShaderFile(const char* filePath) {
    std::ifstream file;
    // Убедимся, что при ошибках чтения будет выброшено исключение
    file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try {
        file.open(filePath);
        std::stringstream stream;
        // Читаем содержимое файлового буфера в поток
        stream << file.rdbuf();
        file.close();
        return stream.str();
    } catch (std::ifstream::failure& e) {
        std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << filePath << std::endl;
        return "";
    }
}