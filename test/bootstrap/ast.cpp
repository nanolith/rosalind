/**
 * \file test/bootstrap/ast.cpp
 *
 * \brief Unit tests for various ast data structures and methods.
 *
 * See LICENSE.txt for copyright and license information.
 */

#include <minunit/minunit.h>
#include <rosalind_bootstrap/ast.h>
#include <string.h>

TEST_SUITE(ast);

/**
 * We can create an import spec atom.
 */
TEST(rcc_ast_import_spec_atom_create)
{
    rcc_ast_import_spec_atom* atom = nullptr;
    const char* ATOM_NAME = "foo";
    rcc_token_details ATOM_LOC = {
        .type = RCC_TOKEN_TYPE_IDENTIFIER,
        .begin_index = 0,
        .end_index = 4,
        .begin_line = 1,
        .end_line = 1,
        .begin_col = 1,
        .end_col = 5,
        .primitive_val { .booleanv = false }
    };

    TEST_ASSERT(
      0 == rcc_ast_import_spec_atom_create(&atom, ATOM_NAME, &ATOM_LOC));

    TEST_EXPECT(nullptr == atom->hdr.next);
    TEST_ASSERT(nullptr != atom->name);
    TEST_EXPECT(!strcmp(ATOM_NAME, atom->name));
    TEST_EXPECT(!memcmp(&ATOM_LOC, &atom->loc, sizeof(ATOM_LOC)));

    /* clean up. */
    rcc_ast_import_spec_atom_release(atom);
}
