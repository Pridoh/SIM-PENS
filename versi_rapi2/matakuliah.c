/*
 * matakuliah.c - Pengelolaan data mata kuliah (Anggota 2)
 * Kode, nama, dan SKS memakai indeks yang sama.
 */
#include <stdio.h>
#include <string.h>
#include "data.h"

/* Mengembalikan indeks mata kuliah dengan kode tertentu, atau -1 jika tidak ada.
 * Perbandingan tidak membedakan huruf besar/kecil. */
int cariIndeksMataKuliah(const char kode[]) {
    char kodeBesar[15];
    int indeksMataKuliah;

    if (strlen(kode) >= sizeof(kodeBesar)) {
        return -1;
    }

    strcpy(kodeBesar, kode);
    keHurufBesar(kodeBesar);
    for (indeksMataKuliah = 0; indeksMataKuliah < jumlahMataKuliah; indeksMataKuliah++) {
        if (strcmp(kodeMataKuliah[indeksMataKuliah], kodeBesar) == 0) {
            return indeksMataKuliah;
        }
    }
    return -1;
}

/* Tambah mata kuliah dengan kode unik. */
void tambahMataKuliah(void) {
    char kodeBaru[15], namaBaru[50];
    int sksBaru;

    if (jumlahMataKuliah >= MAX_MATA_KULIAH) {
        printf("Data penuh! Maksimal %d mata kuliah.\n", MAX_MATA_KULIAH);
        return;
    }

    bacaStringWajib("Kode Mata Kuliah : ", kodeBaru, sizeof(kodeBaru));
    keHurufBesar(kodeBaru);
    if (cariIndeksMataKuliah(kodeBaru) != -1) {
        printf("Gagal: Kode %s sudah terdaftar (duplikat).\n", kodeBaru);
        return;
    }
    bacaStringWajib("Nama Mata Kuliah : ", namaBaru, sizeof(namaBaru));
    sksBaru = bacaBilanganBulat("Jumlah SKS (1-6)  : ", 1, 6);

    strcpy(kodeMataKuliah[jumlahMataKuliah], kodeBaru);
    strcpy(namaMataKuliah[jumlahMataKuliah], namaBaru);
    sks[jumlahMataKuliah] = sksBaru;
    jumlahMataKuliah++;

    printf("Mata kuliah berhasil ditambahkan.\n");
}

/* Tampilkan seluruh mata kuliah. */
void tampilMataKuliah(void) {
    int indeksMataKuliah, totalSks = 0;
    if (jumlahMataKuliah == 0) {
        printf("Belum ada data mata kuliah.\n");
        return;
    }
    printf("\n");
    printf("+-----+------------+--------------------------------+-----+\n");
    printf("| %-3s | %-10s | %-30s | %-3s |\n", "No", "Kode", "Nama Mata Kuliah", "SKS");
    printf("+-----+------------+--------------------------------+-----+\n");
    for (indeksMataKuliah = 0; indeksMataKuliah < jumlahMataKuliah; indeksMataKuliah++) {
        printf("| %-3d | %-10.10s | %-30.30s | %-3d |\n",
               indeksMataKuliah + 1, kodeMataKuliah[indeksMataKuliah], namaMataKuliah[indeksMataKuliah], sks[indeksMataKuliah]);
        totalSks += sks[indeksMataKuliah];
    }
    printf("+-----+------------+--------------------------------+-----+\n");
    printf("Total: %d mata kuliah, %d SKS\n", jumlahMataKuliah, totalSks);
}

/* Tampilan mata kuliah untuk mahasiswa: semua matkul + status nilainya. */
void tampilMataKuliahMahasiswa(int indeksMahasiswa) {
    int indeksMataKuliah, indeksNilai, totalSks = 0, sksDinilai = 0;

    if (indeksMahasiswa < 0 || indeksMahasiswa >= jumlahMahasiswa) {
        printf("  [!] Data mahasiswa tidak ditemukan.\n");
        return;
    }
    if (jumlahMataKuliah == 0) {
        printf("  Belum ada data mata kuliah.\n");
        return;
    }

    garis(79, '=');
    printf("%-6s %-34s %4s  %s\n", "Kode", "Nama Mata Kuliah", "SKS", "Status");
    garis(79, '-');
    for (indeksMataKuliah = 0; indeksMataKuliah < jumlahMataKuliah; indeksMataKuliah++) {
        totalSks += sks[indeksMataKuliah];
        indeksNilai = cariIndeksNilai(nimMahasiswa[indeksMahasiswa], kodeMataKuliah[indeksMataKuliah]);
        if (indeksNilai != -1) {
            printf("%-6.6s %-34.34s %4d  Sudah dinilai - NA %.2f (%s)\n",
                   kodeMataKuliah[indeksMataKuliah], namaMataKuliah[indeksMataKuliah], sks[indeksMataKuliah], nilaiAkhir[indeksNilai], nilaiHuruf[indeksNilai]);
            sksDinilai += sks[indeksMataKuliah];
        } else {
            printf("%-6.6s %-34.34s %4d  Belum ada nilai\n",
                   kodeMataKuliah[indeksMataKuliah], namaMataKuliah[indeksMataKuliah], sks[indeksMataKuliah]);
        }
    }
    garis(79, '=');
    printf("  Total SKS sudah dinilai : %d dari %d\n", sksDinilai, totalSks);
}

