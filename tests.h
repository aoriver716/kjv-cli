#ifndef TESTS_H
#define TESTS_H

#include <stdlib.h>
#include <string.h>

// --------------------------------
// Internal Utilities
// --------------------------------

// Pushes an element to a buffer.
#define TESTS_PUSH_TO_BUFFER(buffer_var, element_type, count_var, capacity_var, new_element) \
    if(count_var >= capacity_var) { \
        size_t new_capacity = (capacity_var + 1) * 2; \
        void *new_buffer = malloc(sizeof(element_type) * new_capacity); \
        memcpy(new_buffer, buffer_var, sizeof(element_type) * count_var); \
        free(buffer_var); \
        buffer_var = new_buffer; \
        capacity_var = new_capacity; \
    } \
    memcpy(buffer_var + count_var++, &new_element, sizeof(element_type));

// Finds an element in a buffer.
#define TESTS_FIND_IN_BUFFER(buffer_var, buffer_count_var, element_name, out_ptr) \
    for(int i = 0; i < buffer_count_var; ++i) { \
        if(strcmp(buffer_var[i].name, #element_name) == 0) { \
            out_ptr = buffer_var + i; break; \
        } \
    } \

// Returns the name of the runner for a test case.
#define TESTS_CASE_RUNNER(suite, case) run##suite##_##case

#define TESTS_RUN_TARGET() \
    for(TestSuite *suite = target.suites; suite - target.suites < target.num_suites; ++suite) { \
        TESTS_RUN_SUITE((*suite)); \
    }

#define TESTS_RUN_SUITE(suite_object) \
    TESTS_RUN_SUITE_SETUP(suite_object); \
    for(TestCase *test_case = suite_object.tests; test_case - suite_object.tests < suite_object.num_tests; ++test_case) { \
        TESTS_RUN_CASE(suite_object, (*test_case)); \
    } \
    TESTS_RUN_SUITE_TEARDOWN(suite_object);

#define TESTS_RUN_CASE(suite_object, test_object) \
{ \
    printf("[ RUN      ] %s.%s\n", suite_object.name, test_object.name); \
    TESTS_RUN_CASE_SETUP(suite_object); \
    int result = test_object.runner(); \
    TESTS_RUN_CASE_TEARDOWN(suite_object); \
    if(result) { \
        printf("\x1b[31m[  FAILED  ]\x1b[0m %s.%s\n", suite_object.name, test_object.name); \
    } else { \
        printf("\x1b[32m[       OK ]\x1b[0m %s.%s\n", suite_object.name, test_object.name); \
    } \
}

#define TESTS_RUN_SUITE_SETUP(suite_object) \
    if((suite_object).suite_setup != NULL) { \
        (suite_object).suite_setup(); \
    }

#define TESTS_RUN_SUITE_TEARDOWN(suite_object) \
    if((suite_object).suite_teardown != NULL) { \
        (suite_object).suite_teardown(); \
    }

#define TESTS_RUN_CASE_SETUP(suite_object) \
    if((suite_object).testcase_setup != NULL) { \
        (suite_object).testcase_setup(); \
    }

#define TESTS_RUN_CASE_TEARDOWN(suite_object) \
    if((suite_object).testcase_teardown != NULL) { \
        (suite_object).testcase_teardown(); \
    }


// --------------------------------
// User API.
// --------------------------------

// Required to instantiate a test target.
#define TEST_TARGET(target_name) \
    TestTarget target = { .name = #target_name }; \
    int main(int argc, char *argv[]) { \
        TESTS_RUN_TARGET(); \
        return 0; \
    }

// Declares a new test suite.
#define TEST_SUITE(suite) \
void register_test_suite_##suite() __attribute__((constructor(101))); \
void register_test_suite_##suite() { \
    TestSuite new_suite = (TestSuite) { .name = #suite }; \
    TESTS_PUSH_TO_BUFFER(target.suites, TestSuite, target.num_suites, target.capacity, new_suite); \
}

// Defines a test case runner.
#define TEST_CASE(suite, case) \
int TESTS_CASE_RUNNER(suite, case)(); \
void register_test_case_##suite##_##case() __attribute__((constructor(102))); \
void register_test_case_##suite##_##case() { \
    TestSuite *s; \
    TESTS_FIND_IN_BUFFER(target.suites, target.num_suites, suite, s); \
    TestCase new_case = (TestCase) { \
        .name = #case, \
        .runner = &TESTS_CASE_RUNNER(suite, case) \
    }; \
    TESTS_PUSH_TO_BUFFER(s->tests, TestCase, s->num_tests, s->capacity, new_case); \
} \
int TESTS_CASE_RUNNER(suite, case)()

// Enforces an integer comparison.
#define EXPECT_EQ_INT(value, expected) \
    if(value != expected) { \
        printf("%s:%d: Failure\nValue of: %d\nExpected: %d\n", __FILE__, __LINE__, value, expected); \
        return 1; \
    }

// Enforces an integer comparison.
#define EXPECT_EQ_STR(value, expected) \
    if(strcmp(value, expected)) { \
        printf("%s:%d: Failure\nValue of: %s\nExpected: %s\n", __FILE__, __LINE__, value, expected); \
        return 1; \
    }

// --------------------------------
// Types and globals.
// --------------------------------

typedef struct TestCase TestCase;
typedef struct TestSuite TestSuite;

typedef int (*TestFunc)();

struct TestCase {
    char *name;
    TestFunc runner;
};

struct TestSuite {
    char *name;
    TestFunc suite_setup;
    TestFunc suite_teardown;
    TestFunc testcase_setup;
    TestFunc testcase_teardown;
    TestCase *tests;
    size_t num_tests;
    size_t capacity;
};

typedef struct {
    char *name;
    size_t num_suites;
    size_t capacity;
    TestSuite *suites;
} TestTarget;

extern TestTarget target;

#endif