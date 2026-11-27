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

const rcc_token_details ATOM_LOC = {
    .type = RCC_TOKEN_TYPE_IDENTIFIER,
    .begin_index = 0,
    .end_index = 4,
    .begin_line = 1,
    .end_line = 1,
    .begin_col = 1,
    .end_col = 5,
    .primitive_val { .booleanv = false }
};

static int create_test_import_spec_atom(
    rcc_ast_import_spec_atom** atom, const char* name)
{
    return rcc_ast_import_spec_atom_create(atom, name, &ATOM_LOC);
}

/**
 * We can create an import spec atom.
 */
TEST(rcc_ast_import_spec_atom_create)
{
    rcc_ast_import_spec_atom* atom = nullptr;
    const char* ATOM_NAME = "foo";

    TEST_ASSERT(
      0 == create_test_import_spec_atom(&atom, ATOM_NAME));

    TEST_EXPECT(nullptr == atom->hdr.next);
    TEST_ASSERT(nullptr != atom->name);
    TEST_EXPECT(!strcmp(ATOM_NAME, atom->name));
    TEST_EXPECT(!memcmp(&ATOM_LOC, &atom->loc, sizeof(ATOM_LOC)));

    /* clean up. */
    rcc_ast_import_spec_atom_release(atom);
}

/**
 * We can create an import.
 */
TEST(rcc_ast_import_create)
{
    rcc_ast_import* imp = nullptr;
    const char* IMPORT_NAME = "Foo";
    const char* IMPORT_SHORTHAND = "F";

    TEST_ASSERT(
      0
        == rcc_ast_import_create(
                &imp, IMPORT_NAME, IMPORT_SHORTHAND, &ATOM_LOC));

    TEST_EXPECT(nullptr == imp->hdr.next);
    TEST_ASSERT(nullptr != imp->name);
    TEST_ASSERT(nullptr != imp->shorthand);
    TEST_EXPECT(!strcmp(IMPORT_NAME, imp->name));
    TEST_EXPECT(!strcmp(IMPORT_SHORTHAND, imp->shorthand));
    TEST_EXPECT(!memcmp(&ATOM_LOC, &imp->loc, sizeof(ATOM_LOC)));
    TEST_EXPECT(nullptr == imp->import_spec_head);

    /* clean up. */
    rcc_ast_import_release(imp);
}

/**
 * We can add an import spec atom to an import.
 */
TEST(rcc_ast_import_add_atom)
{
    rcc_ast_import* imp = nullptr;
    rcc_ast_import_spec_atom* atom = nullptr;
    const char* IMPORT_NAME = "Foo";
    const char* IMPORT_SHORTHAND = "F";
    const char* ATOM_NAME = "bar";

    TEST_ASSERT(
      0
        == rcc_ast_import_create(
                &imp, IMPORT_NAME, IMPORT_SHORTHAND, &ATOM_LOC));
    TEST_ASSERT(
      0 == create_test_import_spec_atom(&atom, ATOM_NAME));

    /* add the atom. */
    rcc_ast_import_add_atom(imp, atom);

    /* verify that it was added. */
    TEST_ASSERT(atom == imp->import_spec_head);

    /* clean up. */
    rcc_ast_import_release(imp);
}

/**
 * When we add multiple import spec atoms, finalize places them in the right
 * order.
 */
TEST(rcc_ast_import_finalize_atoms)
{
    rcc_ast_import* imp = nullptr;
    rcc_ast_import_spec_atom* atom1 = nullptr;
    rcc_ast_import_spec_atom* atom2 = nullptr;
    const char* IMPORT_NAME = "Foo";
    const char* IMPORT_SHORTHAND = "F";
    const char* ATOM_NAME1 = "bar";
    const char* ATOM_NAME2 = "baz";

    TEST_ASSERT(
      0
        == rcc_ast_import_create(
                &imp, IMPORT_NAME, IMPORT_SHORTHAND, &ATOM_LOC));
    TEST_ASSERT(
      0 == create_test_import_spec_atom(&atom1, ATOM_NAME1));
    TEST_ASSERT(
      0 == create_test_import_spec_atom(&atom2, ATOM_NAME2));

    /* add the atoms. */
    rcc_ast_import_add_atom(imp, atom1);
    rcc_ast_import_add_atom(imp, atom2);

    /* finalize the atoms. */
    rcc_ast_import_finalize_atoms(imp);

    /* verify that after finalization, they are added in the right order. */
    TEST_ASSERT((void*)imp->import_spec_head == (void*)atom1);
    TEST_ASSERT((void*)imp->import_spec_head->hdr.next == (void*)atom2);
    TEST_ASSERT(nullptr == imp->import_spec_head->hdr.next->next);

    /* clean up. */
    rcc_ast_import_release(imp);
}
