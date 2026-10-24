#include <stdexcept>
#include <string>

class EBinariaBuscaError : public std::runtime_error {
public:
    EBinariaBuscaError(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};