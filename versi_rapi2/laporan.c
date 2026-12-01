/* Laporan IP, ranking, transkrip, dan statistik akademik. */
#include <stdio.h>
#include <string.h>
#include "data.h"

/* Hasil total SKS menggunakan indeks yang sama dengan array mahasiswa. */
static int totalSksMahasiswa[MAX_MAHASISWA];

static int nilaiHampirSama(float pertama, float kedua) {
    float selisih = pertama - kedua;

    if (selisih < 0) {
        selisih = -selisih;
    }
    return selisih < 0.001f;
}

static int nilaiLebihKecil(float pertama, float kedua) {
    return pertama < kedua && !nilaiHampirSama(pertama, kedua);
}

static int jumlahNilaiMahasiswa(const char nimCari[]) {
    int indeksNilai, jumlah = 0;

    for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
        if (strcmp(nimPemilikNilai[indeksNilai], nimCari) == 0) {
            jumlah++;
        }
    }
    return jumlah;
}

/* IP = jumlah (bobot mutu x SKS) dibagi total SKS. */
static void hitungIPSatu(int indeksMahasiswa) {
    int indeksNilai, indeksMataKuliah, totalSks = 0;
    int ipPerseratus;
    float jumlahMutu = 0.0f;
    float ip;

    for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
        if (strcmp(nimPemilikNilai[indeksNilai], nimMahasiswa[indeksMahasiswa]) == 0) {
            indeksMataKuliah = cariIndeksMataKuliah(kodeMataKuliahNilai[indeksNilai]);
            if (indeksMataKuliah != -1) {
                jumlahMutu += bobotMutu[indeksNilai] * sks[indeksMataKuliah];
                totalSks += sks[indeksMataKuliah];
            }
        }
    }

    totalSksMahasiswa[indeksMahasiswa] = totalSks;
    ipMahasiswa[indeksMahasiswa] = 0.0f;
    if (totalSks > 0) {
        ip = jumlahMutu / totalSks;
        ipPerseratus = ip * 100.0f + 0.5f;
        ipMahasiswa[indeksMahasiswa] = ipPerseratus / 100.0f;
    }
}

/* Rata-rata nilai akhir satu mahasiswa (dipakai sebagai pemisah saat IP sama) */
static float rataNilaiMahasiswa(const char nimCari[]) {
    int indeksNilai, jumlah = 0;
    float jumlahNilaiAkhir = 0.0f;

    for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
        if (strcmp(nimPemilikNilai[indeksNilai], nimCari) == 0) {
            jumlahNilaiAkhir += nilaiAkhir[indeksNilai];
            jumlah++;
        }
    }
    if (jumlah > 0) {
        return jumlahNilaiAkhir / jumlah;
    }
    return 0.0f;
}

/* Indeks prestasi (ip) semester */

/* Isi ipMhs[] untuk semua mahasiswa */
void hitungIP(void) {
    int indeksMahasiswa;

    for (indeksMahasiswa = 0; indeksMahasiswa < jumlahMahasiswa; indeksMahasiswa++) {
        hitungIPSatu(indeksMahasiswa);
    }
}

/* Tampilkan IP satu mahasiswa (hanya mencetak, tanpa jeda) */
void tampilIPMahasiswa(int indeksMahasiswa) {
    if (indeksMahasiswa < 0 || indeksMahasiswa >= jumlahMahasiswa) {
        printf("  [!] Data mahasiswa tidak ditemukan.\n");
        return;
    }

    hitungIPSatu(indeksMahasiswa);

    printf("\n  Jumlah mata kuliah : %d\n", jumlahNilaiMahasiswa(nimMahasiswa[indeksMahasiswa]));
    printf("  Total SKS          : %d\n", totalSksMahasiswa[indeksMahasiswa]);
    printf("  IP Semester        : %.2f  (skala 4.00)\n", ipMahasiswa[indeksMahasiswa]);
    printf("  Rumus              : IP = SUM(Bobot Mutu x SKS) / SUM(SKS)\n");
}

/* Ranking mahasiswa */

