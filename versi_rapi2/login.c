/*
 * login.c - Autentikasi, blokir akun, dan menu dashboard (Anggota 1)
 */
#include <stdio.h>
#include <string.h>
#include "data.h"

static void menuDosen(void);
static void menuMahasiswa(void);

/* Manajemen akun */
int cariIndeksAkun(const char namaAkun[]) {
    int indeksAkun;
    for (indeksAkun = 0; indeksAkun < jumlahAkun; indeksAkun++) {
        if (strcmp(namaPengguna[indeksAkun], namaAkun) == 0) {
            return indeksAkun;
        }
    }
    return -1;
}

int tambahAkun(const char namaAkun[], const char sandiAkun[], const char peran[]) {
    if (jumlahAkun >= MAX_AKUN || cariIndeksAkun(namaAkun) != -1) {
        return 0;
    }
    strcpy(namaPengguna[jumlahAkun], namaAkun);
    strcpy(kataSandi[jumlahAkun], sandiAkun);
    strcpy(peranAkun[jumlahAkun], peran);
    statusBlokir[jumlahAkun] = 0;
    gagalLogin[jumlahAkun] = 0;
    jumlahAkun++;
    return 1;
}

void hapusAkun(const char namaAkun[]) {
    int indeksAkun = cariIndeksAkun(namaAkun);
    int posisi;

    if (indeksAkun == -1) {
        return;
    }
    for (posisi = indeksAkun; posisi < jumlahAkun - 1; posisi++) {
        strcpy(namaPengguna[posisi], namaPengguna[posisi + 1]);
        strcpy(kataSandi[posisi], kataSandi[posisi + 1]);
        strcpy(peranAkun[posisi], peranAkun[posisi + 1]);
        statusBlokir[posisi] = statusBlokir[posisi + 1];
        gagalLogin[posisi] = gagalLogin[posisi + 1];
    }
    jumlahAkun--;
    if (indeksAkunAktif > indeksAkun) {
        indeksAkunAktif--;
    }
}

/* Ganti password akun yang sedang login (dosen maupun mahasiswa). */
static void gantiPassword(void) {
    char sandiLama[30], sandiBaru[30], ulangSandiBaru[30];

    if (indeksAkunAktif < 0 || indeksAkunAktif >= jumlahAkun) {
        printf("  [!] Tidak ada akun yang sedang login.\n");
        return;
    }

    printf("  Akun : %s\n\n", namaPengguna[indeksAkunAktif]);

    bacaStringWajib("  Password lama : ", sandiLama, sizeof(sandiLama));
    if (strcmp(kataSandi[indeksAkunAktif], sandiLama) != 0) {
        printf("  [!] Password lama salah. Ganti password dibatalkan.\n");
        return;
    }

    bacaStringWajib("  Password baru (min. 6 karakter) : ", sandiBaru, sizeof(sandiBaru));
    if (strlen(sandiBaru) < 6) {
        printf("  [!] Password baru minimal 6 karakter.\n");
        return;
    }
    if (strcmp(sandiBaru, sandiLama) == 0) {
        printf("  [!] Password baru tidak boleh sama dengan password lama.\n");
        return;
    }

    bacaStringWajib("  Ulangi password baru : ", ulangSandiBaru, sizeof(ulangSandiBaru));
    if (strcmp(sandiBaru, ulangSandiBaru) != 0) {
        printf("  [!] Konfirmasi password tidak cocok.\n");
        return;
    }

    strcpy(kataSandi[indeksAkunAktif], sandiBaru);
    printf("  [OK] Password berhasil diganti.\n");
}

