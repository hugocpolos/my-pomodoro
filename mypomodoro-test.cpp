#include <stdio.h>
#include <string.h>
#include "CUnit/Basic.h"

/* The suite setup function.
 */
static int suite_setup(void)
{
    return 0;
}

/* The suite teardown function.
 */
static int suite_teardown(void)
{
    return 0;
}

/* A test example
 */
static void test_example1(void)
{
    CU_ASSERT(1 == 1);
}

/* A test example
 */
static void test_example2(void)
{
    CU_ASSERT(2 == 2);
}

/* The main() function for setting up and running the tests.
 * Returns a CUE_SUCCESS on successful running, another
 * CUnit error code on failure.
 */
int main()
{
    CU_pSuite pSuite = NULL;

    /* initialize the CUnit test registry */
    if (CUE_SUCCESS != CU_initialize_registry())
        return CU_get_error();

    /* add a suite to the registry */
    pSuite = CU_add_suite("mypomodoro-test", suite_setup, suite_teardown);
    if (NULL == pSuite) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    /* HERE YOU REGISTER THE TEST CASES */
    if (
        (NULL == CU_add_test(pSuite, "test example 1", test_example1)) ||
        (NULL == CU_add_test(pSuite, "test example 2", test_example2)))
    {
        CU_cleanup_registry();
        return CU_get_error();
    }

    /* Run all tests using the CUnit Basic interface */
    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    CU_cleanup_registry();
    return CU_get_error();
}
