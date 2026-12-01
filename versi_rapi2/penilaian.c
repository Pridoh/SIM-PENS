/* Pengelolaan komponen nilai dan konversi ke nilai huruf. */
#include <stdio.h>
#include <string.h>
#include "data.h"

/* Indeks yang sama menunjukkan satu kelompok nilai. */
const char DAFTAR_HURUF[JUMLAH_KELOMPOK_NILAI][3] = {"A", "B+", "B", "C+", "C", "D", "E"};
const float BOBOT_HURUF[JUMLAH_KELOMPOK_NILAI] = {4.0f, 3.5f, 3.0f, 2.5f, 2.0f, 1.0f, 0.0f};
static const int BATAS_NILAI[JUMLAH_KELOMPOK_NILAI] = {85, 80, 75, 70, 60, 50, 0};
static const char DAFTAR_PREDIKAT[JUMLAH_KELOMPOK_NILAI][20] = {
    "Sangat Baik", "Baik Sekali", "Baik", "Cukup Baik",
    "Cukup", "Kurang", "Tidak Lulus"
};

static int nilaiValid(float nilai) {
    return nilai >= 0 && nilai <= 100;
}

static int indeksKelompokNilai(float nilai) {
    int kelompok;

    for (kelompok = 0; kelompok < JUMLAH_KELOMPOK_NILAI - 1; kelompok++) {
        if (nilai >= BATAS_NILAI[kelompok]) {
            return kelompok;
        }
    }
    return JUMLAH_KELOMPOK_NILAI - 1;
}

/* Daftar ringkas mahasiswa (muat di layar 60 kolom) agar NIM bisa dilihat */
void daftarMahasiswaRingkas(void) {
    int indeksMahasiswa;

    printf("  DAFTAR MAHASISWA\n");
    garis(60, '-');
    printf("  %-3s %-15s %-22s %-12s\n", "No", "NIM", "Nama", "Jurusan");
    garis(60, '-');
    if (jumlahMahasiswa == 0) {
        printf("  (belum ada data mahasiswa)\n");
    } else {
        for (indeksMahasiswa = 0; indeksMahasiswa < jumlahMahasiswa; indeksMahasiswa++) {
            printf("  %-3d %-15.15s %-22.22s %-12.12s\n",
                   indeksMahasiswa + 1, nimMahasiswa[indeksMahasiswa], namaMahasiswa[indeksMahasiswa], jurusanMahasiswa[indeksMahasiswa]);
        }
    }
    garis(60, '-');
}

/* Daftar ringkas mata kuliah agar kode bisa dilihat */
void daftarMataKuliahRingkas(void) {
    int indeksMataKuliah;

    printf("  DAFTAR MATA KULIAH\n");
    garis(60, '-');
    printf("  %-3s %-10s %-34s %3s\n", "No", "Kode", "Nama Mata Kuliah", "SKS");
    garis(60, '-');
    if (jumlahMataKuliah == 0) {
        printf("  (belum ada data mata kuliah)\n");
    } else {
        for (indeksMataKuliah = 0; indeksMataKuliah < jumlahMataKuliah; indeksMataKuliah++) {
            printf("  %-3d %-10.10s %-34.34s %3d\n",
                   indeksMataKuliah + 1, kodeMataKuliah[indeksMataKuliah], namaMataKuliah[indeksMataKuliah], sks[indeksMataKuliah]);
        }
    }
    garis(60, '-');
}

static int pilihMahasiswaUntukNilai(void) {
    char nimCari[20];
    int indeksMahasiswa;

    daftarMahasiswaRingkas();
    bacaStringWajib("\n  NIM Mahasiswa    : ", nimCari, sizeof(nimCari));
    indeksMahasiswa = cariIndeksMahasiswa(nimCari);
    if (indeksMahasiswa == -1) {
        printf("\n  [!] NIM %s tidak ditemukan.\n", nimCari);
    }
    return indeksMahasiswa;
}

/* Tampilkan mata kuliah setelah mahasiswa ditemukan. */
static int pilihMataKuliahUntukNilai(int indeksMahasiswa) {
    char kodeCari[15];
    int indeksMataKuliah;

    if (indeksMahasiswa == -1) {
        return -1;
    }

    printf("\n");
    daftarMataKuliahRingkas();
    bacaStringWajib("\n  Kode Mata Kuliah : ", kodeCari, sizeof(kodeCari));
    keHurufBesar(kodeCari);
    indeksMataKuliah = cariIndeksMataKuliah(kodeCari);
    if (indeksMataKuliah == -1) {
        printf("\n  [!] Kode mata kuliah %s tidak ditemukan.\n", kodeCari);
    } else {
        printf("\n  Mahasiswa   : %s - %s\n", nimMahasiswa[indeksMahasiswa], namaMahasiswa[indeksMahasiswa]);
        printf("  Mata Kuliah : %s - %s (%d SKS)\n\n",
               kodeMataKuliah[indeksMataKuliah], namaMataKuliah[indeksMataKuliah], sks[indeksMataKuliah]);
    }
    return indeksMataKuliah;
}

