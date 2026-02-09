#include "list_test.h"

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        printf("Usage: %s <test_name>\n", argv[0]);
        return 1;
    }

    const char* test_name = argv[1];

    list_test(test_name);
    // task_test(test_name);
}