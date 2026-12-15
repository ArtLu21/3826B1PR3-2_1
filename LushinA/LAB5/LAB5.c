#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NAME_LEN 33
#define MAX_ITEMS 50

typedef struct {
    char full_name[NAME_LEN];
    int years;
} Human;

int load_from_file(char* filename, Human list[]);
void save_to_file(char* filename, Human list[], int size);
void print_list(Human list[], int size);
void create_default_file(char* filename);
void selection_sort(Human list[], int size, int is_desc);
void hoare_quicksort(Human list[], int left, int right, int is_desc);

int main() {
    Human records[MAX_ITEMS];
    char* input_path = "People_in.txt";
    char* output_path = "People_out.txt";

    FILE* f = fopen(input_path, "r");
    if (!f) {
        create_default_file(input_path);
    }
    else {
        fclose(f);
    }

    int repeat = 1;
    while (repeat == 1) {
        int n = load_from_file(input_path, records);
        if (n < 10 || n > MAX_ITEMS) {
            printf("Error: file must contain from 10 to 50 records.\n");
            return 1;
        }

        int method;
        printf("\nSelect sorting algorithm:\n");
        printf("1 - Selection sort\n");
        printf("2 - Quick sort (Hoare)\n");
        printf("Choice: ");
        scanf("%d", &method);
        while (getchar() != '\n');
        while (method != 1 && method != 2) {
            printf("Invalid input. Enter 1 or 2: ");
            scanf("%d", &method);
            while (getchar() != '\n');
        }

        int direction;
        printf("\nSelect sorting order:\n");
        printf("1 - Ascending\n");
        printf("2 - Descending\n");
        printf("Choice: ");
        scanf("%d", &direction);
        while (getchar() != '\n');
        while (direction != 1 && direction != 2) {
            printf("Invalid input. Enter 1 or 2: ");
            scanf("%d", &direction);
            while (getchar() != '\n');
        }

        int is_desc = (direction == 2);

        clock_t start = clock();
        if (method == 1) {
            selection_sort(records, n, is_desc);
        }
        else {
            hoare_quicksort(records, 0, n - 1, is_desc);
        }
        clock_t end = clock();
        double elapsed = (double)(end - start) / CLOCKS_PER_SEC;

        printf("\nResult:\n");
        print_list(records, n);
        printf("\nSorting time: %.6f sec\n", elapsed);

        save_to_file(output_path, records, n);

        printf("\nRun again with another method? (1 - yes, 0 - no): ");
        scanf("%d", &repeat);
        while (getchar() != '\n');
    }

    system("pause");
    return 0;
}

void create_default_file(char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) return;
    fprintf(fp, "Vladimir 38\nAlex 23\nDen 85\nOlga 15\nElena 33\n");
    fprintf(fp, "Andrey 16\nDanil 27\nPetr 64\nMaria 19\nPavel 41\n");
    fprintf(fp, "Varvara 12\nKsenia 29\n");
    fclose(fp);
}

int load_from_file(char* filename, Human list[]) {
    FILE* fp = fopen(filename, "r");
    if (!fp) return 0;

    int i = 0;
    while (i < MAX_ITEMS && fscanf(fp, "%32s %d", list[i].full_name, &list[i].years) == 2) {
        i++;
    }
    fclose(fp);
    return i;
}

void save_to_file(char* filename, Human list[], int size) {
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        printf("Failed to open output file.\n");
        return;
    }
    for (int i = 0; i < size; i++) {
        fprintf(fp, "%s %d\n", list[i].full_name, list[i].years);
    }
    fclose(fp);
    printf("Saved to %s\n", filename);
}

void print_list(Human list[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%s %d\n", list[i].full_name, list[i].years);
    }
}

void selection_sort(Human list[], int size, int is_desc) {
    // сортировка выборои
    for (int i = 0; i < size - 1; i++) {
        int best = i;
        for (int j = i + 1; j < size; j++) {
            int better;
            if (is_desc) {
                better = (list[j].years > list[best].years);
            }
            else {
                better = (list[j].years < list[best].years);
            }
            if (better) {
                best = j;
            }
        }
        if (best != i) {
            Human tmp = list[i];
            list[i] = list[best];
            list[best] = tmp;
        }
    }
}

void hoare_quicksort(Human list[], int left, int right, int is_desc) {
    //сортировка Хоара
    if (left >= right) return;

    int pivot = list[(left + right) / 2].years;
    int i = left;
    int j = right;

    while (i <= j) {
        while (1) {
            if (is_desc) {
                if (pivot < list[i].years) i++;
                else break;
            }
            else {
                if (pivot > list[i].years) i++;
                else break;
            }
        }
        while (1) {
            if (is_desc) {
                if (list[j].years < pivot) j--;
                else break;
            }
            else {
                if (list[j].years > pivot) j--;
                else break;
            }
        }

        if (i <= j) {
            Human tmp = list[i];
            list[i] = list[j];
            list[j] = tmp;
            i++;
            j--;
        }
    }

    if (left < j) hoare_quicksort(list, left, j, is_desc);
    if (i < right) hoare_quicksort(list, i, right, is_desc);
}