/* Perhitungan nilai akhir */

/* Nilai akhir dibulatkan ke dua angka di belakang koma. */
static float hitungNilaiAkhir(float nilaiHadir, float nilaiTugas,
                             float nilaiUTS, float nilaiUAS) {
    float hasil;
    int nilaiPerseratus;

    hasil = (nilaiHadir * BOBOT_HADIR + nilaiTugas * BOBOT_TUGAS +
             nilaiUTS * BOBOT_UTS + nilaiUAS * BOBOT_UAS) / 100;
    nilaiPerseratus = hasil * 100 + 0.5;
    return nilaiPerseratus / 100.0f;
}

static void hitungSatuNilai(int indeksNilai) {
    int kelompok;

    nilaiAkhir[indeksNilai] = hitungNilaiAkhir(kehadiran[indeksNilai], tugas[indeksNilai],
                                              uts[indeksNilai], uas[indeksNilai]);
    kelompok = indeksKelompokNilai(nilaiAkhir[indeksNilai]);
    strcpy(nilaiHuruf[indeksNilai], DAFTAR_HURUF[kelompok]);
    bobotMutu[indeksNilai] = BOBOT_HURUF[kelompok];
}

void hitungNilai(void) {
    int indeksNilai;

    for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
        hitungSatuNilai(indeksNilai);
    }
    hitungIP();
}

/* Pencarian & penyimpanan */

/* Cari data nilai berdasarkan pasangan NIM + Kode MK. -1 jika tidak ada */
int cariIndeksNilai(const char nimCari[], const char kodeCari[]) {
    int indeksNilai;

    for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
        if (strcmp(nimPemilikNilai[indeksNilai], nimCari) == 0 &&
            strcmp(kodeMataKuliahNilai[indeksNilai], kodeCari) == 0) {
            return indeksNilai;
        }
    }
    return -1;
}

/* Tambahkan pasangan NIM dan kode baru, atau perbarui pasangan yang sudah ada. */
int simpanNilai(const char nimCari[], const char kodeCari[],
                float nilaiHadir, float nilaiTugas, float nilaiUTS, float nilaiUAS) {
    int indeksMataKuliah, indeksNilai;

    indeksMataKuliah = cariIndeksMataKuliah(kodeCari);
    if (cariIndeksMahasiswa(nimCari) == -1 || indeksMataKuliah == -1) {
        return 0;
    }
    if (!nilaiValid(nilaiHadir) || !nilaiValid(nilaiTugas) ||
        !nilaiValid(nilaiUTS) || !nilaiValid(nilaiUAS)) {
        return 0;
    }

    indeksNilai = cariIndeksNilai(nimCari, kodeMataKuliah[indeksMataKuliah]);
    if (indeksNilai == -1) {
        if (jumlahNilai == MAX_NILAI) {
            return 0;
        }
        indeksNilai = jumlahNilai;
        strcpy(nimPemilikNilai[indeksNilai], nimCari);
        strcpy(kodeMataKuliahNilai[indeksNilai], kodeMataKuliah[indeksMataKuliah]);
        jumlahNilai++;
    }

    kehadiran[indeksNilai] = nilaiHadir;
    tugas[indeksNilai] = nilaiTugas;
    uts[indeksNilai] = nilaiUTS;
    uas[indeksNilai] = nilaiUAS;
    hitungSatuNilai(indeksNilai);
    return 1;
}

