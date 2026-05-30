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
