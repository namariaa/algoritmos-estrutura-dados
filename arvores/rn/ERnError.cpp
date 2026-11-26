#include <stdexcept>
#include <string>

class ERnError : public std::runtime_error {
public:
    ERnError(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};