/* Pilih mahasiswa dan mata kuliah, lalu masukkan empat komponen nilai. */
static void inputSatuNilai(void) {
    int indeksMahasiswa, indeksMataKuliah, indeksNilai, kelompok;
    float nilaiHadir, nilaiTugas, nilaiUTS, nilaiUAS, hasilNilaiAkhir;

    indeksMahasiswa = pilihMahasiswaUntukNilai();
    indeksMataKuliah = pilihMataKuliahUntukNilai(indeksMahasiswa);
    if (indeksMataKuliah == -1) {
        return;
    }

    indeksNilai = cariIndeksNilai(nimMahasiswa[indeksMahasiswa],
                                 kodeMataKuliah[indeksMataKuliah]);
    if (indeksNilai != -1) {
        printf("  [!] Nilai untuk mahasiswa & mata kuliah ini sudah ada.\n");
        printf("      Gunakan menu Edit Nilai untuk mengubahnya.\n");
        return;
    }

    printf("  Masukkan nilai komponen (skala 0 - 100)\n");
    nilaiHadir = bacaBilanganDesimal("  Kehadiran : ", 0, 100);
    nilaiTugas = bacaBilanganDesimal("  Tugas     : ", 0, 100);
    nilaiUTS = bacaBilanganDesimal("  UTS       : ", 0, 100);
    nilaiUAS = bacaBilanganDesimal("  UAS       : ", 0, 100);

    hasilNilaiAkhir = hitungNilaiAkhir(nilaiHadir, nilaiTugas, nilaiUTS, nilaiUAS);
    kelompok = indeksKelompokNilai(hasilNilaiAkhir);
    printf("\n  Nilai Akhir : %g | Huruf : %s | Bobot Mutu : %g (%s)\n\n",
           hasilNilaiAkhir, DAFTAR_HURUF[kelompok], BOBOT_HURUF[kelompok],
           DAFTAR_PREDIKAT[kelompok]);

    if (konfirmasi("  Simpan nilai ini? (y/n) : ") == 0) {
        printf("\n  Penyimpanan dibatalkan.\n");
        return;
    }

    if (simpanNilai(nimMahasiswa[indeksMahasiswa], kodeMataKuliah[indeksMataKuliah],
                    nilaiHadir, nilaiTugas, nilaiUTS, nilaiUAS) == 1) {
        hitungIP();
        printf("\n  [OK] Nilai berhasil disimpan.\n");
    } else {
        printf("\n  [!] Nilai gagal disimpan.\n");
    }
}

void inputNilai(void) {
    int inputLagi;

    do {
        judul("INPUT NILAI MAHASISWA");
        if (jumlahMahasiswa == 0 || jumlahMataKuliah == 0) {
            printf("  [!] Data mahasiswa atau mata kuliah masih kosong.\n");
            jeda();
            return;
        }
        if (jumlahNilai >= MAX_NILAI) {
            printf("  [!] Penyimpanan nilai penuh (maksimal %d data).\n", MAX_NILAI);
            jeda();
            return;
        }

        inputSatuNilai();
        inputLagi = konfirmasi("\n  Input nilai lagi? (y/n) : ");
    } while (inputLagi == 1);
}

/* Tampilan daftar nilai */

/* Tampilan Dosen: rekap seluruh data nilai */
void tampilNilai(void) {
    int indeksNilai, indeksMahasiswa;
    char namaTampil[50];

    judul("DAFTAR NILAI SELURUH MAHASISWA");

    if (jumlahNilai == 0) {
        printf("  Belum ada data nilai.\n");
    } else {
        garis(78, '=');
        printf("No | NIM | Kode | Hadir | Tugas | UTS | UAS | NA | Huruf | BM | Nama\n");
        garis(78, '-');

        for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
            indeksMahasiswa = cariIndeksMahasiswa(nimPemilikNilai[indeksNilai]);
            if (indeksMahasiswa != -1) {
                strcpy(namaTampil, namaMahasiswa[indeksMahasiswa]);
            } else {
                strcpy(namaTampil, "-");
            }

            printf("%d | %s | %s | %g | %g | %g | %g | %g | %s | %g | %s\n",
                   indeksNilai + 1, nimPemilikNilai[indeksNilai], kodeMataKuliahNilai[indeksNilai],
                   kehadiran[indeksNilai], tugas[indeksNilai], uts[indeksNilai], uas[indeksNilai],
                   nilaiAkhir[indeksNilai], nilaiHuruf[indeksNilai], bobotMutu[indeksNilai], namaTampil);
        }
        garis(78, '=');
        printf("  Total data nilai : %d\n", jumlahNilai);
    }
    jeda();
}

