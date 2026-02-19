// Number Cruncher — C Practice Exercise
// Build: make run SRC=number_cruncher.c

#include <stdio.h>

#define MAX_NUMS 50

// --- Helper functions ---

int is_prime(int n)
{
    if (n < 2)
        return 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

static void swap(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

// --- Display functions ---

void print_summary(const int arr[], int size)
{
    if (size == 0) {
        printf("Array is empty.\n");
        return;
    }
    int min = arr[0];
    int max = arr[0];
    int sum = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] < min)
            min = arr[i];
        if (arr[i] > max)
            max = arr[i];
        sum += arr[i];
    }
    printf("Min: %d, Max: %d, Sum: %d, Mean: %.2f\n", min, max, sum, (float)sum / size);
}

void print_array(const int arr[], int size)
{
    if (size == 0) {
        printf("Array is empty.\n");
        return;
    }
    printf("[");
    for (int i = 0; i < size; i++) {
        if (i > 0)
            printf(", ");
        printf("%d", arr[i]);
    }
    printf("]\n");
}

void print_even_odd(const int arr[], int size)
{
    if (size == 0) {
        printf("Array is empty.\n");
        return;
    }
    int even_count = 0;
    int odd_count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] % 2 == 0)
            even_count++;
        else
            odd_count++;
    }
    printf("Even (%d):", even_count);
    for (int i = 0; i < size; i++) {
        if (arr[i] % 2 == 0)
            printf(" %d", arr[i]);
    }
    printf("\nOdd (%d):", odd_count);
    for (int i = 0; i < size; i++) {
        if (arr[i] % 2 != 0)
            printf(" %d", arr[i]);
    }
    printf("\n");
}

void print_primes(const int arr[], int size)
{
    if (size == 0) {
        printf("Array is empty.\n");
        return;
    }
    printf("Primes:");
    int found = 0;
    for (int i = 0; i < size; i++) {
        if (is_prime(arr[i])) {
            printf(" %d", arr[i]);
            found = 1;
        }
    }
    if (!found)
        printf(" none");
    printf("\n");
}

void print_histogram(const int arr[], int size)
{
    if (size == 0) {
        printf("Array is empty.\n");
        return;
    }

    // Step 1: find max value for column width
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max)
            max = arr[i];
    }

    // Step 2: count digits of max value
    int width = 1;
    int tmp = max;
    while (tmp >= 10) {
        width++;
        tmp /= 10;
    }

    // Step 3: print bars
    for (int i = 0; i < size; i++) {
        printf("%*d | ", width, arr[i]);
        for (int j = 0; j < arr[i]; j++)
            printf("#");
        printf("\n");
    }
}

// --- Mutating functions ---

void bubble_sort(int arr[], int size)
{
    int swapped = 1;
    int end = size;
    while (swapped) {
        swapped = 0;
        for (int i = 1; i < end; i++) {
            if (arr[i - 1] > arr[i]) {
                swap(&arr[i - 1], &arr[i]);
                swapped = 1;
            }
        }
        end--;
    }
}

void reverse_arr(int arr[], int size)
{
    for (int i = 0; i < size / 2; i++)
        swap(&arr[i], &arr[size - 1 - i]);
}

// --- Menu ---

static void print_menu(void)
{
    printf("\n=== Number Cruncher ===\n"
           "1: Summary\n"
           "2: Even/Odd breakdown\n"
           "3: Prime finder\n"
           "4: Histogram\n"
           "5: Sort ascending\n"
           "6: Reverse\n"
           "7: Show array\n"
           "0: Quit\n"
           "Enter action: ");
    fflush(stdout);
}

int main(void)
{
    int nums[MAX_NUMS];
    int count = 0;

    // --- Input phase ---
    printf("Number Cruncher — ready to go.\n");
    printf("Enter numbers (-1 to stop, max %d):\n", MAX_NUMS);
    do {
        printf("[%d]: ", count);
        fflush(stdout);
        int val;
        if (scanf("%d", &val) != 1 || val == -1)
            break;
        nums[count++] = val;
    } while (count < MAX_NUMS);
    printf("Entered %d numbers.\n", count);

    // --- Menu phase ---
    int choice = -1;
    do {
        print_menu();
        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {
        case 1:
            print_summary(nums, count);
            break;
        case 2:
            print_even_odd(nums, count);
            break;
        case 3:
            print_primes(nums, count);
            break;
        case 4:
            print_histogram(nums, count);
            break;
        case 5:
            bubble_sort(nums, count);
            printf("Sorted.\n");
            break;
        case 6:
            reverse_arr(nums, count);
            printf("Reversed.\n");
            break;
        case 7:
            print_array(nums, count);
            break;
        case 0:
            break;
        default:
            printf("Invalid option.\n");
        }
    } while (choice != 0);

    printf("Bye.\n");
    return 0;
}
