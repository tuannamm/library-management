#include <string.h>
#include <stdio.h>

#include "reader.data.h"

int tong_so_luong_doc_gia = 0;
Reader g_doc_gia[MAX_SO_LUONG_DOC_GIA];

void khoi_tao_du_lieu_reader() {
    if (doc_doc_gia_tu_file("readers.dat") == 0) {
        tong_so_luong_doc_gia = 0;
    }
}

int luu_doc_gia_vao_file(const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Loi: Khong the mo file %s de ghi\n", filename);
        return 0;
    }

    if (fwrite(&tong_so_luong_doc_gia, sizeof(int), 1, file) != 1) {
        printf("Loi: Khong the ghi so luong doc gia\n");
        fclose(file);
        return 0;
    }

    if (fwrite(g_doc_gia, sizeof(Reader), tong_so_luong_doc_gia, file) != tong_so_luong_doc_gia) {
        printf("Loi: Khong the ghi du lieu doc gia\n");
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}

int doc_doc_gia_tu_file(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        return 0;
    }

    if (fread(&tong_so_luong_doc_gia, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }

    if (tong_so_luong_doc_gia < 0 || tong_so_luong_doc_gia > MAX_SO_LUONG_DOC_GIA) {
        printf("Loi: So luong doc gia khong hop le trong file\n");
        fclose(file);
        return 0;
    }

    if (fread(g_doc_gia, sizeof(Reader), tong_so_luong_doc_gia, file) != tong_so_luong_doc_gia) {
        printf("Loi: Khong the doc du lieu doc gia\n");
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}
