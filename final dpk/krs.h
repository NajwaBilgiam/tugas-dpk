#ifndef KRS_H
#define KRS_H

#define MAX 100

typedef struct matakuliah_t {
    char kode_mk[15];
    char nama_mk[50];
    int  sks;
} Matakuliah;

typedef struct mahasiswa_t {
    char nim[15];
    char nama[50];
    char jurusan[50];
} Mahasiswa;

typedef struct krs_t {
    char nim[15];
    char kode_mk[15];
} KRS;

void baca_teks(const char *label, char *tujuan, int ukuran);
int  baca_angka(const char *label);

void input_mahasiswa(void);
void input_matakuliah(void);
void input_krs(void);

void tampil_mahasiswa(void);
void tampil_matakuliah(void);
void tampil_krs(const char *nim); 
void simpan_data(void);
void muat_data(void);

#endif
