#include <stdexcept>
#include <string>

class EAvlError : public std::runtime_error {
public:
    EAvlError(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};