/*
 * penilaian.c - Modul Penilaian (Anggota 3)
 * Tugas 27 - 33
 *
 * Tidak ada variabel/konstanta milik sendiri di level file: semua array dan
 * konstanta diambil dari data.h.
 *
 * Kode ini HANYA memakai materi dari PDF Praktikum 2 - 10:
 *   printf (%d %f %g %c %s, \n, \t), #include, #define, variabel & operator,
 *   if / if-else / else-if / switch, for / while / do-while, nested loop,
 *   break / continue, fungsi (return, void, prototipe, call by value,
 *   call by pointer), array 1 dimensi & 2 dimensi, array sebagai parameter,
 *   string (strcpy, strcmp) dan fungsi pustaka stdio.h / string.h.
 *
 *  27. inputNilai(), simpanNilai()                    -> input kehadiran, tugas, UTS, UAS
 *  28. nilaiValid(), bacaKomponen()                   -> validasi rentang 0 - 100
 *  29. hitungNA(), hitungSatuNilai(), hitungNilai()   -> nilai akhir sesuai bobot persentase
 *  30. konversiNilai(), predikatNilai()               -> nilai angka -> huruf + bobot mutu
 *  31. tampilNilai(), tampilNilaiMahasiswa(),
 *      tampilNilaiAkhirMahasiswa()                    -> tampilan Dosen & Mahasiswa
 *  32. editNilai()
 *  33. hapusNilai(), hapusNilaiIndex()
 */
#include <stdio.h>
#include <string.h>
#include "data.h"

/* ================================================================== */
/*                          FUNGSI BANTU                              */
/* ================================================================== */

/* [28] Mengembalikan 1 jika nilai berada pada rentang 0 - 100, selain itu 0 */
int nilaiValid(float v)
{
    if (v >= 0 && v <= 100)
        return(1);
    else
        return(0);
}

/* [30] Konversi nilai akhir (angka) -> nilai huruf + bobot mutu
 *  85-100 A 4.0 | 80-84 B+ 3.5 | 75-79 B 3.0 | 70-74 C+ 2.5
 *  60-69  C 2.0 | 50-59 D 1.0  | 0-49  E 0.0
 * huruf = array char (hasil disalin dengan strcpy)
 * bm    = call by pointer (nilai bobot mutu dikembalikan lewat parameter) */
void konversiNilai(float na, char huruf[], float *bm)
{
    if (na >= 85) {
        strcpy(huruf, "A");
        *bm = 4.0;
    } else if (na >= 80) {
        strcpy(huruf, "B+");
        *bm = 3.5;
    } else if (na >= 75) {
        strcpy(huruf, "B");
        *bm = 3.0;
    } else if (na >= 70) {
        strcpy(huruf, "C+");
        *bm = 2.5;
    } else if (na >= 60) {
        strcpy(huruf, "C");
        *bm = 2.0;
    } else if (na >= 50) {
        strcpy(huruf, "D");
        *bm = 1.0;
    } else {
        strcpy(huruf, "E");
        *bm = 0.0;
    }
}

/* [30] Keterangan predikat dari nilai huruf (disalin ke array hasil) */
void predikatNilai(char huruf[], char hasil[])
{
    if (strcmp(huruf, "A") == 0)
        strcpy(hasil, "Sangat Baik");
    else if (strcmp(huruf, "B+") == 0)
        strcpy(hasil, "Baik Sekali");
    else if (strcmp(huruf, "B") == 0)
        strcpy(hasil, "Baik");
    else if (strcmp(huruf, "C+") == 0)
        strcpy(hasil, "Cukup Baik");
    else if (strcmp(huruf, "C") == 0)
        strcpy(hasil, "Cukup");
    else if (strcmp(huruf, "D") == 0)
        strcpy(hasil, "Kurang");
    else
        strcpy(hasil, "Tidak Lulus");
}

/* [28] Baca 1 komponen nilai, diulang terus sampai berada pada rentang 0 - 100 */
float bacaKomponen(char prompt[])
{
    float v;

    do {
        v = bacaFloat(prompt, 0, 100);
        if (nilaiValid(v) == 0)
            printf("  [!] Nilai harus berada pada rentang 0 - 100.\n");
    } while (nilaiValid(v) == 0);

    return(v);
}

/* [28] Versi edit: tekan Enter = pakai nilai lama */
float bacaKomponenEdit(char prompt[], float lama)
{
    float v;

    do {
        v = bacaFloatEdit(prompt, lama, 0, 100);
        if (nilaiValid(v) == 0)
            printf("  [!] Nilai harus berada pada rentang 0 - 100.\n");
    } while (nilaiValid(v) == 0);

    return(v);
}

