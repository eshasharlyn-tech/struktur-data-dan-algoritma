#include <stdio.h>

#define MAKS 10

int adj[MAKS][MAKS];     /* tabel ketetanggaan */
int warna[MAKS];         /* warna tiap simpul (-1 = belum diwarnai) */
char nama[MAKS][20];     /* nama warna yang diinput */
int n, m, jumlahWarna;

/* ========== BAGIAN 1: INPUT DATA ========== */
void inputData() {
    int i, a, b;

    printf("Jumlah simpul (maksimum 10): ");
    scanf("%d", &n);

    printf("Jumlah sisi: ");
    scanf("%d", &m);

    for (i = 0; i < m; i++) {
        printf("Sisi ke-%d: ", i + 1);
        scanf("%d %d", &a, &b);
        adj[a][b] = 1;
        adj[b][a] = 1;
    }

    printf("Jumlah warna yang tersedia: ");
    scanf("%d", &jumlahWarna);

    for (i = 0; i < jumlahWarna; i++) {
        printf("Nama warna ke-%d: ", i + 1);
        scanf("%s", nama[i]);
    }
}

/* ========== BAGIAN 2: PEWARNAAN & OUTPUT ========== */
int bolehPakai(int simpul, int c) {
    int j;
    for (j = 0; j < n; j++) {
        if (adj[simpul][j] == 1 && warna[j] == c)
            return 0;
    }
    return 1;
}

void mewarnai() {
    int i, c;

    for (i = 0; i < n; i++)
        warna[i] = -1;

    for (i = 0; i < n; i++) {
        for (c = 0; c < jumlahWarna; c++) {
            if (bolehPakai(i, c)) {
                warna[i] = c;
                break;
            }
        }
    }
}

int main() {
    int i;

    inputData();
    mewarnai();

    printf("\nHasil pewarnaan:\n");
    for (i = 0; i < n; i++) {
        if (warna[i] == -1)
            printf("Simpul %d = warna kurang\n", i);
        else
            printf("Simpul %d = %s\n", i, nama[warna[i]]);
    }
    return 0;
}
