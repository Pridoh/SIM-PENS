/*
 * main.c - Program utama SIM-PENS
 * Menyimpan array bersama, menyediakan fungsi input, dan menampilkan menu awal.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"

/* Definisi array global */
char namaPengguna[MAX_AKUN][30];
char kataSandi[MAX_AKUN][30];
char peranAkun[MAX_AKUN][15];
int statusBlokir[MAX_AKUN];
int gagalLogin[MAX_AKUN];
int jumlahAkun = 0;
int indeksAkunAktif = -1;

char nimMahasiswa[MAX_MAHASISWA][20];
char namaMahasiswa[MAX_MAHASISWA][50];
char jurusanMahasiswa[MAX_MAHASISWA][50];
int angkatanMahasiswa[MAX_MAHASISWA];
float ipMahasiswa[MAX_MAHASISWA];
int jumlahMahasiswa = 0;

char kodeMataKuliah[MAX_MATA_KULIAH][15];
char namaMataKuliah[MAX_MATA_KULIAH][50];
int sks[MAX_MATA_KULIAH];
int jumlahMataKuliah = 0;

char nimPemilikNilai[MAX_NILAI][20];
char kodeMataKuliahNilai[MAX_NILAI][15];
float kehadiran[MAX_NILAI];
float tugas[MAX_NILAI];
float uts[MAX_NILAI];
float uas[MAX_NILAI];
float nilaiAkhir[MAX_NILAI];
char nilaiHuruf[MAX_NILAI][3];
float bobotMutu[MAX_NILAI];
int jumlahNilai = 0;

/* Tampilan */
void bersihLayar(void) {
    system("cls");
}

void garis(int panjang, char karakter) {
    int posisi;
    for (posisi = 0; posisi < panjang; posisi++) {
        printf("%c", karakter);
    }
    printf("\n");
}

void judul(const char teks[]) {
    printf("\n");
    garis(60, '=');
    printf("  %s\n", teks);
    garis(60, '=');
}

void jeda(void) {
    char baris[256];

    bacaString("\nTekan Enter untuk melanjutkan...", baris, sizeof(baris));
}

/* %c membaca satu karakter, termasuk spasi dan Enter. */
void bacaString(const char petunjuk[], char hasil[], int kapasitas) {
    char karakter;
    int status, panjang, akhirTeks, terlaluPanjang, spasi;

    do {
        printf("%s", petunjuk);
        status = scanf("%c", &karakter);
        if (status != 1) {
            printf("\nInput berakhir. Program ditutup.\n");
            exit(0);
        }

        panjang = 0;
        akhirTeks = 0;
        terlaluPanjang = 0;
        while (status == 1 && karakter != '\n') {
            spasi = karakter == ' ' || karakter == '\t' || karakter == '\r';

            /* Lewati spasi di awal. Simpan spasi di tengah teks. */
            if (panjang > 0 || spasi == 0) {
                if (panjang < kapasitas - 1) {
                    hasil[panjang] = karakter;
                    panjang++;
                    if (spasi == 0) {
                        akhirTeks = panjang;
                    }
                } else if (spasi == 0) {
                    terlaluPanjang = 1;
                }
            }
            status = scanf("%c", &karakter);
        }

        /* Akhiri string sebelum spasi di ujung baris. */
        hasil[akhirTeks] = '\0';
        if (terlaluPanjang == 1) {
            printf("  [!] Maksimal %d karakter. Coba lagi.\n", kapasitas - 1);
        }
    } while (terlaluPanjang == 1);
}

void bacaStringWajib(const char petunjuk[], char hasil[], int kapasitas) {
    do {
        bacaString(petunjuk, hasil, kapasitas);
        if (hasil[0] == '\0') {
            printf("  [!] Input tidak boleh kosong.\n");
        }
    } while (hasil[0] == '\0');
}