/* Daftar ringkas mahasiswa (muat di layar 60 kolom) agar NIM bisa dilihat */
void daftarMahasiswaRingkas(void)
{
    int i;

    printf("  DAFTAR MAHASISWA\n");
    garis(60, '-');
    printf("  %-3s %-15s %-22s %-12s\n", "No", "NIM", "Nama", "Jurusan");
    garis(60, '-');
    if (jumlahMahasiswa == 0) {
        printf("  (belum ada data mahasiswa)\n");
    } else {
        for (i = 0; i < jumlahMahasiswa; i++)
            printf("  %-3d %-15.15s %-22.22s %-12.12s\n",
                   i + 1, nim[i], nama[i], jurusan[i]);
    }
    garis(60, '-');
}

/* Daftar ringkas mata kuliah agar kode bisa dilihat */
void daftarMatkulRingkas(void)
{
    int i;

    printf("  DAFTAR MATA KULIAH\n");
    garis(60, '-');
    printf("  %-3s %-10s %-34s %3s\n", "No", "Kode", "Nama Mata Kuliah", "SKS");
    garis(60, '-');
    if (jumlahMatkul == 0) {
        printf("  (belum ada data mata kuliah)\n");
    } else {
        for (i = 0; i < jumlahMatkul; i++)
            printf("  %-3d %-10.10s %-34.34s %3d\n",
                   i + 1, kodeMatkul[i], namaMatkul[i], sks[i]);
    }
    garis(60, '-');
}

/* Minta NIM + Kode Mata Kuliah dan pastikan keduanya terdaftar.
 * iM dan iK (call by pointer) diisi indeks mahasiswa & mata kuliah.
 * Mengembalikan 1 jika keduanya ditemukan, 0 jika tidak. */
int pilihMhsMatkul(char nimIn[], char kodeIn[], int *iM, int *iK)
{
    int hasil = 0;

    daftarMahasiswaRingkas();
    printf("\n");
    bacaStringWajib("  NIM Mahasiswa    : ", nimIn, 20);
    *iM = cariIndexMhs(nimIn);

    if (*iM == -1) {
        printf("\n  [!] NIM %s tidak ditemukan.\n", nimIn);
    } else {
        printf("\n");
        daftarMatkulRingkas();
        printf("\n");
        bacaStringWajib("  Kode Mata Kuliah : ", kodeIn, 15);
        keHurufBesar(kodeIn);
        *iK = cariIndexMatkul(kodeIn);

        if (*iK == -1) {
            printf("\n  [!] Kode mata kuliah %s tidak ditemukan.\n", kodeIn);
        } else {
            printf("\n  Mahasiswa   : %s - %s\n", nim[*iM], nama[*iM]);
            printf("  Mata Kuliah : %s - %s (%d SKS)\n\n",
                   kodeMatkul[*iK], namaMatkul[*iK], sks[*iK]);
            hasil = 1;
        }
    }
    return(hasil);
}

/* ================================================================== */
/*                    [29] PERHITUNGAN NILAI AKHIR                    */
/* ================================================================== */

/* NA = (H*bobotH + T*bobotT + UTS*bobotUTS + UAS*bobotUAS) / 100
 * Hasil dibulatkan 2 desimal (lewat variabel int) supaya konversi huruf tidak
 * meleset karena pecahan float, mis. 84.9999 padahal seharusnya 85. */
float hitungNA(float h, float t, float u, float a)
{
    float na;
    int   bulat;

    na = (h * BOBOT_HADIR + t * BOBOT_TUGAS + u * BOBOT_UTS + a * BOBOT_UAS) / 100;
    bulat = na * 100 + 0.5;
    na = bulat / 100.0;

    return(na);
}

/* Hitung NA, nilai huruf, dan bobot mutu untuk 1 data nilai (indeks k) */
void hitungSatuNilai(int k)
{
    if (k >= 0 && k < jumlahNilai) {
        nilaiAkhir[k] = hitungNA(kehadiran[k], tugas[k], uts[k], uas[k]);
        konversiNilai(nilaiAkhir[k], nilaiHuruf[k], &bobot[k]);
    }
}

/* Hitung ulang seluruh data nilai (dan perbarui IP semua mahasiswa) */
void hitungNilai(void)
{
    int k;

    for (k = 0; k < jumlahNilai; k++)
        hitungSatuNilai(k);

    hitungIP();
    printf("  %d data nilai berhasil dihitung ulang.\n", jumlahNilai);
}

/* ================================================================== */
/*                       PENCARIAN & PENYIMPANAN                      */
/* ================================================================== */

