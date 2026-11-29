#include <stdio.h>
#include "krs.h"

void tampil_menu(void) {
    printf("\n===== SISTEM KRS =====\n");
    printf("1. Tambah mahasiswa\n");
    printf("2. Tambah mata kuliah\n");
    printf("3. Isi KRS (ambil mata kuliah)\n");
    printf("4. Tampilkan mahasiswa\n");
    printf("5. Tampilkan mata kuliah\n");
    printf("6. Tampilkan KRS\n");
    printf("7. Simpan data ke file\n");
    printf("0. Keluar (data otomatis disimpan)\n");
}

int main(void) {
    int pilih;
    char nim[15];

    muat_data();

    do {
        tampil_menu();
        pilih = baca_angka("Pilih menu: ");

        switch (pilih) {
            case 1: input_mahasiswa();   break;
            case 2: input_matakuliah();  break;
            case 3: input_krs();         break;
            case 4: tampil_mahasiswa();  break;
            case 5: tampil_matakuliah(); break;
            case 6:
                baca_teks("NIM (kosongkan untuk semua): ", nim, sizeof(nim));
                tampil_krs(nim);
                break;
            case 7: simpan_data();       break;
            case 0: simpan_data(); printf("Sampai jumpa!\n"); break;
            default: printf("Menu tidak valid.\n");
        }
    } while (pilih != 0);

    return 0;
}
