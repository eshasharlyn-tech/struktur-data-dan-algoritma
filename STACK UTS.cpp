#include <iostream>
#include <string>
using namespace std;

#define MAXSIZE 5  // kapasitas stack: hanya muat 5 data (ubah angka ini kalau ingin lebih besar)

class STACK_ARRAY {
    int stack[MAXSIZE];  // array penyimpan data
    int Top;             // posisi data paling atas, -1 berarti kosong

public:
    STACK_ARRAY() { Top = -1; }

    bool isFull()  { return Top == MAXSIZE - 1; }
    bool isEmpty() { return Top == -1; }
    int  jumlah()  { return Top + 1; }       // banyak data yang sedang tersimpan
    int  kapasitas() { return MAXSIZE; }

    // PUSH: taruh data di paling atas. Gagal (false) kalau stack penuh
    bool push(int item) {
        if (isFull()) return false;
        stack[++Top] = item;
        return true;
    }

    // POP: ambil data paling atas. Gagal (false) kalau stack kosong
    bool pop(int &item) {
        if (isEmpty()) return false;
        item = stack[Top--];
        return true;
    }

    // TRAVERSE: tampilkan isi stack dari atas ke bawah
    void traverse() {
        cout << "\nKapasitas: " << jumlah() << "/" << kapasitas() << " terisi";
        if (isEmpty())
            cout << "\nStack kosong\n";
        else {
            cout << "\nIsi stack (atas ke bawah):\n";
            for (int i = Top; i >= 0; i--) {
                cout << " " << stack[i];
                if (i == Top) cout << "   <- Top";
                cout << "\n";
            }
        }
    }

    // Menampilkan isi stack dalam satu baris (bawah -> atas), dipakai untuk uraian postfix
    void tampilRingkas() {
        cout << "[";
        for (int i = 0; i <= Top; i++) {
            cout << stack[i];
            if (i < Top) cout << ", ";
        }
        cout << "]  (terisi " << jumlah() << "/" << kapasitas() << ")";
    }

    // Operator: + - * / % ^   (uraian setiap langkah ditampilkan)
    bool Hitung_Operator(string ops) {
        int a, b, temp;
        int langkah = 0;

        cout << "\nKapasitas stack : " << kapasitas() << " data";
        cout << "\nStack awal      : "; tampilRingkas();
        cout << "\nOperator        : " << ops;
        cout << "\n\nUraian langkah:\n";

        for (int i = 0; i < (int)ops.length(); i++) {
            char c = ops[i];
            langkah++;

            if (c != '+' && c != '-' && c != '*' && c != '/' && c != '%' && c != '^') {
                cout << "\nLangkah " << langkah << ": karakter '" << c << "' bukan operator aritmatika"
                     << " (angka dimasukkan lewat menu Push)";
                return false;
            }
            // butuh minimal 2 angka; dicek SEBELUM pop supaya isi stack tidak rusak
            if (jumlah() < 2) {
                cout << "\nLangkah " << langkah << ": operator '" << c << "' butuh 2 angka, "
                     << "stack baru berisi " << jumlah() << " (angka kurang)";
                return false;
            }
            // lihat dulu a (paling atas) dan b (di bawahnya) untuk validasi
            a = stack[Top];
            b = stack[Top - 1];
            if ((c == '/' || c == '%') && a == 0) {
                cout << "\nLangkah " << langkah << ": " << b << " " << c << " 0 -> tidak bisa (pembagian dengan nol)";
                return false;
            }
            if (c == '^' && a < 0) {
                cout << "\nLangkah " << langkah << ": pangkat negatif tidak didukung";
                return false;
            }

            pop(a);
            pop(b);
            cout << "\nLangkah " << langkah << ": operator '" << c << "' -> POP " << a << " lalu POP " << b;
            switch (c) {
                case '+': temp = b + a; break;
                case '-': temp = b - a; break;
                case '*': temp = b * a; break;
                case '/': temp = b / a; break;
                case '%': temp = b % a; break;
                case '^':
                    temp = 1;
                    for (int k = 0; k < a; k++) temp *= b;
                    break;
            }
            cout << "\n          hitung: " << b << " " << c << " " << a << " = " << temp << " -> PUSH " << temp;
            push(temp);  // pasti muat, karena 2 data baru saja diambil
            cout << "\n          stack: "; tampilRingkas();
        }

        cout << "\n\nSelesai -> hasil = data paling atas stack = " << stack[Top];
        return true;
    }
};