/* Urutkan indeks berdasarkan IP, lalu rata-rata nilai jika IP sama. */
static void rankingIP(void) {
    int urutanMahasiswa[MAX_MAHASISWA];
    float rataNilai[MAX_MAHASISWA];
    int jumlahPeserta = 0, peringkat = 0;
    int posisi, posisiBanding, indeksPertama, indeksKedua;
    int ipSama, rataSama;

    judul("RANKING MAHASISWA BERDASARKAN IP");
    hitungIP();

    for (posisi = 0; posisi < jumlahMahasiswa; posisi++) {
        rataNilai[posisi] = rataNilaiMahasiswa(nimMahasiswa[posisi]);
        if (jumlahNilaiMahasiswa(nimMahasiswa[posisi]) > 0) {
            urutanMahasiswa[jumlahPeserta] = posisi;
            jumlahPeserta++;
        }
    }

    if (jumlahPeserta == 0) {
        printf("  Belum ada data nilai untuk diranking.\n");
        jeda();
        return;
    }

    /* Bandingkan dua peserta yang bersebelahan dan tukar jika perlu. */
    for (posisi = 0; posisi < jumlahPeserta - 1; posisi++) {
        for (posisiBanding = 0; posisiBanding < jumlahPeserta - 1 - posisi; posisiBanding++) {
            indeksPertama = urutanMahasiswa[posisiBanding];
            indeksKedua = urutanMahasiswa[posisiBanding + 1];
            ipSama = nilaiHampirSama(ipMahasiswa[indeksPertama], ipMahasiswa[indeksKedua]);

            if (nilaiLebihKecil(ipMahasiswa[indeksPertama], ipMahasiswa[indeksKedua]) ||
                (ipSama && nilaiLebihKecil(rataNilai[indeksPertama], rataNilai[indeksKedua]))) {
                urutanMahasiswa[posisiBanding] = indeksKedua;
                urutanMahasiswa[posisiBanding + 1] = indeksPertama;
            }
        }
    }

    garis(59, '=');
    printf("%-4s %-12s %-22s %4s %7s %5s\n",
           "Rank", "NIM", "Nama", "SKS", "Rata-NA", "IP");
    garis(59, '-');

    for (posisi = 0; posisi < jumlahPeserta; posisi++) {
        indeksPertama = urutanMahasiswa[posisi];
        if (posisi == 0) {
            peringkat = 1;
        } else {
            indeksKedua = urutanMahasiswa[posisi - 1];
            ipSama = nilaiHampirSama(ipMahasiswa[indeksPertama], ipMahasiswa[indeksKedua]);
            rataSama = nilaiHampirSama(rataNilai[indeksPertama], rataNilai[indeksKedua]);
            if (!ipSama || !rataSama) {
                peringkat = posisi + 1;
            }
        }
        printf("%-4d %-12.12s %-22.22s %4d %7.2f %5.2f\n",
               peringkat, nimMahasiswa[indeksPertama], namaMahasiswa[indeksPertama],
               totalSksMahasiswa[indeksPertama], rataNilai[indeksPertama], ipMahasiswa[indeksPertama]);
    }
    garis(59, '=');
    printf("  Jumlah mahasiswa diranking : %d\n", jumlahPeserta);
    jeda();
}

