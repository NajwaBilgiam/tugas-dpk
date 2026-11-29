#include <stdio.h>
#include <string.h>
#include "krs.h"

/* ====== DATA ====== */
Matakuliah matakuliah[MAX];   int n_mk  = 0;
Mahasiswa  mahasiswa[MAX];    int n_mhs = 0;
KRS        krs[MAX * MAX];    int n_krs = 0;   /* kapasitas maksimum: tiap mahasiswa x tiap matkul */

/* ====== INPUT DASAR (Bab 4.2.4: fgets + strcspn) ====== */
void baca_teks(const char *label, char *tujuan, int ukuran) {
    printf("%s", label);
    if (fgets(tujuan, ukuran, stdin) == NULL) {
        tujuan[0] = '\0';
        return;
    }
    if (strchr(tujuan, '\n') == NULL) {      /* input kepanjangan: buang sisanya */
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    tujuan[strcspn(tujuan, "\n")] = '\0';    /* buang newline dari fgets */
}

int baca_angka(const char *label) {
    char buf[20];
    int nilai;
    while (1) {
        baca_teks(label, buf, sizeof(buf));
        if (sscanf(buf, "%d", &nilai) == 1) return nilai;
        printf("Input harus berupa angka!\n");
    }
}

/* ====== PENCARIAN ====== */
int cari_mahasiswa(const char *nim) {
    for (int i = 0; i < n_mhs; i++)
        if (strcmp(mahasiswa[i].nim, nim) == 0) return i;
    return -1;
}

int cari_matakuliah(const char *kode) {
    for (int i = 0; i < n_mk; i++)
        if (strcmp(matakuliah[i].kode_mk, kode) == 0) return i;
    return -1;
}

int sudah_ambil(const char *nim, const char *kode) {
    for (int i = 0; i < n_krs; i++)
        if (strcmp(krs[i].nim, nim) == 0 && strcmp(krs[i].kode_mk, kode) == 0)
            return 1;
    return 0;
}

/* ====== TAMBAH DATA (struct pass by pointer, Bab 8.1.4.2) ====== */
int tambah_mahasiswa(const Mahasiswa *m) {
    if (n_mhs >= MAX)                 { printf("Data mahasiswa penuh.\n"); return 0; }
    if (cari_mahasiswa(m->nim) != -1) { printf("NIM sudah terdaftar!\n");  return 0; }
    mahasiswa[n_mhs++] = *m;
    return 1;
}

int tambah_matakuliah(const Matakuliah *mk) {
    if (n_mk >= MAX)                        { printf("Data matakuliah penuh.\n");  return 0; }
    if (cari_matakuliah(mk->kode_mk) != -1) { printf("Kode MK sudah ada!\n");      return 0; }
    if (mk->sks <= 0)                       { printf("SKS harus lebih dari 0.\n"); return 0; }
    matakuliah[n_mk++] = *mk;
    return 1;
}

int tambah_krs(const KRS *k) {
    if (cari_mahasiswa(k->nim) == -1)      { printf("NIM tidak ditemukan!\n");      return 0; }
    if (cari_matakuliah(k->kode_mk) == -1) { printf("Kode MK tidak ditemukan!\n");  return 0; }
    if (sudah_ambil(k->nim, k->kode_mk))   { printf("Matakuliah sudah diambil!\n"); return 0; }
    krs[n_krs++] = *k;
    return 1;
}

/* ====== INPUT DARI USER ====== */
void input_mahasiswa(void) {
    Mahasiswa m;
    baca_teks("NIM     : ", m.nim, sizeof(m.nim));
    baca_teks("Nama    : ", m.nama, sizeof(m.nama));
    baca_teks("Jurusan : ", m.jurusan, sizeof(m.jurusan));
    if (tambah_mahasiswa(&m)) printf("Mahasiswa %s ditambahkan.\n", m.nama);
}

void input_matakuliah(void) {
    Matakuliah mk;
    baca_teks("Kode MK : ", mk.kode_mk, sizeof(mk.kode_mk));
    baca_teks("Nama MK : ", mk.nama_mk, sizeof(mk.nama_mk));
    mk.sks = baca_angka("SKS     : ");
    if (tambah_matakuliah(&mk)) printf("Matakuliah %s ditambahkan.\n", mk.nama_mk);
}

void input_krs(void) {
    KRS k;
    baca_teks("NIM     : ", k.nim, sizeof(k.nim));
    baca_teks("Kode MK : ", k.kode_mk, sizeof(k.kode_mk));
    if (tambah_krs(&k)) {
        printf("%s mengambil %s.\n",
               mahasiswa[cari_mahasiswa(k.nim)].nama,
               matakuliah[cari_matakuliah(k.kode_mk)].nama_mk);
    }
}

/* ====== TAMPIL DATA (struct pass by value, Bab 8.1.4.1) ====== */
void tampil_satu_mahasiswa(Mahasiswa m) {
    printf("%-15s %-25s %s\n", m.nim, m.nama, m.jurusan);
}

void tampil_satu_matakuliah(Matakuliah mk) {
    printf("%-10s %-30s %d SKS\n", mk.kode_mk, mk.nama_mk, mk.sks);
}

void tampil_mahasiswa(void) {
    printf("\n=== DAFTAR MAHASISWA ===\n");
    if (n_mhs == 0) printf("(kosong)\n");
    for (int i = 0; i < n_mhs; i++) tampil_satu_mahasiswa(mahasiswa[i]);
}

void tampil_matakuliah(void) {
    printf("\n=== DAFTAR MATA KULIAH ===\n");
    if (n_mk == 0) printf("(kosong)\n");
    for (int i = 0; i < n_mk; i++) tampil_satu_matakuliah(matakuliah[i]);
}

void tampil_krs(const char *nim) {
    int ada = 0;
    printf("\n=== KRS ===\n");
    for (int i = 0; i < n_mhs; i++) {
        if (nim[0] != '\0' && strcmp(mahasiswa[i].nim, nim) != 0) continue;

        int total = 0, judul = 0;
        for (int k = 0; k < n_krs; k++) {
            if (strcmp(krs[k].nim, mahasiswa[i].nim) != 0) continue;
            int j = cari_matakuliah(krs[k].kode_mk);
            if (j == -1) continue;
            if (!judul) {
                printf("\n%s - %s (%s)\n", mahasiswa[i].nim,
                       mahasiswa[i].nama, mahasiswa[i].jurusan);
                judul = 1;
                ada = 1;
            }
            printf("  ");
            tampil_satu_matakuliah(matakuliah[j]);
            total += matakuliah[j].sks;
        }
        if (judul) printf("  Total SKS: %d\n", total);
    }
    if (!ada) printf("(belum ada data KRS)\n");
}

/* ====== FILE TEKS (Bab 4.3) ====== */
/* Tiap baris dipisah tanda '|', contoh: D41120001|Budi Santoso|Informatika */
void simpan_data(void) {
    FILE *fp;

    fp = fopen("mahasiswa.txt", "w");
    if (fp == NULL) { printf("Gagal menyimpan mahasiswa.txt\n"); return; }
    for (int i = 0; i < n_mhs; i++)
        fprintf(fp, "%s|%s|%s\n", mahasiswa[i].nim, mahasiswa[i].nama, mahasiswa[i].jurusan);
    fclose(fp);

    fp = fopen("matakuliah.txt", "w");
    if (fp == NULL) { printf("Gagal menyimpan matakuliah.txt\n"); return; }
    for (int i = 0; i < n_mk; i++)
        fprintf(fp, "%s|%s|%d\n", matakuliah[i].kode_mk, matakuliah[i].nama_mk, matakuliah[i].sks);
    fclose(fp);

    fp = fopen("krs.txt", "w");
    if (fp == NULL) { printf("Gagal menyimpan krs.txt\n"); return; }
    for (int i = 0; i < n_krs; i++)
        fprintf(fp, "%s|%s\n", krs[i].nim, krs[i].kode_mk);
    fclose(fp);

    printf("Data berhasil disimpan.\n");
}

void muat_data(void) {
    FILE *fp;
    char baris[200];

    fp = fopen("mahasiswa.txt", "r");
    if (fp != NULL) {                    /* file belum ada = pertama kali dijalankan */
        while (n_mhs < MAX && fgets(baris, sizeof(baris), fp) != NULL) {
            Mahasiswa m;
            if (sscanf(baris, "%14[^|]|%49[^|]|%49[^\n]", m.nim, m.nama, m.jurusan) == 3)
                mahasiswa[n_mhs++] = m;
        }
        fclose(fp);
    }

    fp = fopen("matakuliah.txt", "r");
    if (fp != NULL) {
        while (n_mk < MAX && fgets(baris, sizeof(baris), fp) != NULL) {
            Matakuliah mk;
            if (sscanf(baris, "%9[^|]|%49[^|]|%d", mk.kode_mk, mk.nama_mk, &mk.sks) == 3)
                matakuliah[n_mk++] = mk;
        }
        fclose(fp);
    }

    fp = fopen("krs.txt", "r");
    if (fp != NULL) {
        while (n_krs < MAX * MAX && fgets(baris, sizeof(baris), fp) != NULL) {
            KRS k;
            if (sscanf(baris, "%14[^|]|%9[^\n]", k.nim, k.kode_mk) == 2)
                krs[n_krs++] = k;
        }
        fclose(fp);
    }
}
