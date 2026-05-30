#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ============================================================
   KONSTANTA & KONFIGURASI
   ============================================================ */
#define DATA_SIZE     1000      /* jumlah integer untuk sorting dasar  */
#define MAX_WORDS     500000    /* maks kata yang dibaca dari file      */
#define MAX_WORD_LEN  100       /* panjang maks satu kata              */
#define PREVIEW       10        /* jumlah data yang ditampilkan        */
#define DATASET_FILE  "dataset.txt"

/* ============================================================
   UTILITAS UMUM
   ============================================================ */
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause_screen() {
    printf("\nTekan Enter untuk kembali...");
    while (getchar() != '\n');
    getchar();
}

/* ============================================================
   SHUFFLE
   ============================================================ */
/* Fisher-Yates shuffle untuk integer */
void shuffle_int(int arr[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
}

/* Fisher-Yates shuffle untuk string */
void shuffle_str(char arr[][MAX_WORD_LEN], int n) {
    char tmp[MAX_WORD_LEN];
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        strcpy(tmp, arr[i]);
        strcpy(arr[i], arr[j]);
        strcpy(arr[j], tmp);
    }
}

/* ============================================================
   TAMPILAN DATA
   ============================================================ */
void print_int_preview(int arr[], int n, const char *label) {
    printf("\n%s (%d data pertama):\n", label, PREVIEW);
    int show = (n < PREVIEW) ? n : PREVIEW;
    for (int i = 0; i < show; i++)
        printf("%d ", arr[i]);
    printf("...\n");
}

void print_str_preview(char arr[][MAX_WORD_LEN], int n, const char *label) {
    printf("\n%s (%d kata pertama):\n", label, PREVIEW);
    int show = (n < PREVIEW) ? n : PREVIEW;
    for (int i = 0; i < show; i++)
        printf("%s ", arr[i]);
    printf("...\n");
}

/* ============================================================
   SORTING DASAR — INTEGER
   ============================================================ */

/* --- Bubble Sort --- */
void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) break; /* optimasi: early exit */
    }
}

/* --- Insertion Sort --- */
void insertion_sort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

/* --- Selection Sort --- */
void selection_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[min_idx]) min_idx = j;
        if (min_idx != i) {
            int tmp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = tmp;
        }
    }
}

/* ============================================================
   ADVANCE SORTING — STRING
   ============================================================ */

/* --- Merge Sort (string) --- */
void merge_str(char arr[][MAX_WORD_LEN], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    char (*L)[MAX_WORD_LEN] = malloc(n1 * MAX_WORD_LEN);
    char (*R)[MAX_WORD_LEN] = malloc(n2 * MAX_WORD_LEN);
    if (!L || !R) { free(L); free(R); return; }

    for (int i = 0; i < n1; i++) strcpy(L[i], arr[l + i]);
    for (int i = 0; i < n2; i++) strcpy(R[i], arr[m + 1 + i]);

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (strcmp(L[i], R[j]) <= 0) strcpy(arr[k++], L[i++]);
        else                          strcpy(arr[k++], R[j++]);
    }
    while (i < n1) strcpy(arr[k++], L[i++]);
    while (j < n2) strcpy(arr[k++], R[j++]);

    free(L);
    free(R);
}

void merge_sort_str(char arr[][MAX_WORD_LEN], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort_str(arr, l, m);
        merge_sort_str(arr, m + 1, r);
        merge_str(arr, l, m, r);
    }
}

/* --- Quick Sort (string) --- */
int partition_str(char arr[][MAX_WORD_LEN], int low, int high) {
    char pivot[MAX_WORD_LEN];
    strcpy(pivot, arr[high]);
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (strcmp(arr[j], pivot) <= 0) {
            i++;
            char tmp[MAX_WORD_LEN];
            strcpy(tmp, arr[i]);
            strcpy(arr[i], arr[j]);
            strcpy(arr[j], tmp);
        }
    }
    char tmp[MAX_WORD_LEN];
    strcpy(tmp, arr[i + 1]);
    strcpy(arr[i + 1], arr[high]);
    strcpy(arr[high], tmp);
    return i + 1;
}

void quick_sort_str(char arr[][MAX_WORD_LEN], int low, int high) {
    if (low < high) {
        int pi = partition_str(arr, low, high);
        quick_sort_str(arr, low, pi - 1);
        quick_sort_str(arr, pi + 1, high);
    }
}

/* --- Shell Sort (string) --- */
void shell_sort_str(char arr[][MAX_WORD_LEN], int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            char tmp[MAX_WORD_LEN];
            strcpy(tmp, arr[i]);
            int j;
            for (j = i; j >= gap && strcmp(arr[j - gap], tmp) > 0; j -= gap)
                strcpy(arr[j], arr[j - gap]);
            strcpy(arr[j], tmp);
        }
    }
}

/* ============================================================
   BACA DATASET KATA
   ============================================================ */
int load_words(char arr[][MAX_WORD_LEN]) {
    FILE *fp = fopen(DATASET_FILE, "r");
    if (!fp) {
        printf("\n[ERROR] File '%s' tidak ditemukan.\n", DATASET_FILE);
        printf("Pastikan file dataset berada di folder yang sama dengan program.\n");
        return -1;
    }
    int count = 0;
    while (count < MAX_WORDS && fscanf(fp, "%99s", arr[count]) == 1)
        count++;
    fclose(fp);
    printf("[INFO] Berhasil membaca %d kata dari dataset.\n", count);
    return count;
}

/* ============================================================
   HELPER: salin array integer
   ============================================================ */
void copy_int(int dst[], int src[], int n) {
    memcpy(dst, src, n * sizeof(int));
}

/* ============================================================
   RUNNER: SORTING DASAR
   ============================================================ */
void run_basic_sort(int choice) {
    /* generate 1000 data random */
    int original[DATA_SIZE], arr[DATA_SIZE];
    srand((unsigned)time(NULL));
    for (int i = 0; i < DATA_SIZE; i++)
        original[i] = rand() % 10000 + 1;

    /* shuffle sebelum sorting */
    copy_int(arr, original, DATA_SIZE);