/* Ranking nilai akhir pada satu mata kuliah */
static void rankingMataKuliah(void) {
    char kode[15], namaTampil[50];
    int urutanNilai[MAX_NILAI];
    int jumlahPeserta = 0, peringkat = 0;
    int indeksNilai, indeksMataKuliah, indeksMahasiswa;
    int posisi, posisiBanding, indeksPertama, indeksKedua;

    judul("RANKING NILAI PER MATA KULIAH");

    if (jumlahMataKuliah == 0) {
        printf("  Belum ada data mata kuliah.\n");
        jeda();
        return;
    }

    daftarMataKuliahRingkas();
    printf("\n");
    bacaStringWajib("  Kode Mata Kuliah : ", kode, 15);
    keHurufBesar(kode);
    indeksMataKuliah = cariIndeksMataKuliah(kode);
    if (indeksMataKuliah == -1) {
        printf("\n  [!] Kode mata kuliah %s tidak ditemukan.\n", kode);
        jeda();
        return;
    }

    for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
        if (strcmp(kodeMataKuliahNilai[indeksNilai], kodeMataKuliah[indeksMataKuliah]) == 0) {
            urutanNilai[jumlahPeserta] = indeksNilai;
            jumlahPeserta++;
        }
    }

    printf("\n  Mata Kuliah : %s - %s (%d SKS)\n\n", kodeMataKuliah[indeksMataKuliah], namaMataKuliah[indeksMataKuliah], sks[indeksMataKuliah]);

    if (jumlahPeserta == 0) {
        printf("  Belum ada nilai pada mata kuliah ini.\n");
        jeda();
        return;
    }

    /* Urutkan peserta dari nilai akhir tertinggi. */
    for (posisi = 0; posisi < jumlahPeserta - 1; posisi++) {
        for (posisiBanding = 0; posisiBanding < jumlahPeserta - 1 - posisi; posisiBanding++) {
            indeksPertama = urutanNilai[posisiBanding];
            indeksKedua = urutanNilai[posisiBanding + 1];
            if (nilaiLebihKecil(nilaiAkhir[indeksPertama], nilaiAkhir[indeksKedua])) {
                urutanNilai[posisiBanding] = indeksKedua;
                urutanNilai[posisiBanding + 1] = indeksPertama;
            }
        }
    }

    garis(54, '=');
    printf("%-4s %-12s %-22s %7s %-5s\n", "Rank", "NIM", "Nama", "NA", "Huruf");
    garis(54, '-');

    for (posisi = 0; posisi < jumlahPeserta; posisi++) {
        indeksPertama = urutanNilai[posisi];
        if (posisi == 0) {
            peringkat = 1;
        } else if (!nilaiHampirSama(nilaiAkhir[indeksPertama], nilaiAkhir[urutanNilai[posisi - 1]])) {
            peringkat = posisi + 1;
        }
        indeksMahasiswa = cariIndeksMahasiswa(nimPemilikNilai[indeksPertama]);
        if (indeksMahasiswa == -1) {
            strcpy(namaTampil, "-");
        } else {
            strcpy(namaTampil, namaMahasiswa[indeksMahasiswa]);
        }
        printf("%-4d %-12.12s %-22.22s %7.2f %-5s\n",
               peringkat, nimPemilikNilai[indeksPertama], namaTampil,
               nilaiAkhir[indeksPertama], nilaiHuruf[indeksPertama]);
    }
    garis(54, '=');
    printf("  Jumlah peserta : %d\n", jumlahPeserta);
    jeda();
}

void rankingMahasiswa(void) {
    int pilihanMenu;

    do {
        judul("RANKING MAHASISWA");
        printf("  1. Ranking berdasarkan IP semester\n");
        printf("  2. Ranking nilai akhir per mata kuliah\n");
        printf("  0. Kembali\n");
        garis(40, '-');
        pilihanMenu = bacaBilanganBulat("  Pilih menu : ", 0, 2);

        switch (pilihanMenu) {
            case 1:
                rankingIP();
                break;
            case 2:
                rankingMataKuliah();
                break;
            default:
                break;
        }
    } while (pilihanMenu != 0);
}

/* Rekapitulasi & laporan */

/* Laporan 1: rekap statistik per mata kuliah */
static void laporanPerMataKuliah(void) {
    int indeksMataKuliah, indeksNilai, jumlahPeserta, jumlahLulus;
    float jumlahNilaiAkhir, nilaiTertinggi, nilaiTerendah, nilaiPeserta;

    judul("REKAP NILAI PER MATA KULIAH");

    if (jumlahMataKuliah == 0) {
        printf("  Belum ada data mata kuliah.\n");
        jeda();
        return;
    }

    garis(79, '=');
    printf("%-8s %-24s %3s %7s %7s %6s %6s %5s %5s\n",
           "Kode", "Mata Kuliah", "SKS", "Peserta", "Rata2", "Maks", "Min", "Lulus", "Gagal");
    garis(79, '-');

    for (indeksMataKuliah = 0; indeksMataKuliah < jumlahMataKuliah; indeksMataKuliah++) {
        jumlahPeserta = 0;
        jumlahLulus = 0;
        jumlahNilaiAkhir = 0.0f;
        nilaiTertinggi = 0.0f;
        nilaiTerendah = 100.0f;

        for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
            if (strcmp(kodeMataKuliahNilai[indeksNilai], kodeMataKuliah[indeksMataKuliah]) == 0) {
                nilaiPeserta = nilaiAkhir[indeksNilai];
                jumlahPeserta++;
                jumlahNilaiAkhir += nilaiPeserta;
                if (nilaiPeserta > nilaiTertinggi) {
                    nilaiTertinggi = nilaiPeserta;
                }
                if (nilaiPeserta < nilaiTerendah) {
                    nilaiTerendah = nilaiPeserta;
                }
                if (nilaiPeserta >= NILAI_LULUS) {
                    jumlahLulus++;
                }
            }
        }

        if (jumlahPeserta == 0) {
            printf("%-8.8s %-24.24s %3d %7d %7s %6s %6s %5s %5s\n",
                   kodeMataKuliah[indeksMataKuliah], namaMataKuliah[indeksMataKuliah], sks[indeksMataKuliah], 0, "-", "-", "-", "-", "-");
        } else {
            printf("%-8.8s %-24.24s %3d %7d %7.2f %6.2f %6.2f %5d %5d\n",
                   kodeMataKuliah[indeksMataKuliah], namaMataKuliah[indeksMataKuliah], sks[indeksMataKuliah], jumlahPeserta,
                   jumlahNilaiAkhir / jumlahPeserta, nilaiTertinggi, nilaiTerendah, jumlahLulus, jumlahPeserta - jumlahLulus);
        }
    }
    garis(79, '=');
    printf("  Lulus = nilai akhir >= %.0f\n", NILAI_LULUS);
    jeda();
}

