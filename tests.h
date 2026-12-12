#ifndef TESTS_H
#define TESTS_H

#include <stdlib.h>
#include <string.h>

#define TRANSFER_SUITE(source, dest) \
    dest.name = source.name; \
    dest.suite_setup = source.suite_setup; \
    dest.suite_teardown = source.suite_teardown; \
    dest.testcase_setup = source.testcase_setup; \
    dest.testcase_teardown = source.testcase_teardown; \
    dest.tests = source.tests; \
    dest.num_tests = source.num_tests; \
    dest.capacity = source.capacity;

#define TRANSFER_TEST_CASE(source, dest) \
    dest.name = source.name; \
    dest.runner = source.runner;

// Instantiates a test suite.
#define TEST_SUITE(suite) \
void register_test_suite_##suite() __attribute__((constructor)); \
void register_test_suite_##suite() { \
    if(target.num_suites >= target.capacity) { \
        size_t new_capacity = (target.capacity + 1) * 2; \
        TestSuite *temp = malloc(sizeof(TestSuite) * new_capacity); \
        for(int i = 0; i < target.num_suites; ++i) { TRANSFER_SUITE(target.suites[i], temp[i]) } \
        free(target.suites); \
        target.suites = temp; \
    } \
    target.num_suites++; \
    target.suites[target.num_suites-1].name = #suite; \
    printf("Registered suite %s\n", #suite); \
}

#define TEST_CASE_RUNNER(suite, case) run##suite##_##case

#define TEST_CASE(suite, case) \
int TEST_CASE_RUNNER(suite, case)(); \
void register_test_case_##suite##_##case() __attribute__((constructor)); \
void register_test_case_##suite##_##case() { \
    TestSuite *s; \
    for(int i = 0; i < target.num_suites; ++i) { \
        if(strcmp(target.suites[i].name, #suite)) { \
            s = target.suites + i; break; \
        } \
    } \
    if(s->num_tests >= s->capacity) { \
        size_t new_capacity = (s->capacity + 1) * 2; \
        TestCase *temp = malloc(sizeof(TestCase) * new_capacity); \
        for(int i = 0; i < s->num_tests; ++i) { TRANSFER_TEST_CASE(s->tests[i], temp[i]) } \
        free(s->tests); \
        s->tests = temp; \
    } \
    s->num_tests++; \
    TestCase *t = s->tests +s->num_tests - 1; \
    t->name = #case; \
    t->runner = &TEST_CASE_RUNNER(suite, case); \
    printf("Registered test case %s for suite %s\n", #case, #suite); \
} \
int TEST_CASE_RUNNER(suite, case)()

#define RUN_TEST_CASE(suite, case) \
{ \
    printf("[ RUN      ] %s.%s\n", #suite, #case); \
    int result = TEST_CASE_RUNNER(suite, case)(); \
    if(result) { \
        printf("\x1b[31m[  FAILED  ]\x1b[0m %s.%s\n", #suite, #case); \
    } else { \
        printf("\x1b[32m[       OK ]\x1b[0m %s.%s\n", #suite, #case); \
    } \
}

#define EXPECT_EQ_INT(value, expected) \
    if(value != expected) { \
        printf("%s:%d: Failure\nValue of: %d\nExpected: %d\n", __FILE__, __LINE__, value, expected); \
        return 1; \
    }

typedef int (*TestFunc)(void);

typedef struct {
    char *name;
    TestFunc runner;
} TestCase;

typedef struct {
    char *name;
    TestFunc suite_setup;
    TestFunc suite_teardown;
    TestFunc testcase_setup;
    TestFunc testcase_teardown;
    TestCase *tests;
    size_t num_tests;
    size_t capacity;
} TestSuite;

typedef struct {
    size_t num_suites;
    size_t capacity;
    TestSuite *suites;
} TestTarget;

extern TestTarget target;

#endif