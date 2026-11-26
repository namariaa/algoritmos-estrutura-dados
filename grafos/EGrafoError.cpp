#include <stdexcept>
#include <string>

class EGrafoError : public std::runtime_error {
public:
    EGrafoError(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};