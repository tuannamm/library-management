#ifndef READER_DATA_H
#define READER_DATA_H

#define MAX_SO_LUONG_DOC_GIA 1000

#define LENGTH_MA_DOC_GIA 20
#define LENGTH_HO_VA_TEN 100
#define LENGTH_CMND 12
#define LENGTH_GIOI_TINH 10
#define LENGTH_EMAIL 20
#define LENGTH_DIA_CHI 100

typedef struct {
    char ma_doc_gia[LENGTH_MA_DOC_GIA];
    char ho_va_ten[LENGTH_HO_VA_TEN];
    char cmnd[LENGTH_CMND];
    int ngay_sinh;
    int thang_sinh;
    int nam_sinh;
    char gioi_tinh[LENGTH_GIOI_TINH];
    char email[LENGTH_EMAIL];
    char dia_chi[LENGTH_DIA_CHI];
    int ngay_lap_the;
    int thang_lap_the;
    int nam_lap_the;
    int ngay_het_han_the;
    int thang_het_han_the;
    int nam_het_han_the;
} Reader;

extern int tong_so_luong_doc_gia;
extern Reader g_doc_gia[MAX_SO_LUONG_DOC_GIA];

void khoi_tao_du_lieu_reader();

int luu_doc_gia_vao_file(const char* filename);
int doc_doc_gia_tu_file(const char* filename);

#endif