/* Cari data nilai berdasarkan pasangan NIM + Kode MK. -1 jika tidak ada */
int cariIndexNilai(const char nimCari[], const char kode[])
{
    int i, hasil = -1;

    for (i = 0; i < jumlahNilai; i++) {
        if (strcmp(nimNilai[i], nimCari) == 0 && strcmp(kodeNilai[i], kode) == 0) {
            hasil = i;
            break;
        }
    }
    return(hasil);
}

/* Simpan nilai satu mahasiswa untuk satu mata kuliah.
 *  - pasangan NIM+Kode belum ada -> ditambahkan, sudah ada -> komponennya diperbarui
 *  - mengembalikan 0 jika NIM/Kode tidak terdaftar, nilai di luar 0-100, atau array penuh
 *  - mengembalikan 1 jika berhasil (bisa dipakai isiDataContoh() di main.c) */
int simpanNilai(const char nimCari[], const char kode[],
                float h, float t, float u, float a)
{
    int k, hasil = 0;

    if (cariIndexMhs(nimCari) != -1 && cariIndexMatkul(kode) != -1 &&
        nilaiValid(h) == 1 && nilaiValid(t) == 1 &&
        nilaiValid(u) == 1 && nilaiValid(a) == 1) {

        k = cariIndexNilai(nimCari, kode);

        if (k == -1 && jumlahNilai < MAX_NILAI) {
            k = jumlahNilai;
            strcpy(nimNilai[k], nimCari);
            strcpy(kodeNilai[k], kode);
            jumlahNilai++;
        }

        if (k != -1) {
            kehadiran[k] = h;
            tugas[k]     = t;
            uts[k]       = u;
            uas[k]       = a;
            hitungSatuNilai(k);
            hasil = 1;
        }
    }
    return(hasil);
}

/* ================================================================== */
/*                      [27] INPUT NILAI KOMPONEN                     */
/* ================================================================== */
void inputNilai(void)
{
    char  nimIn[20], kodeIn[15], huruf[3], pred[20];
    int   iM, iK, lanjut = 1;
    float h, t, u, a, na, bm;

    do {
        bersihLayar();
        judul("INPUT NILAI MAHASISWA");

        if (jumlahMahasiswa == 0 || jumlahMatkul == 0) {
            printf("  [!] Data mahasiswa atau mata kuliah masih kosong.\n");
            jeda();
            lanjut = 0;
        } else if (jumlahNilai >= MAX_NILAI) {
            printf("  [!] Penyimpanan nilai penuh (maksimal %d data).\n", MAX_NILAI);
            jeda();
            lanjut = 0;
        } else {
            if (pilihMhsMatkul(nimIn, kodeIn, &iM, &iK) == 1) {
                if (cariIndexNilai(nim[iM], kodeMatkul[iK]) != -1) {
                    printf("  [!] Nilai untuk mahasiswa & mata kuliah ini sudah ada.\n");
                    printf("      Gunakan menu Edit Nilai untuk mengubahnya.\n");
                } else {
                    printf("  Masukkan nilai komponen (skala 0 - 100)\n");
                    h = bacaKomponen("  Kehadiran : ");
                    t = bacaKomponen("  Tugas     : ");
                    u = bacaKomponen("  UTS       : ");
                    a = bacaKomponen("  UAS       : ");

                    na = hitungNA(h, t, u, a);
                    konversiNilai(na, huruf, &bm);
                    predikatNilai(huruf, pred);
                    printf("\n  Nilai Akhir : %g | Huruf : %s | Bobot Mutu : %g (%s)\n\n",
                           na, huruf, bm, pred);

                    if (konfirmasi("  Simpan nilai ini? (y/n) : ") == 1) {
                        if (simpanNilai(nim[iM], kodeMatkul[iK], h, t, u, a) == 1) {
                            hitungIP();
                            printf("\n  [OK] Nilai berhasil disimpan.\n");
                        } else {
                            printf("\n  [!] Nilai gagal disimpan.\n");
                        }
                    } else {
                        printf("\n  Penyimpanan dibatalkan.\n");
                    }
                }
            }
            lanjut = konfirmasi("\n  Input nilai lagi? (y/n) : ");
        }
    } while (lanjut == 1);
}

/* ================================================================== */
/*                     [31] TAMPILAN DAFTAR NILAI                     */
/* ================================================================== */