/* Login */
void login(void) {
    char namaMasuk[30], sandiMasuk[30];
    int percobaan = 0;
    int indeksAkun;

    judul("LOGIN");
    printf("  (Maksimal %d kali percobaan)\n\n", MAX_GAGAL_LOGIN);

    while (percobaan < MAX_GAGAL_LOGIN) {
        bacaStringWajib("Username : ", namaMasuk, 30);
        bacaStringWajib("Password : ", sandiMasuk, 30);
        indeksAkun = cariIndeksAkun(namaMasuk);

        /* Cek kredensial dulu, baru status blokir. Dengan urutan ini,
         * orang yang tidak tahu password tidak bisa menebak akun mana
         * yang terdaftar atau sedang diblokir. */
        if (indeksAkun != -1 && strcmp(kataSandi[indeksAkun], sandiMasuk) == 0) {
            if (statusBlokir[indeksAkun] == 1) {
                printf("\n[!] Akun \"%s\" sedang DIBLOKIR. Hubungi dosen untuk membuka blokir.\n", namaMasuk);
                jeda();
                return;
            }

            gagalLogin[indeksAkun] = 0;
            indeksAkunAktif = indeksAkun;
            printf("\nLogin berhasil. Selamat datang, %s!\n", namaPengguna[indeksAkun]);
            jeda();

            if (strcmp(peranAkun[indeksAkun], "dosen") == 0) {
                menuDosen();
            } else {
                menuMahasiswa();
            }
            indeksAkunAktif = -1;
            return;
        }

        /* login gagal */
        percobaan++;
        if (indeksAkun != -1 && statusBlokir[indeksAkun] == 0) {
            gagalLogin[indeksAkun]++;
            if (gagalLogin[indeksAkun] >= MAX_GAGAL_LOGIN) {
                if (strcmp(peranAkun[indeksAkun], "dosen") == 0) {
                    gagalLogin[indeksAkun] = 0;
                    printf("\n[!] Percobaan login habis. Akun dosen tidak diblokir; silakan coba lagi.\n");
                    jeda();
                    return;
                }
                statusBlokir[indeksAkun] = 1;
                printf("\n[!] Gagal login %d kali berturut-turut. Akun \"%s\" DIBLOKIR.\n",
                       MAX_GAGAL_LOGIN, namaMasuk);
                jeda();
                return;
            }
        }
        printf("\n[!] Username atau password salah. Sisa percobaan: %d\n\n",
               MAX_GAGAL_LOGIN - percobaan);
    }

    printf("[!] Percobaan login habis. Kembali ke halaman awal.\n");
    jeda();
}

/* Buka blokir (dosen) */
static void bukaBlokir(void) {
    char namaAkun[30];
    int posisi, indeksAkun, adaAkunTerblokir = 0;

    judul("BUKA BLOKIR AKUN");
    printf("Daftar akun terblokir:\n");
    for (posisi = 0; posisi < jumlahAkun; posisi++) {
        if (statusBlokir[posisi] == 1) {
            printf("  - %s (%s)\n", namaPengguna[posisi], peranAkun[posisi]);
            adaAkunTerblokir = 1;
        }
    }
    if (!adaAkunTerblokir) {
        printf("  (tidak ada akun yang terblokir)\n");
        jeda();
        return;
    }

    bacaString("\nUsername yang dibuka blokirnya (Enter = batal): ", namaAkun, 30);
    if (namaAkun[0] == '\0') {
        return;
    }
    indeksAkun = cariIndeksAkun(namaAkun);
    if (indeksAkun == -1 || statusBlokir[indeksAkun] == 0) {
        printf("[!] Akun tidak ditemukan atau tidak sedang diblokir.\n");
    } else {
        statusBlokir[indeksAkun] = 0;
        gagalLogin[indeksAkun] = 0;
        printf("Blokir akun \"%s\" berhasil dibuka.\n", namaAkun);
    }
    jeda();
}

/* Sub menu data */
static void menuDataMahasiswa(void) {
    int pilihanMenu;
    do {
        judul("DATA MAHASISWA");
        printf("  1. Tambah Mahasiswa\n");
        printf("  2. Tampil Semua Mahasiswa\n");
        printf("  3. Cari Mahasiswa\n");
        printf("  4. Ubah Data Mahasiswa\n");
        printf("  5. Hapus Mahasiswa\n");
        printf("  0. Kembali\n\n");
        pilihanMenu = bacaBilanganBulat("Pilih menu: ", 0, 5);

        switch (pilihanMenu) {
            case 1:
                judul("TAMBAH MAHASISWA");
                tampilMahasiswa();
                printf("\n");
                tambahMahasiswa();
                jeda();
                break;
            case 2:
                judul("DAFTAR MAHASISWA");
                tampilMahasiswa();
                jeda();
                break;
            case 3:
                judul("CARI MAHASISWA");
                cariMahasiswa();
                jeda();
                break;
            case 4:
                judul("UBAH DATA MAHASISWA");
                tampilMahasiswa();
                printf("\n");
                ubahMahasiswa();
                jeda();
                break;
            case 5:
                judul("HAPUS MAHASISWA");
                tampilMahasiswa();
                printf("\n");
                hapusMahasiswa();
                jeda();
                break;
        }
    } while (pilihanMenu != 0);
}