static int bacaAngkaBulat(const char petunjuk[], int batasBawah, int batasAtas,
                          int bolehKosong, int nilaiLama) {
    char teks[256];
    int posisi, digit, nilai;

    while (1) {
        bacaString(petunjuk, teks, sizeof(teks));
        if (teks[0] == '\0' && bolehKosong == 1) {
            return nilaiLama;
        }

        nilai = 0;
        for (posisi = 0; teks[posisi] >= '0' && teks[posisi] <= '9'; posisi++) {
            digit = teks[posisi] - '0';

            /* Cek batas sebelum menambahkan digit baru. */
            if (nilai > batasAtas / 10 ||
                (nilai == batasAtas / 10 && digit > batasAtas % 10)) {
                break;
            }
            nilai = nilai * 10 + digit;
        }

        if (posisi > 0 && teks[posisi] == '\0' && nilai >= batasBawah) {
            return nilai;
        }
        printf("  [!] Masukkan angka bulat antara %d - %d.\n", batasBawah, batasAtas);
    }
}

int bacaBilanganBulat(const char petunjuk[], int batasBawah, int batasAtas) {
    return bacaAngkaBulat(petunjuk, batasBawah, batasAtas, 0, 0);
}

int bacaBilanganBulatEdit(const char petunjuk[], int nilaiLama, int batasBawah, int batasAtas) {
    return bacaAngkaBulat(petunjuk, batasBawah, batasAtas, 1, nilaiLama);
}

static float bacaAngkaDesimal(const char petunjuk[], float batasBawah, float batasAtas,
                              int bolehKosong, float nilaiLama) {
    char teks[256], karakter;
    int posisi, digit, adaPemisah, jumlahDigit;
    double nilai, tempatDesimal;

    while (1) {
        bacaString(petunjuk, teks, sizeof(teks));
        if (teks[0] == '\0' && bolehKosong == 1) {
            return nilaiLama;
        }

        nilai = 0.0;
        tempatDesimal = 0.1;
        adaPemisah = 0;
        jumlahDigit = 0;

        for (posisi = 0; teks[posisi] != '\0'; posisi++) {
            karakter = teks[posisi];
            if (karakter >= '0' && karakter <= '9') {
                digit = karakter - '0';
                jumlahDigit++;

                if (adaPemisah == 0) {
                    nilai = nilai * 10 + digit;
                } else {
                    nilai = nilai + digit * tempatDesimal;
                    tempatDesimal = tempatDesimal / 10;
                }
            } else if ((karakter == '.' || karakter == ',') && adaPemisah == 0) {
                adaPemisah = 1;
            } else {
                break;
            }

            if (nilai > batasAtas) {
                break;
            }
        }

        if (jumlahDigit > 0 && teks[posisi] == '\0' && nilai >= batasBawah) {
            return nilai;
        }
        printf("  [!] Masukkan angka antara %.0f - %.0f.\n", batasBawah, batasAtas);
    }
}

float bacaBilanganDesimal(const char petunjuk[], float batasBawah, float batasAtas) {
    return bacaAngkaDesimal(petunjuk, batasBawah, batasAtas, 0, 0.0f);
}

float bacaBilanganDesimalEdit(const char petunjuk[], float nilaiLama, float batasBawah, float batasAtas) {
    return bacaAngkaDesimal(petunjuk, batasBawah, batasAtas, 1, nilaiLama);
}

int konfirmasi(const char petunjuk[]) {
    char jawaban[256];

    bacaString(petunjuk, jawaban, sizeof(jawaban));
    return jawaban[0] == 'y' || jawaban[0] == 'Y';
}

static char hurufBesar(char huruf) {
    if (huruf >= 'a' && huruf <= 'z') {
        return huruf - 'a' + 'A';
    }
    return huruf;
}

void keHurufBesar(char teks[]) {
    int posisi;

    for (posisi = 0; teks[posisi] != '\0'; posisi++) {
        teks[posisi] = hurufBesar(teks[posisi]);
    }
}

