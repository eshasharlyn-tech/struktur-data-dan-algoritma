#include <stdio.h>

#define MAX 30

void tampil(int arr[], int low, int up)
{
    for (int i = low; i <= up; i++)
        printf("%d ", arr[i]);
}

void quick(int arr[], int low, int up)
{
    if (low >= up)   
        return;

    int pivot = arr[low];   /* pivot = elemen pertama sub-list */
    int left = low;
    int right = up;

    while (left < right)
    {
        /* geser right ke kiri selama elemen >= pivot */
        while (left < right && arr[right] >= pivot)
            right--;
        arr[left] = arr[right];

        /* geser left ke kanan selama elemen <= pivot */
        while (left < right && arr[left] <= pivot)
            left++;
        arr[right] = arr[left];
    }
    arr[left] = pivot;      /* pivot sudah di posisi akhirnya */

    printf("\nSublist [%d..%d], pivot %d di indeks %d -> ", low, up, pivot, left);
    tampil(arr, low, up);

    quick(arr, low, left - 1);   /* urutkan bagian kiri */
    quick(arr, left    + 1, up);    /* urutkan bagian kanan */
}

int main()
{
    int array[MAX], n;				

    printf("Masukkan jumlah elemen: ");
    scanf("%d", &n);					

    for (int i = 0; i < n; i++)
    {
        printf("Masukkan elemen %d: ", i + 1);
        scanf("%d", &array[i]);
    }

    printf("\nList sebelum diurutkan:\n");
    tampil(array, 0, n - 1);

    quick(array, 0, n - 1);

    printf("\n\nList setelah diurutkan:\n");
    tampil(array, 0, n - 1);
    printf("\n");

    return 0;
}
