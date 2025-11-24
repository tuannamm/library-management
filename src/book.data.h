#ifndef BOOK_DATA_H
#define BOOK_DATA_H

#define MAX_SO_LUONG_SACH 1000

#define LENGTH_ISBN 20
#define LENGTH_TIEU_DE 100
#define LENGTH_TAC_GIA 60
#define LENGTH_NXB 60
#define LENGTH_THE_LOAI 60

typedef struct {
    char isbn[LENGTH_ISBN];
    char tieu_de[LENGTH_TIEU_DE];
    char tac_gia[LENGTH_TAC_GIA];
    char nxb[LENGTH_NXB];
    char the_loai[LENGTH_THE_LOAI];
    int nam_xuat_ban;
    int gia;
    int ban_sao;
    int ban_sao_co_san;
} Book;

extern int tong_so_luong_sach;
extern Book g_sach[MAX_SO_LUONG_SACH];

void khoi_tao_du_lieu_book();
void init_sample_data();

int luu_sach_vao_file(const char* filename);
int doc_sach_tu_file(const char* filename);

#endif