/* Coba cocokkan kata kunci pada tiap posisi yang memungkinkan. */
int teksMengandung(const char teks[], const char kataKunci[]) {
    int awal, posisi;
    int panjangTeks = strlen(teks);
    int panjangKunci = strlen(kataKunci);

    for (awal = 0; awal <= panjangTeks - panjangKunci; awal++) {
        for (posisi = 0; posisi < panjangKunci; posisi++) {
            if (hurufBesar(teks[awal + posisi]) != hurufBesar(kataKunci[posisi])) {
                break;
            }
        }
        if (posisi == panjangKunci) {
            return 1;
        }
    }
    return 0;
}

/* Data contoh */
static void isiDataContoh(void) {
    int indeksMahasiswa;

    /* Mahasiswa */
    strcpy(nimMahasiswa[0], "242660001");
    strcpy(namaMahasiswa[0], "Ilham");
    strcpy(jurusanMahasiswa[0], "Informatika");
    angkatanMahasiswa[0] = 2024;

    strcpy(nimMahasiswa[1], "242660002");
    strcpy(namaMahasiswa[1], "Andi");
    strcpy(jurusanMahasiswa[1], "Informatika");
    angkatanMahasiswa[1] = 2024;

    strcpy(nimMahasiswa[2], "242660003");
    strcpy(namaMahasiswa[2], "Budi");
    strcpy(jurusanMahasiswa[2], "Informatika");
    angkatanMahasiswa[2] = 2024;
    jumlahMahasiswa = 3;
    for (indeksMahasiswa = 0; indeksMahasiswa < jumlahMahasiswa; indeksMahasiswa++) {
        /* Kata sandi awal akun contoh adalah NIM. */
        tambahAkun(nimMahasiswa[indeksMahasiswa], nimMahasiswa[indeksMahasiswa], "mahasiswa");
    }

    /* Mata kuliah */
    strcpy(kodeMataKuliah[0], "DSP");
    strcpy(namaMataKuliah[0], "Dasar Pemrograman");
    sks[0] = 3;

    strcpy(kodeMataKuliah[1], "MTK");
    strcpy(namaMataKuliah[1], "Matematika");
    sks[1] = 2;

    strcpy(kodeMataKuliah[2], "LGD");
    strcpy(namaMataKuliah[2], "Logika Digital");
    sks[2] = 2;

    strcpy(kodeMataKuliah[3], "BIG");
    strcpy(namaMataKuliah[3], "Bahasa Inggris");
    sks[3] = 2;
    jumlahMataKuliah = 4;

    /* Nilai: nim, kode, kehadiran, tugas, uts, uas */
    simpanNilai("242660001", "DSP", 90, 85, 80, 90);
    simpanNilai("242660001", "MTK", 85, 80, 75, 80);
    simpanNilai("242660001", "LGD", 80, 80, 70, 78);
    simpanNilai("242660001", "BIG", 95, 90, 85, 88);
    simpanNilai("242660002", "DSP", 100, 95, 90, 95);
    simpanNilai("242660002", "MTK", 90, 90, 88, 92);
    simpanNilai("242660002", "LGD", 95, 90, 85, 90);
    simpanNilai("242660002", "BIG", 90, 88, 90, 92);
    simpanNilai("242660003", "DSP", 80, 75, 70, 72);
    simpanNilai("242660003", "MTK", 70, 65, 60, 55);
    simpanNilai("242660003", "LGD", 85, 80, 78, 80);
    simpanNilai("242660003", "BIG", 75, 70, 65, 60);
}

/* Program utama */
int main(void) {
    int pilihanMenu;

    /* akun dosen bawaan */
    tambahAkun("dosen", "dosen123", "dosen");

    isiDataContoh();

    do {
        judul("SIM-PENS | Sistem Informasi Penilaian Mahasiswa");
        printf("  Mata Kuliah Dasar Pemrograman (Bahasa C)\n\n");
        printf("  1. Login\n");
        printf("  0. Keluar\n\n");
        pilihanMenu = bacaBilanganBulat("Pilih menu: ", 0, 1);

        switch (pilihanMenu) {
            case 1:
                login();
                break;
            case 0:
                printf("\nTerima kasih telah menggunakan SIM-PENS.\n");
                break;
        }
    } while (pilihanMenu != 0);

    return 0;
}