/* Laporan 2: rekap IP seluruh mahasiswa */
static void rekapIPSemua(void) {
    int indeksMahasiswa, jumlahMatkulDinilai;

    judul("REKAP IP SELURUH MAHASISWA");

    if (jumlahMahasiswa == 0) {
        printf("  Belum ada data mahasiswa.\n");
        jeda();
        return;
    }

    hitungIP();

    garis(72, '=');
    printf("%-3s %-12s %-20s %-14s %4s %3s %4s %5s\n",
           "No", "NIM", "Nama", "Jurusan", "Akt.", "MK", "SKS", "IP");
    garis(72, '-');

    for (indeksMahasiswa = 0; indeksMahasiswa < jumlahMahasiswa; indeksMahasiswa++) {
        jumlahMatkulDinilai = jumlahNilaiMahasiswa(nimMahasiswa[indeksMahasiswa]);
        if (jumlahMatkulDinilai == 0) {
            printf("%-3d %-12.12s %-20.20s %-14.14s %4d %3d %4d %5s\n",
                   indeksMahasiswa + 1, nimMahasiswa[indeksMahasiswa], namaMahasiswa[indeksMahasiswa], jurusanMahasiswa[indeksMahasiswa], angkatanMahasiswa[indeksMahasiswa], 0, 0, "-");
        } else {
            printf("%-3d %-12.12s %-20.20s %-14.14s %4d %3d %4d %5.2f\n",
                   indeksMahasiswa + 1, nimMahasiswa[indeksMahasiswa], namaMahasiswa[indeksMahasiswa], jurusanMahasiswa[indeksMahasiswa], angkatanMahasiswa[indeksMahasiswa], jumlahMatkulDinilai, totalSksMahasiswa[indeksMahasiswa], ipMahasiswa[indeksMahasiswa]);
        }
    }
    garis(72, '=');
    printf("  Total mahasiswa : %d\n", jumlahMahasiswa);
    jeda();
}

/* Laporan 3: transkrip nilai satu mahasiswa */
static void transkripMahasiswa(void) {
    char nimCari[20];
    int indeksMahasiswa;

    judul("TRANSKRIP NILAI MAHASISWA");

    if (jumlahMahasiswa == 0) {
        printf("  Belum ada data mahasiswa.\n");
        jeda();
        return;
    }

    daftarMahasiswaRingkas();
    printf("\n");
    bacaStringWajib("  NIM Mahasiswa : ", nimCari, 20);
    indeksMahasiswa = cariIndeksMahasiswa(nimCari);
    if (indeksMahasiswa == -1) {
        printf("\n  [!] NIM %s tidak ditemukan.\n", nimCari);
        jeda();
        return;
    }

    printf("\n");
    tampilNilaiAkhirMahasiswa(indeksMahasiswa);
    tampilIPMahasiswa(indeksMahasiswa);
    jeda();
}

