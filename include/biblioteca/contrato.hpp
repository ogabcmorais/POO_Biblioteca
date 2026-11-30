#ifndef BIBLIOTECA_CONTRATO_HPP
#define BIBLIOTECA_CONTRATO_HPP

#include <cstddef>
#include <memory>
#include <type_traits>
#include <vector>

#include "biblioteca/acervo.hpp"
#include "biblioteca/emprestavel.hpp"
#include "biblioteca/item_acervo.hpp"
#include "biblioteca/livro.hpp"
#include "biblioteca/revista.hpp"
#include "biblioteca/tese.hpp"


static_assert(std::is_abstract_v<ItemAcervo>,
              "R5: ItemAcervo deve ser abstrata (ao menos uma funcao pura)");


static_assert(std::has_virtual_destructor_v<ItemAcervo>,
              "R5: ItemAcervo deve ter destrutor virtual");


static_assert(!std::is_copy_constructible_v<ItemAcervo>,
              "R5: ItemAcervo nao pode ter construtor de copia");
static_assert(!std::is_copy_assignable_v<ItemAcervo>,
              "R5: ItemAcervo nao pode ter operator= de copia");
static_assert(!std::is_copy_constructible_v<Livro>,
              "R5: Livro nao pode ser copiado (o = delete da base se propaga)");


static_assert(std::is_abstract_v<Emprestavel>,
              "R6: Emprestavel deve ser interface pura (abstrata)");
static_assert(std::has_virtual_destructor_v<Emprestavel>,
              "R6: Emprestavel deve ter destrutor virtual");
static_assert(sizeof(Emprestavel) == sizeof(void*),
              "R6: Emprestavel so pode ter o ponteiro da vtable (nenhum membro de dado)");


static_assert(!std::is_abstract_v<Livro> && std::is_final_v<Livro>,
              "R7: Livro deve ser concreta e final");
static_assert(!std::is_abstract_v<Revista> && std::is_final_v<Revista>,
              "R7: Revista deve ser concreta e final");
static_assert(!std::is_abstract_v<Tese> && std::is_final_v<Tese>,
              "R7: Tese deve ser concreta e final");


static_assert(std::is_convertible_v<Livro*, ItemAcervo*>,
              "R7: Livro deve herdar publicamente de ItemAcervo");
static_assert(std::is_convertible_v<Revista*, ItemAcervo*>,
              "R7: Revista deve herdar publicamente de ItemAcervo");
static_assert(std::is_convertible_v<Tese*, ItemAcervo*>,
              "R7: Tese deve herdar publicamente de ItemAcervo");



static_assert(std::is_base_of_v<ItemAcervo, Livro>,
              "R8: Livro deve derivar da base abstrata ItemAcervo");
static_assert(std::is_base_of_v<Emprestavel, Livro>,
              "R8: Livro deve derivar da interface Emprestavel");
static_assert(std::is_convertible_v<Livro*, Emprestavel*>,
              "R8: a heranca de Emprestavel deve ser publica");

              
static_assert(std::is_base_of_v<std::vector<std::unique_ptr<ItemAcervo>>, Acervo>,
              "R9: Acervo deve derivar do vector<unique_ptr<ItemAcervo>>");
static_assert(!std::is_convertible_v<Acervo*, std::vector<std::unique_ptr<ItemAcervo>>*>,
              "R9: a heranca deve ser privada: Acervo nao pode virar vector");

#endif
