#include <iostream>
#include <memory>
#include <utility>
#include "biblioteca/acervo.hpp"
#include "biblioteca/contrato.hpp"
#include "biblioteca/emprestavel.hpp"
#include "biblioteca/livro.hpp"
#include "biblioteca/revista.hpp"
#include "biblioteca/tese.hpp"

namespace {
void secaoAcervoPolimorfico() {
    std::cout << "=== 1. o acervo polimorfico ===\n";

    Acervo central("Biblioteca Central");
    central += std::make_unique<Livro>("Dom Casmurro", 1899, "Machado de Assis");
    central += std::make_unique<Revista>("Ciencia em Pauta", 2025, 12);
    central += std::make_unique<Tese>("Metodos Numericos para Equacoes Diferenciais",
                                      2024, "Ana Souza", "Prof. Carlos Lima");

    for (const auto& item : central) {
        const ItemAcervo* base = item.get();
        std::cout << "- " << base->tipo() << " | " << base->detalhe() << " | "
                  << base->condicao() << '\n';
    }
}

void secaoOperadores() {
    std::cout << "\n=== 2. os operadores ===\n";

    Acervo reserva("Reserva Tecnica");
    std::cout << "itens antes do +=: " << reserva.size() << '\n';

    auto vidas = std::make_unique<Livro>("Vidas Secas", 1938, "Graciliano Ramos");
    Emprestavel& emprestimo = *vidas;       // livro cumpre o contrato (Emprestavel)
    emprestimo.emprestar();
    std::cout << "operator<< em um item: " << *vidas << '\n';

    (reserva += std::move(vidas)) +=
        std::make_unique<Livro>("O Cortico", 1890, "Aluisio Azevedo");
    std::cout << "itens depois do +=: " << reserva.size() << "\n\n";

    std::cout << "operator<< no acervo:\n" << reserva << '\n';
}

void secaoContadores() {
    std::cout << "\n=== 3. os contadores ===\n";
    {
        Livro a("Dom Casmurro", 1899, "Machado de Assis");
        Livro b("Memorias Postumas", 1881, "Machado de Assis");
        Livro c("Capitaes da Areia", 1937, "Jorge Amado");
        std::cout << "dentro do escopo: livros vivos=" << Livro::vivos()
                  << " criados=" << Livro::criados() << '\n';
    }
    std::cout << "depois do escopo: livros vivos=" << Livro::vivos()
              << " criados=" << Livro::criados() << '\n';
}

}  // namespace

int main() {
    secaoAcervoPolimorfico();
    secaoOperadores();
    secaoContadores();

    std::cout << "vivos=" << Livro::vivos() << '\n';
    return 0;
}
