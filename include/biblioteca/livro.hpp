#ifndef BIBLIOTECA_LIVRO_HPP
#define BIBLIOTECA_LIVRO_HPP

#include <string>
#include "biblioteca/emprestavel.hpp"
#include "biblioteca/item_acervo.hpp"


class Livro final : public ItemAcervo, public Emprestavel {
public:
    Livro(std::string titulo, int ano, std::string autor);
    ~Livro() override;

    std::string tipo() const override;
    std::string detalhe() const override;
    std::string condicao() const override;

    bool emprestar() override;
    void devolver() override;
    bool estaEmprestado() const override;

    const std::string& getAutor() const;

    static int vivos();
    static int criados();

private:
    std::string autor_;
    bool emprestado_;

    static int vivos_;
    static int criados_;
};

#endif