/* Tampilan Dosen: rekap seluruh data nilai */
void tampilNilai(void)
{
    int  k, iM;
    char namaTampil[50];

    bersihLayar();
    judul("DAFTAR NILAI SELURUH MAHASISWA");

    if (jumlahNilai == 0) {
        printf("  Belum ada data nilai.\n");
    } else {
        garis(78, '=');
        printf("No | NIM | Kode | Hadir | Tugas | UTS | UAS | NA | Huruf | BM | Nama\n");
        garis(78, '-');

        for (k = 0; k < jumlahNilai; k++) {
            iM = cariIndexMhs(nimNilai[k]);
            if (iM != -1)
                strcpy(namaTampil, nama[iM]);
            else
                strcpy(namaTampil, "-");

            printf("%d | %s | %s | %g | %g | %g | %g | %g | %s | %g | %s\n",
                   k + 1, nimNilai[k], kodeNilai[k],
                   kehadiran[k], tugas[k], uts[k], uas[k],
                   nilaiAkhir[k], nilaiHuruf[k], bobot[k], namaTampil);
        }
        garis(78, '=');
        printf("  Total data nilai : %d\n", jumlahNilai);
    }
    jeda();
}

/* Komponen nilai milik 1 mahasiswa (idx = indeks di array mahasiswa).
 * Fungsi ini hanya mencetak; pemanggil (menu) yang mengurus jeda(). */
void tampilNilaiMahasiswa(int idx)
{
    int  k, m, no = 0, sksMk;
    char namaMk[50];

    if (idx < 0 || idx >= jumlahMahasiswa) {
        printf("  [!] Data mahasiswa tidak ditemukan.\n");
    } else {
        printf("  NIM     : %s\n", nim[idx]);
        printf("  Nama    : %s\n", nama[idx]);
        printf("  Jurusan : %s (Angkatan %d)\n", jurusan[idx], angkatan[idx]);
        printf("  Bobot   : Hadir %d persen, Tugas %d persen, UTS %d persen, UAS %d persen\n\n",
               BOBOT_HADIR, BOBOT_TUGAS, BOBOT_UTS, BOBOT_UAS);

        garis(70, '=');
        printf("No | Kode | Mata Kuliah | SKS | Hadir | Tugas | UTS | UAS\n");
        garis(70, '-');

        for (k = 0; k < jumlahNilai; k++) {
            if (strcmp(nimNilai[k], nim[idx]) == 0) {
                m = cariIndexMatkul(kodeNilai[k]);
                if (m != -1) {
                    strcpy(namaMk, namaMatkul[m]);
                    sksMk = sks[m];
                } else {
                    strcpy(namaMk, "-");
                    sksMk = 0;
                }
                no++;
                printf("%d | %s | %s | %d | %g | %g | %g | %g\n",
                       no, kodeNilai[k], namaMk, sksMk,
                       kehadiran[k], tugas[k], uts[k], uas[k]);
            }
        }
        garis(70, '=');
        if (no == 0)
            printf("  Belum ada nilai yang diinput.\n");
    }
}

/* Nilai akhir + huruf milik 1 mahasiswa. Hanya mencetak (tanpa jeda). */
void tampilNilaiAkhirMahasiswa(int idx)
{
    int  k, m, no = 0, sksMk;
    char namaMk[50], pred[20];

    if (idx < 0 || idx >= jumlahMahasiswa) {
        printf("  [!] Data mahasiswa tidak ditemukan.\n");
    } else {
        printf("  NIM     : %s\n", nim[idx]);
        printf("  Nama    : %s\n", nama[idx]);
        printf("  Jurusan : %s (Angkatan %d)\n\n", jurusan[idx], angkatan[idx]);

        garis(70, '=');
        printf("No | Kode | Mata Kuliah | SKS | NA | Huruf | BM | Predikat | Status\n");
        garis(70, '-');

        for (k = 0; k < jumlahNilai; k++) {
            if (strcmp(nimNilai[k], nim[idx]) == 0) {
                m = cariIndexMatkul(kodeNilai[k]);
                if (m != -1) {
                    strcpy(namaMk, namaMatkul[m]);
                    sksMk = sks[m];
                } else {
                    strcpy(namaMk, "-");
                    sksMk = 0;
                }
                predikatNilai(nilaiHuruf[k], pred);
                no++;
                printf("%d | %s | %s | %d | %g | %s | %g | %s | ",
                       no, kodeNilai[k], namaMk, sksMk,
                       nilaiAkhir[k], nilaiHuruf[k], bobot[k], pred);

                if (nilaiAkhir[k] >= NILAI_LULUS)
                    printf("Lulus\n");
                else
                    printf("Tidak Lulus\n");
            }
        }
        garis(70, '=');
        if (no == 0)
            printf("  Belum ada nilai yang diinput.\n");
    }
}