static void menuDataMataKuliah(void) {
    int pilihanMenu;
    do {
        judul("DATA MATA KULIAH");
        printf("  1. Tambah Mata Kuliah\n");
        printf("  2. Tampil Semua Mata Kuliah\n");
        printf("  3. Cari Mata Kuliah\n");
        printf("  4. Ubah Mata Kuliah\n");
        printf("  5. Hapus Mata Kuliah\n");
        printf("  0. Kembali\n\n");
        pilihanMenu = bacaBilanganBulat("Pilih menu: ", 0, 5);

        switch (pilihanMenu) {
            case 1:
                judul("TAMBAH MATA KULIAH");
                tampilMataKuliah();
                printf("\n");
                tambahMataKuliah();
                jeda();
                break;
            case 2:
                judul("DAFTAR MATA KULIAH");
                tampilMataKuliah();
                jeda();
                break;
            case 3:
                judul("CARI MATA KULIAH");
                cariMataKuliah();
                jeda();
                break;
            case 4:
                judul("UBAH DATA MATA KULIAH");
                tampilMataKuliah();
                printf("\n");
                ubahMataKuliah();
                jeda();
                break;
            case 5:
                judul("HAPUS MATA KULIAH");
                tampilMataKuliah();
                printf("\n");
                hapusMataKuliah();
                jeda();
                break;
        }
    } while (pilihanMenu != 0);
}

/* Menu dosen */
static void dashboardDosen(void) {
    int posisi, sudahDinilai = 0, jumlahAkunTerblokir = 0;
    float jumlahNilaiAkhir = 0;

    for (posisi = 0; posisi < jumlahAkun; posisi++) {
        if (statusBlokir[posisi] == 1) {
            jumlahAkunTerblokir++;
        }
    }
    /* hitung mahasiswa yang punya minimal 1 nilai */
    for (posisi = 0; posisi < jumlahMahasiswa; posisi++) {
        int indeksNilai, punyaNilai = 0;
        for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
            if (strcmp(nimPemilikNilai[indeksNilai], nimMahasiswa[posisi]) == 0) {
                punyaNilai = 1;
                break;
            }
        }
        sudahDinilai += punyaNilai;
    }
    for (posisi = 0; posisi < jumlahNilai; posisi++) {
        jumlahNilaiAkhir += nilaiAkhir[posisi];
    }

    printf("  Ringkasan Data Akademik\n");
    garis(60, '-');
    printf("  Jumlah mahasiswa          : %d\n", jumlahMahasiswa);
    printf("  Jumlah mata kuliah        : %d\n", jumlahMataKuliah);
    printf("  Data nilai tersimpan      : %d\n", jumlahNilai);
    printf("  Mahasiswa sudah dinilai   : %d dari %d\n", sudahDinilai, jumlahMahasiswa);
    if (jumlahNilai > 0) {
        printf("  Rata-rata nilai akhir     : %.2f\n", jumlahNilaiAkhir / jumlahNilai);
    } else {
        printf("  Rata-rata nilai akhir     : -\n");
    }
    printf("  Akun terblokir            : %d\n", jumlahAkunTerblokir);
    garis(60, '-');
}

