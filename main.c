#include "stack.h"
#include "sorts.h"
#include "file.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>
#include <errno.h>
#include <time.h>
#include <locale.h>

void clean_buffer() {
    if (scanf("%*[^\n]") != EOF){
        scanf("%*c");
    }
}

int end_program() {
    int ch;

    printf("\n");
    printf("Вы хотите продолжить выполнение программы?\n");
    printf("Да - введите '1' или строку начинающуюся с '1'\n");
    printf("Нет - введите '0' или любой другой символ\n");

    ch = getchar();
    if (ch == EOF || ch == 0x1A) {
        return 0;
    }
    clean_buffer();
    if (ch == '1') {
        return 1;
    }
    
    return 0;
}

int read_stack_from_console(stack* s) {
    char* line = NULL;
    size_t capacity = 0;
    size_t length = 0;
    int ch;

    ch = getchar();

    while (ch != '\n' && ch != EOF) {
        if (length + 1 >= capacity) {
            size_t new_capacity;
            char* temp_line;

            if (capacity == 0) {
                new_capacity = BUFSIZ;
            } 
            else {
                new_capacity = capacity * 2;
            }

            temp_line = (char*)realloc(line, new_capacity);

            if (temp_line == NULL) {
                free(line);
                printf("Слишком много памяти выделено\n");
                return -1;
            }

            line = temp_line;
            capacity = new_capacity;
        }

        line[length] = (char)ch;
        length++;
        ch = getchar();
    }

    if (ch == EOF) {
        printf("Обнаружен EOF, программа завершается\n");
        free(line);
        return -1;
    }

    if (line == NULL) {
        printf("Ошибка! Пустой ввод\n");
        return 0;
    }

    line[length] = '\0';

    for (size_t i = 0; i < length; i++) {
        if (line[i] == ',') {
            line[i] = '.';
        }
    }

    clean_stack(s);

    int count = 0;
    char* ptr = line;

    while (*ptr != '\0') {
        while (*ptr == ' ' || *ptr == '\t') {
            ptr++;
        }
        if (*ptr == '\0') {
            break;
        }

        char* endptr = NULL;
        errno = 0;
        double value = strtod(ptr, &endptr);

        if (endptr == ptr) {
            printf("Ошибка! Введен недопустимый символ\n");
            clean_stack(s);
            free(line);
            return 0;
        }

        if (*endptr != ' ' && *endptr != '\t' && *endptr != '\0') {
            printf("Ошибка! Некорректная запись строки\n");
            clean_stack(s);
            free(line);
            return 0;
        }

        if (errno == ERANGE) {
            printf("Ошибка! Вы ввели слишком большое число\n");
            clean_stack(s);
            free(line);
            return 0;
        }

        push(s, value);
        count++;
        ptr = endptr;
    }

    free(line);

    if (count == 0) {
        printf("Ошибка! В введенной вами строке числа не обнаружены\n");
        return 0;
    }

    return count;
}

void print_and_restore_stack(stack* s) {
    stack temp_s;
    create_stack(&temp_s);
    double value;

    while (pop(s, &value)) {
        printf("%g ", value);
        push(&temp_s, value);
    }

    printf("\n");

    while (pop(&temp_s, &value)) {
        push(s, value);
    }
}

void run_interactive(char* file_name) {
    stack orig_stack;
    stack ins_stack;
    stack mrg_stack;

    create_stack(&orig_stack);
    create_stack(&ins_stack);
    create_stack(&mrg_stack);

    int count = 0;

    while (1) {
        printf("\n");
        printf("Введите последовательность чисел через пробел и нажмите Enter\n> ");
        count = read_stack_from_console(&orig_stack);
        if (count > 0) {
            break;
        }
        if (count == -1) {
            exit(0);
        }
    }

    copy_stack(&orig_stack, &ins_stack);
    copy_stack(&orig_stack, &mrg_stack);

    clock_t start_ins = clock();
    insertion_sort(&ins_stack);
    clock_t end_ins = clock();
    double time_ins = (double)(end_ins - start_ins) / CLOCKS_PER_SEC;

    clock_t start_mrg = clock();
    merge_sort(&mrg_stack);
    clock_t end_mrg = clock();
    double time_mrg = (double)(end_mrg - start_mrg) / CLOCKS_PER_SEC;

    printf("\n");
    printf("Отсортированный ряд (Прямое включение):");
    printf("\n");
    print_and_restore_stack(&ins_stack);

    printf("Отсортированный ряд (Слияние):");
    printf("\n");
    print_and_restore_stack(&mrg_stack);

    printf("\n");
    printf("Количество элементов: %d\n", count);
    printf("Время (Прямое включение): %.6f сек\n", time_ins);
    printf("Время (Слияние): %.6f сек\n", time_mrg);

    if (write_lines_in_file(file_name, &orig_stack, &ins_stack)) {
        printf("Исходный и отсортированный ряды сохранены в файл '%s'\n", file_name);
    } else {
        printf("Ошибка! не удалось открыть файл для записи\n");
    }

    clean_stack(&orig_stack);
    clean_stack(&ins_stack);
    clean_stack(&mrg_stack);
}

void run_benchmark(char* test_file) {
    stack base_stack;
    stack ins_stack;
    stack mrg_stack;

    create_stack(&base_stack);
    create_stack(&ins_stack);
    create_stack(&mrg_stack);

    int n = load_stack_from_file(test_file, &base_stack);

    if (n <= 0) {
        printf("Ошибка! Файл не найден\n");
        return;
    }

    copy_stack(&base_stack, &ins_stack);
    copy_stack(&base_stack, &mrg_stack);

    clock_t start_ins = clock();
    insertion_sort(&ins_stack);
    clock_t end_ins = clock();
    double time_ins = (double)(end_ins - start_ins) / CLOCKS_PER_SEC;

    clock_t start_mrg = clock();
    merge_sort(&mrg_stack);
    clock_t end_mrg = clock();
    double time_mrg = (double)(end_mrg - start_mrg) / CLOCKS_PER_SEC;

    printf("Количество элементов: %d\n", n);
    printf("Время (Прямое включение): %.6f сек\n", time_ins);
    printf("Время (Слияние): %.6f сек\n", time_mrg);

    clean_stack(&base_stack);
    clean_stack(&ins_stack);
    clean_stack(&mrg_stack);
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");

    char default_file[] = "result.txt";

    printf("Доступные режимы запуска:\n");
    printf("laba3.exe - интерактивный ввод ряда\n");
    printf("laba3.exe --file <имя> - показать сохранённые ряды из файла\n");
    printf("laba3.exe --bench <файл> - замер скорости сортировок\n\n");

    if (argc == 3 && strcmp(argv[1], "--file") == 0) {

        if (strlen(argv[2]) == 0) {
            printf("Ошибка! не указано имя файла\n");
            return 1;
        }

        printf("Содержимое файла '%s':\n", argv[2]);

        if (print_line_from_file(argv[2], stdout) == 0) {
            printf("Ошибка: файл не найден\n");
        }

        return 0;
    }

    if (argc == 3 && strcmp(argv[1], "--bench") == 0) {
        run_benchmark(argv[2]);
        return 0;
    }

    if (argc == 1) {
        int repeat;
        while (1) {
            run_interactive(default_file);

            repeat = end_program();
            if (repeat == 1) {
                continue;
            }
            break;
        }
        printf("Работа завершена.\n");
    } 

    else {
        printf("Ошибка: неверные аргументы командной строки!\n");
    }

    return 0;
}