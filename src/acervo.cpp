#include "biblioteca/acervo.hpp"
#include <ostream>
#include <utility>

Acervo::Acervo(std::string nome) : nome_(std::move(nome)) {}

const std::string& Acervo::getNome() const { return nome_; }

Acervo& Acervo::operator+=(std::unique_ptr<ItemAcervo> item) {
    if (item) {
        push_back(std::move(item));
    }
    return *this;
}

std::ostream& operator<<(std::ostream& os, const Acervo& acervo) {
    os << "Acervo " << acervo.getNome() << " (" << acervo.size() << " itens)";
    for (const auto& item : acervo) {
        os << "\n - " << *item;
    }
    return os;
}