static void menuDosen(void) {
    int pilihanMenu;

    do {
        hitungNilai();
        judul("DASHBOARD DOSEN");
        dashboardDosen();
        printf("\n");
        printf("  1. Data Mahasiswa\n");
        printf("  2. Data Mata Kuliah\n");
        printf("  3. Input Nilai\n");
        printf("  4. Edit Nilai\n");
        printf("  5. Hapus Nilai\n");
        printf("  6. Rekap Nilai\n");
        printf("  7. Ranking Mahasiswa\n");
        printf("  8. Laporan Nilai\n");
        printf("  9. Buka Blokir Akun\n");
        printf("  10. Ganti Password\n");
        printf("  0. Logout\n\n");
        pilihanMenu = bacaBilanganBulat("Pilih menu: ", 0, 10);

        switch (pilihanMenu) {
            case 1:
                menuDataMahasiswa();
                break;
            case 2:
                menuDataMataKuliah();
                break;
            case 3:
                inputNilai();
                break;
            case 4:
                editNilai();
                break;
            case 5:
                hapusNilai();
                break;
            case 6:
                tampilNilai();
                break;
            case 7:
                rankingMahasiswa();
                break;
            case 8:
                laporanNilai();
                break;
            case 9:
                bukaBlokir();
                break;
            case 10:
                judul("GANTI PASSWORD");
                gantiPassword();
                jeda();
                break;
            case 0:
                printf("\nLogout berhasil.\n");
                jeda();
                break;
        }
    } while (pilihanMenu != 0);
}

/* Menu mahasiswa */
static void menuMahasiswa(void) {
    int pilihanMenu;
    int indeksMahasiswa = cariIndeksMahasiswa(namaPengguna[indeksAkunAktif]);   /* username mahasiswa = NIM */
    int indeksNilai, jumlahMataKuliahDinilai;
    int totalSksDinilai, indeksMataKuliah;

    if (indeksMahasiswa == -1) {
        printf("[!] Data mahasiswa untuk akun ini tidak ditemukan.\n");
        jeda();
        return;
    }

    do {
        hitungNilai();

        jumlahMataKuliahDinilai = 0;
        totalSksDinilai = 0;
        for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
            if (strcmp(nimPemilikNilai[indeksNilai], nimMahasiswa[indeksMahasiswa]) == 0) {
                jumlahMataKuliahDinilai++;
                indeksMataKuliah = cariIndeksMataKuliah(kodeMataKuliahNilai[indeksNilai]);
                if (indeksMataKuliah != -1) {
                    totalSksDinilai += sks[indeksMataKuliah];
                }
            }
        }

        judul("DASHBOARD MAHASISWA");
        printf("  Nama                  : %s\n", namaMahasiswa[indeksMahasiswa]);
        printf("  NIM                   : %s\n", nimMahasiswa[indeksMahasiswa]);
        printf("  Mata kuliah dinilai   : %d dari %d\n", jumlahMataKuliahDinilai, jumlahMataKuliah);
        printf("  Total SKS dinilai     : %d\n", totalSksDinilai);
        if (totalSksDinilai > 0) {
            printf("  IP Semester           : %.2f\n", ipMahasiswa[indeksMahasiswa]);
        } else {
            printf("  IP Semester           : - (belum ada nilai)\n");
        }
        garis(60, '-');
        printf("\n");
        printf("  1. Profil\n");
        printf("  2. Mata Kuliah\n");
        printf("  3. Nilai (rincian komponen)\n");
        printf("  4. Nilai Akhir\n");
        printf("  5. Indeks Prestasi\n");
        printf("  6. Ganti Password\n");
        printf("  0. Logout\n\n");
        pilihanMenu = bacaBilanganBulat("Pilih menu: ", 0, 6);

        switch (pilihanMenu) {
            case 1:
                judul("PROFIL MAHASISWA");
                profilMahasiswa(indeksMahasiswa);
                jeda();
                break;
            case 2:
                judul("MATA KULIAH & STATUS NILAI");
                tampilMataKuliahMahasiswa(indeksMahasiswa);
                jeda();
                break;
            case 3:
                judul("RINCIAN NILAI KOMPONEN");
                tampilNilaiMahasiswa(indeksMahasiswa);
                jeda();
                break;
            case 4:
                judul("NILAI AKHIR");
                tampilNilaiAkhirMahasiswa(indeksMahasiswa);
                jeda();
                break;
            case 5:
                judul("INDEKS PRESTASI SEMESTER");
                tampilIPMahasiswa(indeksMahasiswa);
                jeda();
                break;
            case 6:
                judul("GANTI PASSWORD");
                gantiPassword();
                jeda();
                break;
            case 0:
                printf("\nLogout berhasil.\n");
                jeda();
                break;
        }
    } while (pilihanMenu != 0);
}
