/*
 * mahasiswa.c - Pengelolaan data mahasiswa (Anggota 2)
 * Memakai array paralel dari data.h.
 * Indeks yang sama di semua array = mahasiswa yang sama.
 */
#include <stdio.h>
#include <string.h>
#include "data.h"

/* Mengembalikan indeks mahasiswa dengan NIM tertentu, atau -1 jika tidak ada */
int cariIndeksMahasiswa(const char nimCari[]) {
    int indeksMahasiswa;
    for (indeksMahasiswa = 0; indeksMahasiswa < jumlahMahasiswa; indeksMahasiswa++) {
        if (strcmp(nimMahasiswa[indeksMahasiswa], nimCari) == 0) {
            return indeksMahasiswa;
        }
    }
    return -1;
}

/* Menampilkan profil satu mahasiswa berdasarkan indeks */
void profilMahasiswa(int indeksMahasiswa) {
    if (indeksMahasiswa < 0 || indeksMahasiswa >= jumlahMahasiswa) {
        printf("Indeks tidak valid.\n");
        return;
    }
    printf("\n+-------------------------------------------+\n");
    printf("|            PROFIL MAHASISWA               |\n");
    printf("+-------------------------------------------+\n");
    printf("  NIM      : %s\n", nimMahasiswa[indeksMahasiswa]);
    printf("  Nama     : %s\n", namaMahasiswa[indeksMahasiswa]);
    printf("  Jurusan  : %s\n", jurusanMahasiswa[indeksMahasiswa]);
    printf("  Angkatan : %d\n", angkatanMahasiswa[indeksMahasiswa]);
    printf("  IP       : %.2f\n", ipMahasiswa[indeksMahasiswa]);
    printf("+-------------------------------------------+\n");
}

/* Tambah mahasiswa dan buat akun dari NIM. */
void tambahMahasiswa(void) {
    char nimBaru[20], namaBaru[50], jurusanBaru[50];
    char sandiBaru[30], ulangSandiBaru[30];
    int angkatanBaru;

    if (jumlahMahasiswa >= MAX_MAHASISWA) {
        printf("Data penuh! Maksimal %d mahasiswa.\n", MAX_MAHASISWA);
        return;
    }

    bacaStringWajib("NIM      : ", nimBaru, sizeof(nimBaru));
    if (cariIndeksMahasiswa(nimBaru) != -1) {
        printf("Gagal: NIM %s sudah terdaftar (duplikat).\n", nimBaru);
        return;
    }
    if (cariIndeksAkun(nimBaru) != -1) {
        printf("Gagal: NIM %s sudah dipakai sebagai username akun lain.\n", nimBaru);
        return;
    }
    if (jumlahAkun >= MAX_AKUN) {
        printf("Gagal: kapasitas akun penuh (maksimal %d).\n", MAX_AKUN);
        return;
    }

    bacaStringWajib("Nama     : ", namaBaru, sizeof(namaBaru));
    bacaStringWajib("Jurusan  : ", jurusanBaru, sizeof(jurusanBaru));
    angkatanBaru = bacaBilanganBulat("Angkatan (2000-2100) : ", 2000, 2100);

    bacaStringWajib("Password awal (min. 6 karakter) : ", sandiBaru, sizeof(sandiBaru));
    if (strlen(sandiBaru) < 6) {
        printf("Gagal: password minimal 6 karakter.\n");
        return;
    }
    bacaStringWajib("Ulangi password : ", ulangSandiBaru, sizeof(ulangSandiBaru));
    if (strcmp(sandiBaru, ulangSandiBaru) != 0) {
        printf("Gagal: konfirmasi password tidak cocok.\n");
        return;
    }

    /* simpan ke posisi jumlahMahasiswa di setiap array */
    strcpy(nimMahasiswa[jumlahMahasiswa], nimBaru);
    strcpy(namaMahasiswa[jumlahMahasiswa], namaBaru);
    strcpy(jurusanMahasiswa[jumlahMahasiswa], jurusanBaru);
    angkatanMahasiswa[jumlahMahasiswa] = angkatanBaru;
    ipMahasiswa[jumlahMahasiswa] = 0.0f;       /* diisi nanti oleh hitungIP() */
    jumlahMahasiswa++;

    if (!tambahAkun(nimBaru, sandiBaru, "mahasiswa")) {
        jumlahMahasiswa--;               /* batalkan data mahasiswa */
        printf("Gagal: akun login tidak bisa dibuat. Data mahasiswa dibatalkan.\n");
        return;
    }

    printf("Data mahasiswa berhasil ditambahkan.\n");
}

/* Tampilkan seluruh mahasiswa. */
void tampilMahasiswa(void) {
    int indeksMahasiswa;
    if (jumlahMahasiswa == 0) {
        printf("Belum ada data mahasiswa.\n");
        return;
    }
    printf("\n");
    printf("+-----+-----------------+------------------------------+--------------------------+----------+------+\n");
    printf("| %-3s | %-15s | %-28s | %-24s | %-8s | %-4s |\n",
           "No", "NIM", "Nama", "Jurusan", "Angkatan", "IP");
    printf("+-----+-----------------+------------------------------+--------------------------+----------+------+\n");
    for (indeksMahasiswa = 0; indeksMahasiswa < jumlahMahasiswa; indeksMahasiswa++) {
        printf("| %-3d | %-15.15s | %-28.28s | %-24.24s | %-8d | %.2f |\n",
               indeksMahasiswa + 1, nimMahasiswa[indeksMahasiswa], namaMahasiswa[indeksMahasiswa], jurusanMahasiswa[indeksMahasiswa], angkatanMahasiswa[indeksMahasiswa], ipMahasiswa[indeksMahasiswa]);
    }
    printf("+-----+-----------------+------------------------------+--------------------------+----------+------+\n");
    printf("Total: %d mahasiswa\n", jumlahMahasiswa);
}