/* Laporan 4: statistik umum + distribusi nilai huruf */
static void statistikUmum(void) {
    int indeksMahasiswa, indeksNilai, kelompok, bintang, jumlahPerHuruf;
    int jumlahMahasiswaDinilai = 0, jumlahLulus = 0;
    int indeksIpTertinggi = -1, indeksIpTerendah = -1;
    float jumlahNilaiAkhir = 0.0f, jumlahIP = 0.0f;

    judul("STATISTIK UMUM PENILAIAN AKADEMIK");

    if (jumlahNilai == 0) {
        printf("  Belum ada data nilai.\n");
        jeda();
        return;
    }

    hitungIP();

    for (indeksMahasiswa = 0; indeksMahasiswa < jumlahMahasiswa; indeksMahasiswa++) {
        if (jumlahNilaiMahasiswa(nimMahasiswa[indeksMahasiswa]) > 0) {
            jumlahMahasiswaDinilai++;
            jumlahIP += ipMahasiswa[indeksMahasiswa];
            if (indeksIpTertinggi == -1 || ipMahasiswa[indeksMahasiswa] > ipMahasiswa[indeksIpTertinggi]) {
                indeksIpTertinggi = indeksMahasiswa;
            }
            if (indeksIpTerendah == -1 || ipMahasiswa[indeksMahasiswa] < ipMahasiswa[indeksIpTerendah]) {
                indeksIpTerendah = indeksMahasiswa;
            }
        }
    }

    for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
        jumlahNilaiAkhir += nilaiAkhir[indeksNilai];
        if (nilaiAkhir[indeksNilai] >= NILAI_LULUS) {
            jumlahLulus++;
        }
    }

    printf("  Jumlah mahasiswa               : %d (%d sudah punya nilai)\n", jumlahMahasiswa, jumlahMahasiswaDinilai);
    printf("  Jumlah mata kuliah             : %d\n", jumlahMataKuliah);
    printf("  Jumlah data nilai              : %d\n", jumlahNilai);
    printf("  Rata-rata nilai akhir          : %.2f\n", jumlahNilaiAkhir / jumlahNilai);
    printf("  Persentase kelulusan nilai     : %.1f%% (%d dari %d data, batas lulus %.0f)\n",
           100.0f * jumlahLulus / jumlahNilai, jumlahLulus, jumlahNilai, NILAI_LULUS);

    if (jumlahMahasiswaDinilai > 0) {
        printf("  Rata-rata IP                   : %.2f\n", jumlahIP / jumlahMahasiswaDinilai);
        printf("  IP tertinggi                   : %.2f (%s - %s)\n",
               ipMahasiswa[indeksIpTertinggi], nimMahasiswa[indeksIpTertinggi], namaMahasiswa[indeksIpTertinggi]);
        printf("  IP terendah                    : %.2f (%s - %s)\n",
               ipMahasiswa[indeksIpTerendah], nimMahasiswa[indeksIpTerendah], namaMahasiswa[indeksIpTerendah]);
    }

    printf("\n  Distribusi nilai huruf\n");
    garis(60, '-');
    for (kelompok = 0; kelompok < JUMLAH_KELOMPOK_NILAI; kelompok++) {
        jumlahPerHuruf = 0;
        for (indeksNilai = 0; indeksNilai < jumlahNilai; indeksNilai++) {
            if (strcmp(nilaiHuruf[indeksNilai], DAFTAR_HURUF[kelompok]) == 0) jumlahPerHuruf++;
        }

        printf("  %-2s (%.1f) : %3d  ", DAFTAR_HURUF[kelompok], BOBOT_HURUF[kelompok], jumlahPerHuruf);
        for (bintang = 0; bintang < jumlahPerHuruf && bintang < 40; bintang++) {
            printf("*");
        }
        printf("\n");
    }
    garis(60, '-');
    jeda();
}

/* Menu utama laporan */
void laporanNilai(void) {
    int pilihanMenu;

    do {
        judul("LAPORAN HASIL PENILAIAN AKADEMIK");
        printf("  1. Rekap nilai per mata kuliah\n");
        printf("  2. Rekap IP seluruh mahasiswa\n");
        printf("  3. Transkrip nilai per mahasiswa\n");
        printf("  4. Statistik umum & distribusi nilai huruf\n");
        printf("  0. Kembali\n");
        garis(40, '-');
        pilihanMenu = bacaBilanganBulat("  Pilih menu : ", 0, 4);

        switch (pilihanMenu) {
            case 1:
                laporanPerMataKuliah();
                break;
            case 2:
                rekapIPSemua();
                break;
            case 3:
                transkripMahasiswa();
                break;
            case 4:
                statistikUmum();
                break;
            default:
                break;
        }
    } while (pilihanMenu != 0);
}