/* Tampilkan komponen nilai satu mahasiswa. */
void tampilNilaiMahasiswa(int indeksMahasiswa) {
    int indeksNilai, indeksMataKuliah, nomorBaris = 0, jumlahSks;
    char namaMatkulTampil[50];

    if (indeksMahasiswa < 0 || indeksMahasiswa >= jumlahMahasiswa) {
        printf("  [!] Data mahasiswa tidak ditemukan.\n");
    } else {
        printf("  NIM     : %s\n", nimMahasiswa[indeksMahasiswa]);
        printf("  Nama    : %s\n", namaMahasiswa[indeksMahasiswa]);
        printf("  Jurusan : %s (Angkatan %d)\n", jurusanMahasiswa[indeksMahasiswa], angkatanMahasiswa[indeksMahasiswa]);
        printf("  Bobot   : Hadir %d persen, Tugas %d persen, UTS %d persen, UAS %d persen\n\n",
               BOBOT_HADIR, BOBOT_TUGAS, BOBOT_UTS, BOBOT_UAS);

        garis(70, '=');
        printf("No | Kode | Mata Kuliah | SKS | Hadir | Tugas | UTS | UAS\n");
        garis(70, '-');

        for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
            if (strcmp(nimPemilikNilai[indeksNilai], nimMahasiswa[indeksMahasiswa]) == 0) {
                indeksMataKuliah = cariIndeksMataKuliah(kodeMataKuliahNilai[indeksNilai]);
                if (indeksMataKuliah != -1) {
                    strcpy(namaMatkulTampil, namaMataKuliah[indeksMataKuliah]);
                    jumlahSks = sks[indeksMataKuliah];
                } else {
                    strcpy(namaMatkulTampil, "-");
                    jumlahSks = 0;
                }
                nomorBaris++;
                printf("%d | %s | %s | %d | %g | %g | %g | %g\n",
                       nomorBaris, kodeMataKuliahNilai[indeksNilai], namaMatkulTampil, jumlahSks,
                       kehadiran[indeksNilai], tugas[indeksNilai], uts[indeksNilai], uas[indeksNilai]);
            }
        }
        garis(70, '=');
        if (nomorBaris == 0) {
            printf("  Belum ada nilai yang diinput.\n");
        }
    }
}

/* Tampilkan nilai akhir, predikat, dan status kelulusan. */
void tampilNilaiAkhirMahasiswa(int indeksMahasiswa) {
    int indeksNilai, indeksMataKuliah, nomorBaris = 0, jumlahSks, kelompok;
    char namaMatkulTampil[50];

    if (indeksMahasiswa < 0 || indeksMahasiswa >= jumlahMahasiswa) {
        printf("  [!] Data mahasiswa tidak ditemukan.\n");
    } else {
        printf("  NIM     : %s\n", nimMahasiswa[indeksMahasiswa]);
        printf("  Nama    : %s\n", namaMahasiswa[indeksMahasiswa]);
        printf("  Jurusan : %s (Angkatan %d)\n\n", jurusanMahasiswa[indeksMahasiswa], angkatanMahasiswa[indeksMahasiswa]);

        garis(70, '=');
        printf("No | Kode | Mata Kuliah | SKS | NA | Huruf | BM | Predikat | Status\n");
        garis(70, '-');

        for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
            if (strcmp(nimPemilikNilai[indeksNilai], nimMahasiswa[indeksMahasiswa]) == 0) {
                indeksMataKuliah = cariIndeksMataKuliah(kodeMataKuliahNilai[indeksNilai]);
                if (indeksMataKuliah != -1) {
                    strcpy(namaMatkulTampil, namaMataKuliah[indeksMataKuliah]);
                    jumlahSks = sks[indeksMataKuliah];
                } else {
                    strcpy(namaMatkulTampil, "-");
                    jumlahSks = 0;
                }
                kelompok = indeksKelompokNilai(nilaiAkhir[indeksNilai]);
                nomorBaris++;
                printf("%d | %s | %s | %d | %g | %s | %g | %s | ",
                       nomorBaris, kodeMataKuliahNilai[indeksNilai], namaMatkulTampil, jumlahSks,
                       nilaiAkhir[indeksNilai], nilaiHuruf[indeksNilai], bobotMutu[indeksNilai], DAFTAR_PREDIKAT[kelompok]);

                if (nilaiAkhir[indeksNilai] >= NILAI_LULUS) {
                    printf("Lulus\n");
                } else {
                    printf("Tidak Lulus\n");
                }
            }
        }
        garis(70, '=');
        if (nomorBaris == 0) {
            printf("  Belum ada nilai yang diinput.\n");
        }
    }
}

