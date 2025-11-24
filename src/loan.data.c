#include <string.h>
#include <stdio.h>

#include "loan.data.h"

int tong_so_luong_phieu_muon = 0;
int tong_so_luong_phieu_tra = 0;
Loan g_phieu_muon[MAX_SO_LUONG_PHIEU_MUON];

int luu_phieu_muon_vao_file(const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Loi: Khong the mo file %s de ghi\n", filename);
        return 0;
    }

    // Write the count first
    if (fwrite(&tong_so_luong_phieu_muon, sizeof(int), 1, file) != 1) {
        printf("Loi: Khong the ghi so luong phieu muon\n");
        fclose(file);
        return 0;
    }

    // Write all loans
    if (fwrite(g_phieu_muon, sizeof(Loan), tong_so_luong_phieu_muon, file) != tong_so_luong_phieu_muon) {
        printf("Loi: Khong the ghi du lieu phieu muon\n");
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}

int doc_phieu_muon_tu_file(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        return 0; // File doesn't exist, not an error
    }

    // Read the count
    if (fread(&tong_so_luong_phieu_muon, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }

    // Validate count
    if (tong_so_luong_phieu_muon < 0 || tong_so_luong_phieu_muon > MAX_SO_LUONG_PHIEU_MUON) {
        printf("Loi: So luong phieu muon khong hop le trong file\n");
        fclose(file);
        return 0;
    }

    // Read all loans
    if (fread(g_phieu_muon, sizeof(Loan), tong_so_luong_phieu_muon, file) != tong_so_luong_phieu_muon) {
        printf("Loi: Khong the doc du lieu phieu muon\n");
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}