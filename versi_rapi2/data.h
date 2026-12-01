#ifndef DATA_H
#define DATA_H

#define MAX_AKUN 100
#define MAX_MAHASISWA 100
#define MAX_MATA_KULIAH 30
#define MAX_NILAI 500
#define MAX_GAGAL_LOGIN 3
#define JUMLAH_KELOMPOK_NILAI 7

#define BOBOT_HADIR 10
#define BOBOT_TUGAS 20
#define BOBOT_UTS 30
#define BOBOT_UAS 40
#define NILAI_LULUS 60.0f

/* Array didefinisikan di main.c. extern membuatnya bisa dipakai modul lain. */
extern char namaPengguna[MAX_AKUN][30];
extern char kataSandi[MAX_AKUN][30];
extern char peranAkun[MAX_AKUN][15];
extern int statusBlokir[MAX_AKUN];
extern int gagalLogin[MAX_AKUN];
extern int jumlahAkun;
extern int indeksAkunAktif;

extern char nimMahasiswa[MAX_MAHASISWA][20];
extern char namaMahasiswa[MAX_MAHASISWA][50];
extern char jurusanMahasiswa[MAX_MAHASISWA][50];
extern int angkatanMahasiswa[MAX_MAHASISWA];
extern float ipMahasiswa[MAX_MAHASISWA];
extern int jumlahMahasiswa;

extern char kodeMataKuliah[MAX_MATA_KULIAH][15];
extern char namaMataKuliah[MAX_MATA_KULIAH][50];
extern int sks[MAX_MATA_KULIAH];
extern int jumlahMataKuliah;

extern char nimPemilikNilai[MAX_NILAI][20];
extern char kodeMataKuliahNilai[MAX_NILAI][15];
extern float kehadiran[MAX_NILAI];
extern float tugas[MAX_NILAI];
extern float uts[MAX_NILAI];
extern float uas[MAX_NILAI];
extern float nilaiAkhir[MAX_NILAI];
extern char nilaiHuruf[MAX_NILAI][3];
extern float bobotMutu[MAX_NILAI];
extern int jumlahNilai;

/* Kelompok nilai didefinisikan di penilaian.c. */
extern const char DAFTAR_HURUF[JUMLAH_KELOMPOK_NILAI][3];
extern const float BOBOT_HURUF[JUMLAH_KELOMPOK_NILAI];

/* Input dan tampilan */
void garis(int panjang, char karakter);
void judul(const char teks[]);
void jeda(void);
void bacaString(const char petunjuk[], char hasil[], int kapasitas);
void bacaStringWajib(const char petunjuk[], char hasil[], int kapasitas);
int bacaBilanganBulat(const char petunjuk[], int batasBawah, int batasAtas);
int bacaBilanganBulatEdit(const char petunjuk[], int nilaiLama, int batasBawah, int batasAtas);
float bacaBilanganDesimal(const char petunjuk[], float batasBawah, float batasAtas);
float bacaBilanganDesimalEdit(const char petunjuk[], float nilaiLama, float batasBawah, float batasAtas);
int konfirmasi(const char petunjuk[]);
void keHurufBesar(char teks[]);
int teksMengandung(const char teks[], const char kataKunci[]);

/* Akun dan menu */
void login(void);
int cariIndeksAkun(const char namaAkun[]);
int tambahAkun(const char namaAkun[], const char sandiAkun[], const char peran[]);
void hapusAkun(const char namaAkun[]);

/* Data mahasiswa */
void tambahMahasiswa(void);
void tampilMahasiswa(void);
void cariMahasiswa(void);
void ubahMahasiswa(void);
void hapusMahasiswa(void);
int cariIndeksMahasiswa(const char nimCari[]);
void profilMahasiswa(int indeksMahasiswa);

/* Data mata kuliah */
void tambahMataKuliah(void);
void tampilMataKuliah(void);
void cariMataKuliah(void);
void ubahMataKuliah(void);
void hapusMataKuliah(void);
int cariIndeksMataKuliah(const char kodeCari[]);
void tampilMataKuliahMahasiswa(int indeksMahasiswa);

/* Penilaian */
void daftarMahasiswaRingkas(void);
void daftarMataKuliahRingkas(void);
void inputNilai(void);
void hitungNilai(void);
void tampilNilai(void);
void editNilai(void);
void hapusNilai(void);
int cariIndeksNilai(const char nimCari[], const char kodeCari[]);
int simpanNilai(const char nimCari[], const char kodeCari[],
                float nilaiHadir, float nilaiTugas, float nilaiUTS, float nilaiUAS);
void hapusNilaiPadaIndeks(int indeksNilai);
void tampilNilaiMahasiswa(int indeksMahasiswa);
void tampilNilaiAkhirMahasiswa(int indeksMahasiswa);

/* IP dan laporan */
void hitungIP(void);
void tampilIPMahasiswa(int indeksMahasiswa);
void rankingMahasiswa(void);
void laporanNilai(void);

#endif