/* Edit nilai komponen */
void editNilai(void) {
    int indeksMahasiswa, indeksMataKuliah, indeksNilai;
    float nilaiHadir, nilaiTugas, nilaiUTS, nilaiUAS;

    judul("EDIT NILAI MAHASISWA");

    if (jumlahNilai == 0) {
        printf("  Belum ada data nilai yang bisa diedit.\n");
        jeda();
        return;
    }

    indeksMahasiswa = pilihMahasiswaUntukNilai();
    indeksMataKuliah = pilihMataKuliahUntukNilai(indeksMahasiswa);
    if (indeksMataKuliah != -1) {
        indeksNilai = cariIndeksNilai(nimMahasiswa[indeksMahasiswa], kodeMataKuliah[indeksMataKuliah]);

        if (indeksNilai == -1) {
            printf("  [!] Belum ada nilai untuk mahasiswa & mata kuliah ini.\n");
            printf("      Gunakan menu Input Nilai terlebih dahulu.\n");
        } else {
            printf("  Nilai saat ini : Hadir %g | Tugas %g | UTS %g | UAS %g\n",
                   kehadiran[indeksNilai], tugas[indeksNilai], uts[indeksNilai], uas[indeksNilai]);
            printf("  Nilai Akhir    : %g (%s)\n\n", nilaiAkhir[indeksNilai], nilaiHuruf[indeksNilai]);
            printf("  Masukkan nilai baru (Enter = pertahankan nilai lama)\n");

            nilaiHadir = bacaBilanganDesimalEdit("  Kehadiran : ", kehadiran[indeksNilai], 0, 100);
            nilaiTugas = bacaBilanganDesimalEdit("  Tugas     : ", tugas[indeksNilai], 0, 100);
            nilaiUTS = bacaBilanganDesimalEdit("  UTS       : ", uts[indeksNilai], 0, 100);
            nilaiUAS = bacaBilanganDesimalEdit("  UAS       : ", uas[indeksNilai], 0, 100);

            if (konfirmasi("\n  Simpan perubahan? (y/n) : ") == 1) {
                simpanNilai(nimMahasiswa[indeksMahasiswa], kodeMataKuliah[indeksMataKuliah], nilaiHadir, nilaiTugas, nilaiUTS, nilaiUAS);
                hitungIP();

                printf("\n  [OK] Nilai berhasil diperbarui.\n");
                printf("  Nilai Akhir baru : %g | Huruf : %s | Bobot Mutu : %g\n",
                       nilaiAkhir[indeksNilai], nilaiHuruf[indeksNilai], bobotMutu[indeksNilai]);
            } else {
                printf("\n  Perubahan dibatalkan.\n");
            }
        }
    }
    jeda();
}

/* Hapus data penilaian */

/* Geser data nilai setelah indeks yang dihapus. */
void hapusNilaiPadaIndeks(int indeksNilai) {
    int posisi;

    if (indeksNilai >= 0 && indeksNilai < jumlahNilai) {
        for (posisi = indeksNilai; posisi < jumlahNilai - 1; posisi++) {
            strcpy(nimPemilikNilai[posisi], nimPemilikNilai[posisi + 1]);
            strcpy(kodeMataKuliahNilai[posisi], kodeMataKuliahNilai[posisi + 1]);
            kehadiran[posisi]  = kehadiran[posisi + 1];
            tugas[posisi]      = tugas[posisi + 1];
            uts[posisi]        = uts[posisi + 1];
            uas[posisi]        = uas[posisi + 1];
            nilaiAkhir[posisi] = nilaiAkhir[posisi + 1];
            strcpy(nilaiHuruf[posisi], nilaiHuruf[posisi + 1]);
            bobotMutu[posisi]      = bobotMutu[posisi + 1];
        }
        jumlahNilai--;
    }
}

void hapusNilai(void) {
    int indeksMahasiswa, indeksMataKuliah, indeksNilai;

    judul("HAPUS DATA PENILAIAN");

    if (jumlahNilai == 0) {
        printf("  Belum ada data nilai yang bisa dihapus.\n");
        jeda();
        return;
    }

    indeksMahasiswa = pilihMahasiswaUntukNilai();
    indeksMataKuliah = pilihMataKuliahUntukNilai(indeksMahasiswa);
    if (indeksMataKuliah != -1) {
        indeksNilai = cariIndeksNilai(nimMahasiswa[indeksMahasiswa], kodeMataKuliah[indeksMataKuliah]);

        if (indeksNilai == -1) {
            printf("  [!] Belum ada nilai untuk mahasiswa & mata kuliah ini.\n");
        } else {
            printf("  Hadir %g | Tugas %g | UTS %g | UAS %g\n",
                   kehadiran[indeksNilai], tugas[indeksNilai], uts[indeksNilai], uas[indeksNilai]);
            printf("  Nilai Akhir %g (%s)\n\n", nilaiAkhir[indeksNilai], nilaiHuruf[indeksNilai]);

            if (konfirmasi("  Yakin hapus data penilaian ini? (y/n) : ") == 1) {
                hapusNilaiPadaIndeks(indeksNilai);
                hitungIP();
                printf("\n  [OK] Data penilaian berhasil dihapus.\n");
            } else {
                printf("\n  Penghapusan dibatalkan.\n");
            }
        }
    }
    jeda();
}
