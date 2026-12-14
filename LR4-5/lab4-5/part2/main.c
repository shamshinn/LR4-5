#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

size_t replace_values(int32_t *array, size_t size, int32_t a, int32_t b);

static long long read_number(const char *prompt, long long low, long long high)
{
    char line[128];

    for (;;) {
        printf("%s", prompt);
        fflush(stdout);

        if (!fgets(line, sizeof line, stdin)) {
            printf("\nВвод прерван\n");
            exit(EXIT_FAILURE);
        }

        if (!strchr(line, '\n')) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
        }

        char *end;
        errno = 0;
        long long value = strtoll(line, &end, 10);

        if (end != line && errno == 0 && end[strspn(end, " \t\r\n")] == '\0'
            && value >= low && value <= high) {
            return value;
        }

        printf("Ошибка: нужно целое число от %lld до %lld\n", low, high);
    }
}

static int32_t random_in_range(int32_t min, int32_t max)
{
    uint64_t random = ((uint64_t)rand() << 30) ^ ((uint64_t)rand() << 15) ^ (uint64_t)rand();
    uint64_t width = (uint64_t)((int64_t)max - min) + 1;

    return (int32_t)(min + (int64_t)(random % width));
}

static void print_array(const char *title, const int32_t *array, size_t size)
{
    printf("%s\n", title);
    for (size_t i = 0; i < size; i++) {
        printf("%" PRId32 " ", array[i]);
    }
    printf("\n");
}

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    size_t size = (size_t)read_number("Размер массива: ", 1, INT64_MAX);
    int32_t min = (int32_t)read_number("Минимальное значение: ", INT32_MIN, INT32_MAX);
    int32_t max = (int32_t)read_number("Максимальное значение: ", min, INT32_MAX);

    int32_t *array = NULL;
    if (size <= SIZE_MAX / sizeof *array) {
        array = malloc(size * sizeof *array);
    }
    if (!array) {
        printf("Не удалось выделить память\n");
        return EXIT_FAILURE;
    }

    srand((unsigned)time(NULL));
    for (size_t i = 0; i < size; i++) {
        array[i] = random_in_range(min, max);
    }
    print_array("Исходный массив:", array, size);

    int32_t a = (int32_t)read_number("Какое число заменить (a): ", INT32_MIN, INT32_MAX);
    int32_t b = (int32_t)read_number("На какое число заменить (b): ", INT32_MIN, INT32_MAX);

    size_t count = replace_values(array, size, a, b);

    print_array("Результат:", array, size);
    printf("Количество замен: %zu\n", count);

    free(array);
    return EXIT_SUCCESS;
}
