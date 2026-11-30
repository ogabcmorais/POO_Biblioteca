#ifndef BIBLIOTECA_ACERVO_HPP
#define BIBLIOTECA_ACERVO_HPP

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "biblioteca/item_acervo.hpp"

class Acervo : private std::vector<std::unique_ptr<ItemAcervo>> {
private:
    using Base = std::vector<std::unique_ptr<ItemAcervo>>;

public:
    explicit Acervo(std::string nome);

    using Base::size;
    using Base::empty;
    using Base::cbegin;
    using Base::cend;

    Base::const_iterator begin() const { return cbegin(); }
    Base::const_iterator end() const { return cend(); }

    const std::string& getNome() const;

    Acervo& operator+=(std::unique_ptr<ItemAcervo> item);

private:
    std::string nome_;
};

std::ostream& operator<<(std::ostream& os, const Acervo& acervo);

#endif