/* Cari mata kuliah berdasarkan kode atau nama */
void cariMataKuliah(void) {
    int pilihanMenu, indeksMataKuliah, jumlahDitemukan = 0;
    char kataKunci[50];

    printf("Cari berdasarkan:\n 1. Kode\n 2. Nama\n");
    pilihanMenu = bacaBilanganBulat("Pilihan : ", 1, 2);

    if (pilihanMenu == 1) {
        bacaStringWajib("Masukkan kode : ", kataKunci, sizeof(kataKunci));
        keHurufBesar(kataKunci);
        indeksMataKuliah = cariIndeksMataKuliah(kataKunci);
        if (indeksMataKuliah == -1) {
            printf("Mata kuliah dengan kode %s tidak ditemukan.\n", kataKunci);
        } else {
            printf("Ditemukan: %s - %s (%d SKS)\n", kodeMataKuliah[indeksMataKuliah], namaMataKuliah[indeksMataKuliah], sks[indeksMataKuliah]);
        }
    } else {
        bacaStringWajib("Masukkan nama (boleh sebagian) : ", kataKunci, sizeof(kataKunci));
        for (indeksMataKuliah = 0; indeksMataKuliah < jumlahMataKuliah; indeksMataKuliah++) {
            if (teksMengandung(namaMataKuliah[indeksMataKuliah], kataKunci)) {
                printf("%s - %s (%d SKS)\n", kodeMataKuliah[indeksMataKuliah], namaMataKuliah[indeksMataKuliah], sks[indeksMataKuliah]);
                jumlahDitemukan++;
            }
        }
        if (!jumlahDitemukan) {
            printf("Tidak ada mata kuliah dengan nama \"%s\".\n", kataKunci);
        } else {
            printf("Ditemukan %d data.\n", jumlahDitemukan);
        }
    }
}

/* Ubah nama atau SKS. */
void ubahMataKuliah(void) {
    char kodeCari[15], namaBaru[50];
    int indeksMataKuliah;

    bacaStringWajib("Masukkan kode yang akan diubah : ", kodeCari, sizeof(kodeCari));
    keHurufBesar(kodeCari);
    indeksMataKuliah = cariIndeksMataKuliah(kodeCari);
    if (indeksMataKuliah == -1) {
        printf("Kode %s tidak ditemukan.\n", kodeCari);
        return;
    }

    printf("Data saat ini: %s - %s (%d SKS)\n", kodeMataKuliah[indeksMataKuliah], namaMataKuliah[indeksMataKuliah], sks[indeksMataKuliah]);
    printf("(Tekan Enter jika tidak ingin mengubah. Kode tidak dapat diubah.)\n");

    bacaString("Nama baru : ", namaBaru, sizeof(namaBaru));
    if (namaBaru[0] != '\0') {
        strcpy(namaMataKuliah[indeksMataKuliah], namaBaru);
    }

    sks[indeksMataKuliah] = bacaBilanganBulatEdit("SKS baru  : ", sks[indeksMataKuliah], 1, 6);

    printf("Data mata kuliah berhasil diperbarui.\n");
}

/* Hapus mata kuliah beserta nilai yang terkait. */
void hapusMataKuliah(void) {
    char kodeCari[15];
    int indeksMataKuliah, posisi;

    bacaStringWajib("Masukkan kode yang akan dihapus : ", kodeCari, sizeof(kodeCari));
    keHurufBesar(kodeCari);
    indeksMataKuliah = cariIndeksMataKuliah(kodeCari);
    if (indeksMataKuliah == -1) {
        printf("Kode %s tidak ditemukan.\n", kodeCari);
        return;
    }

    printf("Akan menghapus: %s - %s (%d SKS)\n", kodeMataKuliah[indeksMataKuliah], namaMataKuliah[indeksMataKuliah], sks[indeksMataKuliah]);
    if (!konfirmasi("Yakin hapus data ini (y/n)? ")) {
        printf("Penghapusan dibatalkan.\n");
        return;
    }

    /* hapus semua nilai dengan kode ini lebih dulu (telusuri dari belakang) */
    for (posisi = jumlahNilai - 1; posisi >= 0; posisi--) {
        if (strcmp(kodeMataKuliahNilai[posisi], kodeCari) == 0) {
            hapusNilaiPadaIndeks(posisi);
        }
    }

    for (posisi = indeksMataKuliah; posisi < jumlahMataKuliah - 1; posisi++) {
        strcpy(kodeMataKuliah[posisi], kodeMataKuliah[posisi + 1]);
        strcpy(namaMataKuliah[posisi], namaMataKuliah[posisi + 1]);
        sks[posisi] = sks[posisi + 1];
    }
    jumlahMataKuliah--;
    hitungIP();
    printf("Mata kuliah berhasil dihapus.\n");
}