/* ================================================================== */
/*                      [32] EDIT NILAI KOMPONEN                      */
/* ================================================================== */
void editNilai(void)
{
    char  nimIn[20], kodeIn[15];
    int   iM, iK, k;
    float h, t, u, a;

    bersihLayar();
    judul("EDIT NILAI MAHASISWA");

    if (jumlahNilai == 0) {
        printf("  Belum ada data nilai yang bisa diedit.\n");
    } else if (pilihMhsMatkul(nimIn, kodeIn, &iM, &iK) == 1) {
        k = cariIndexNilai(nim[iM], kodeMatkul[iK]);

        if (k == -1) {
            printf("  [!] Belum ada nilai untuk mahasiswa & mata kuliah ini.\n");
            printf("      Gunakan menu Input Nilai terlebih dahulu.\n");
        } else {
            printf("  Nilai saat ini : Hadir %g | Tugas %g | UTS %g | UAS %g\n",
                   kehadiran[k], tugas[k], uts[k], uas[k]);
            printf("  Nilai Akhir    : %g (%s)\n\n", nilaiAkhir[k], nilaiHuruf[k]);
            printf("  Masukkan nilai baru (Enter = pertahankan nilai lama)\n");

            h = bacaKomponenEdit("  Kehadiran : ", kehadiran[k]);
            t = bacaKomponenEdit("  Tugas     : ", tugas[k]);
            u = bacaKomponenEdit("  UTS       : ", uts[k]);
            a = bacaKomponenEdit("  UAS       : ", uas[k]);

            if (konfirmasi("\n  Simpan perubahan? (y/n) : ") == 1) {
                kehadiran[k] = h;
                tugas[k]     = t;
                uts[k]       = u;
                uas[k]       = a;
                hitungSatuNilai(k);
                hitungIP();

                printf("\n  [OK] Nilai berhasil diperbarui.\n");
                printf("  Nilai Akhir baru : %g | Huruf : %s | Bobot Mutu : %g\n",
                       nilaiAkhir[k], nilaiHuruf[k], bobot[k]);
            } else {
                printf("\n  Perubahan dibatalkan.\n");
            }
        }
    }
    jeda();
}

/* ================================================================== */
/*                      [33] HAPUS DATA PENILAIAN                     */
/* ================================================================== */

/* Hapus data nilai pada indeks k, lalu geser elemen di belakangnya ke depan.
 * Catatan untuk pemanggil yang menghapus dalam LOOP (mis. hapusMahasiswa,
 * hapusMatkul): telusuri dari indeks TERBESAR ke 0 agar pergeseran tidak
 * membuat data terlewat. */
void hapusNilaiIndex(int k)
{
    int i;

    if (k >= 0 && k < jumlahNilai) {
        for (i = k; i < jumlahNilai - 1; i++) {
            strcpy(nimNilai[i], nimNilai[i + 1]);
            strcpy(kodeNilai[i], kodeNilai[i + 1]);
            kehadiran[i]  = kehadiran[i + 1];
            tugas[i]      = tugas[i + 1];
            uts[i]        = uts[i + 1];
            uas[i]        = uas[i + 1];
            nilaiAkhir[i] = nilaiAkhir[i + 1];
            strcpy(nilaiHuruf[i], nilaiHuruf[i + 1]);
            bobot[i]      = bobot[i + 1];
        }
        jumlahNilai--;
    }
}

void hapusNilai(void)
{
    char nimIn[20], kodeIn[15];
    int  iM, iK, k;

    bersihLayar();
    judul("HAPUS DATA PENILAIAN");

    if (jumlahNilai == 0) {
        printf("  Belum ada data nilai yang bisa dihapus.\n");
    } else if (pilihMhsMatkul(nimIn, kodeIn, &iM, &iK) == 1) {
        k = cariIndexNilai(nim[iM], kodeMatkul[iK]);

        if (k == -1) {
            printf("  [!] Belum ada nilai untuk mahasiswa & mata kuliah ini.\n");
        } else {
            printf("  Hadir %g | Tugas %g | UTS %g | UAS %g\n",
                   kehadiran[k], tugas[k], uts[k], uas[k]);
            printf("  Nilai Akhir %g (%s)\n\n", nilaiAkhir[k], nilaiHuruf[k]);

            if (konfirmasi("  Yakin hapus data penilaian ini? (y/n) : ") == 1) {
                hapusNilaiIndex(k);
                hitungIP();
                printf("\n  [OK] Data penilaian berhasil dihapus.\n");
            } else {
                printf("\n  Penghapusan dibatalkan.\n");
            }
        }
    }
    jeda();
}