// Uji LIFO: data di-push berurutan, lalu di-pop.
// Kalau urutan keluarnya terbalik dari urutan masuknya, berarti LIFO.
void Uji_LIFO() {
    STACK_ARRAY s;
    int masuk[3], keluar[3];

    cout << "\nMasukkan 3 angka (pisahkan dengan spasi): ";
    cin >> masuk[0] >> masuk[1] >> masuk[2];

    cout << "\nUrutan PUSH (masuk) : ";
    for (int i = 0; i < 3; i++) {
        s.push(masuk[i]);
        cout << masuk[i] << " ";
    }

    cout << "\nUrutan POP (keluar) : ";
    for (int i = 0; i < 3; i++) {
        s.pop(keluar[i]);
        cout << keluar[i] << " ";
    }

    bool lifo = true;
    for (int i = 0; i < 3; i++)
        if (keluar[i] != masuk[2 - i]) lifo = false;

    if (lifo)
        cout << "\n\nHasil uji: SESUAI LIFO (terakhir masuk, pertama keluar)\n";
    else
        cout << "\n\nHasil uji: TIDAK SESUAI LIFO\n";
}

// Menu Postfix Evaluation: memakai stack utama, jadi angkanya sama dengan yang di-Push lewat menu 1
void Menu_Postfix(STACK_ARRAY &st) {
    string ops;

    cout << "\n====================================";
    cout << "\n        POSTFIX EVALUATION";
    cout << "\n====================================";
    cout << "\nKapasitas stack: " << st.kapasitas() << " data";
    cout << "\nIsi stack sekarang: "; st.tampilRingkas();

    if (st.jumlah() < 2) {
        cout << "\n\nButuh minimal 2 angka di stack. Isi dulu lewat menu 1 (Push).\n";
        return;
    }

    cout << "\n\nAngka diambil dari stack di atas (hasil Push/Pop kamu).";
    cout << "\nOperator: + - * / % ^   (contoh: ketik *+ untuk kali lalu tambah)";
    cout << "\nMasukkan operator: ";
    cin >> ops;

    if (st.Hitung_Operator(ops))
        cout << "\nHasil sudah tersimpan di puncak stack (lihat menu 3).\n";
    else
        cout << "\nPerhitungan dihentikan.\n";
}

int main() {
    STACK_ARRAY st;
    int pilih, data;

    do {
        cout << "\n====================================";
        cout << "\n        STACK (LIFO) DENGAN ARRAY";
        cout << "\n====================================\n";
        cout << "1. Push (taruh data)\n";
        cout << "2. Pop (ambil data)\n";
        cout << "3. Tampilkan isi stack\n";
        cout << "4. Uji mekanisme LIFO\n";
        cout << "5. Postfix Evaluation (Stack)\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                // cek penuh DULU, sebelum meminta angka
                if (st.isFull()) {
                    cout << "\nStack penuh (overflow)! Kapasitas " << st.kapasitas()
                         << "/" << st.kapasitas() << " sudah terisi, pop dulu sebelum push.\n";
                } else {
                    cout << "\nMasukkan angka: ";
                    cin >> data;
                    st.push(data);
                    cout << data << " berhasil di-push (terisi " << st.jumlah() << "/" << st.kapasitas() << ")\n";
                }
                break;
            case 2:
                if (st.pop(data)) cout << "\nData yang di-pop = " << data << "\n";
                else cout << "\nStack kosong (underflow)\n";
                break;
            case 3:
                st.traverse();
                break;
            case 4:
                Uji_LIFO();
                break;
            case 5:
                Menu_Postfix(st);
                break;
            case 0:
                cout << "\nProgram selesai.\n";
                break;
            default:
                cout << "\nPilihan tidak valid\n";
        }
    } while (pilih != 0);

    return 0;
}
