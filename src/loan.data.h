#include "book.data.h"
#include "reader.data.h"

#ifndef LOAN_DATA_H
#define LOAN_DATA_H

#define MAX_SO_LUONG_PHIEU_MUON 2000
#define MAX_SO_LUONG_PHIEU_TRA 2000
#define MAX_SACH_MOT_PHIEU 5

typedef struct {
    char cmnd[LENGTH_CMND];
    char ho_ten[LENGTH_HO_VA_TEN];
    int ngay_muon;
    int thang_muon;
    int nam_muon;
    int ngay_tra;
    int thang_tra;
    int nam_tra;
    int so_sach_muon;
    char list_isbn[MAX_SACH_MOT_PHIEU][LENGTH_ISBN];
    char trang_thai_sach[MAX_SACH_MOT_PHIEU]; // 0=chua tra, 1=da tra, 2=mat sach
} Loan;

extern int tong_so_luong_phieu_muon;
extern int tong_so_luong_phieu_tra;
extern Loan g_phieu_muon[MAX_SO_LUONG_PHIEU_MUON];

int luu_phieu_muon_vao_file(const char* filename);
int doc_phieu_muon_tu_file(const char* filename);

#endif