/* Cari mahasiswa berdasarkan NIM atau nama. */
void cariMahasiswa(void) {
    int pilihanMenu, indeksMahasiswa, jumlahDitemukan = 0;
    char kataKunci[50];

    printf("Cari berdasarkan:\n 1. NIM\n 2. Nama\n");
    pilihanMenu = bacaBilanganBulat("Pilihan : ", 1, 2);

    if (pilihanMenu == 1) {
        bacaStringWajib("Masukkan NIM : ", kataKunci, sizeof(kataKunci));
        indeksMahasiswa = cariIndeksMahasiswa(kataKunci);
        if (indeksMahasiswa == -1) {
            printf("Mahasiswa dengan NIM %s tidak ditemukan.\n", kataKunci);
        } else {
            profilMahasiswa(indeksMahasiswa);
        }
    } else {
        bacaStringWajib("Masukkan nama (boleh sebagian) : ", kataKunci, sizeof(kataKunci));
        for (indeksMahasiswa = 0; indeksMahasiswa < jumlahMahasiswa; indeksMahasiswa++) {
            if (teksMengandung(namaMahasiswa[indeksMahasiswa], kataKunci)) {
                profilMahasiswa(indeksMahasiswa);
                jumlahDitemukan++;
            }
        }
        if (!jumlahDitemukan) {
            printf("Tidak ada mahasiswa dengan nama \"%s\".\n", kataKunci);
        } else {
            printf("Ditemukan %d data.\n", jumlahDitemukan);
        }
    }
}

/* Ubah nama, jurusan, atau angkatan. */
void ubahMahasiswa(void) {
    char nimCari[20], teksBaru[50];
    int indeksMahasiswa;

    bacaStringWajib("Masukkan NIM yang akan diubah : ", nimCari, sizeof(nimCari));
    indeksMahasiswa = cariIndeksMahasiswa(nimCari);
    if (indeksMahasiswa == -1) {
        printf("NIM %s tidak ditemukan.\n", nimCari);
        return;
    }

    printf("Data saat ini:");
    profilMahasiswa(indeksMahasiswa);
    printf("(Tekan Enter jika tidak ingin mengubah. NIM tidak dapat diubah.)\n");

    bacaString("Nama baru     : ", teksBaru, sizeof(teksBaru));
    if (teksBaru[0] != '\0') {
        strcpy(namaMahasiswa[indeksMahasiswa], teksBaru);
    }

    bacaString("Jurusan baru  : ", teksBaru, sizeof(teksBaru));
    if (teksBaru[0] != '\0') {
        strcpy(jurusanMahasiswa[indeksMahasiswa], teksBaru);
    }

    angkatanMahasiswa[indeksMahasiswa] = bacaBilanganBulatEdit("Angkatan baru : ", angkatanMahasiswa[indeksMahasiswa], 2000, 2100);

    printf("Data berhasil diperbarui.\n");
}

/* Hapus mahasiswa, akun, dan nilai miliknya. */
void hapusMahasiswa(void) {
    char nimCari[20];
    int indeksMahasiswa, posisi;

    bacaStringWajib("Masukkan NIM yang akan dihapus : ", nimCari, sizeof(nimCari));
    indeksMahasiswa = cariIndeksMahasiswa(nimCari);
    if (indeksMahasiswa == -1) {
        printf("NIM %s tidak ditemukan.\n", nimCari);
        return;
    }

    profilMahasiswa(indeksMahasiswa);
    if (!konfirmasi("Yakin hapus data ini (y/n)? ")) {
        printf("Penghapusan dibatalkan.\n");
        return;
    }

    /* hapus semua nilai milik NIM ini lebih dulu (telusuri dari belakang) */
    for (posisi = jumlahNilai - 1; posisi >= 0; posisi--) {
        if (strcmp(nimPemilikNilai[posisi], nimCari) == 0) {
            hapusNilaiPadaIndeks(posisi);
        }
    }

    /* hapus akun login milik NIM ini */
    hapusAkun(nimCari);

    /* Geser data setelah mahasiswa yang dihapus. */
    for (posisi = indeksMahasiswa; posisi < jumlahMahasiswa - 1; posisi++) {
        strcpy(nimMahasiswa[posisi],     nimMahasiswa[posisi + 1]);
        strcpy(namaMahasiswa[posisi],    namaMahasiswa[posisi + 1]);
        strcpy(jurusanMahasiswa[posisi], jurusanMahasiswa[posisi + 1]);
        angkatanMahasiswa[posisi] = angkatanMahasiswa[posisi + 1];
        ipMahasiswa[posisi]    = ipMahasiswa[posisi + 1];
    }
    jumlahMahasiswa--;
    hitungIP();
    printf("Data mahasiswa berhasil dihapus.\n");
}
