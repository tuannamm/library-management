#include <string.h>
#include <stdio.h>

#include "book.data.h"

int tong_so_luong_sach = 0;
Book g_sach[MAX_SO_LUONG_SACH];

void khoi_tao_du_lieu_book() {
    if (doc_sach_tu_file("books.dat") == 0) {
        init_sample_data();
    }
}

void init_sample_data() {
    struct {
        const char* isbn;
        const char* tieu_de;
        const char* tac_gia;
        const char* nxb;
        int nam_xuat_ban;
        const char* the_loai;
        int gia;
        int so_luong;
    } sach_mau[] = {
        {"978-0-13-110362-7", "The C Programming Language", "Brian W. Kernighan, Dennis M. Ritchie", "Prentice Hall", 1988, "Programming", 450000, 5},
        {"978-0-201-61622-4", "The Pragmatic Programmer", "David Thomas, Andrew Hunt", "Addison-Wesley", 1999, "Programming", 380000, 3},
        {"978-0-134-49418-4", "Clean Code", "Robert C. Martin", "Prentice Hall", 2008, "Programming", 520000, 4},
        {"978-0-201-63361-0", "Design Patterns", "Gang of Four", "Addison-Wesley", 1994, "Software Design", 650000, 2},
        {"978-0-596-00712-6", "Learning SQL", "Alan Beaulieu", "O'Reilly", 2009, "Database", 420000, 6},
        {"978-1-491-95031-5", "JavaScript: The Good Parts", "Douglas Crockford", "O'Reilly", 2008, "Web Development", 350000, 4},
        {"978-0-201-33456-7", "Refactoring", "Martin Fowler", "Addison-Wesley", 1999, "Programming", 480000, 3},
        {"978-0-596-00373-9", "HTTP: The Definitive Guide", "David Gourley, Brian Totty", "O'Reilly", 2002, "Web", 580000, 2},
        {"978-1-449-35818-8", "Eloquent JavaScript", "Marijn Haverbeke", "No Starch Press", 2014, "Web Development", 390000, 5},
        {"978-0-321-84268-8", "Growing Object-Oriented Software", "Steve Freeman, Nat Pryce", "Addison-Wesley", 2009, "Testing", 520000, 3}
    };

    int so_sach_mau = sizeof(sach_mau) / sizeof(sach_mau[0]);
    int i;
    for (i = 0; i < so_sach_mau; i++) {
        strcpy(g_sach[i].isbn, sach_mau[i].isbn);
        strcpy(g_sach[i].tieu_de, sach_mau[i].tieu_de);
        strcpy(g_sach[i].tac_gia, sach_mau[i].tac_gia);
        strcpy(g_sach[i].nxb, sach_mau[i].nxb);
        strcpy(g_sach[i].the_loai, sach_mau[i].the_loai);
        g_sach[i].nam_xuat_ban = sach_mau[i].nam_xuat_ban;
        g_sach[i].gia = sach_mau[i].gia;
        g_sach[i].ban_sao = sach_mau[i].so_luong;
        g_sach[i].ban_sao_co_san = sach_mau[i].so_luong;
    }

    tong_so_luong_sach = so_sach_mau;
}

int luu_sach_vao_file(const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Loi: Khong the mo file %s de ghi\n", filename);
        return 0;
    }

    if (fwrite(&tong_so_luong_sach, sizeof(int), 1, file) != 1) {
        printf("Loi: Khong the ghi so luong sach\n");
        fclose(file);
        return 0;
    }

    if (fwrite(g_sach, sizeof(Book), tong_so_luong_sach, file) != tong_so_luong_sach) {
        printf("Loi: Khong the ghi du lieu sach\n");
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}

int doc_sach_tu_file(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        return 0;
    }

    if (fread(&tong_so_luong_sach, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }

    if (tong_so_luong_sach < 0 || tong_so_luong_sach > MAX_SO_LUONG_SACH) {
        printf("Loi: So luong sach khong hop le trong file\n");
        fclose(file);
        return 0;
    }

    if (fread(g_sach, sizeof(Book), tong_so_luong_sach, file) != tong_so_luong_sach) {
        printf("Loi: Khong the doc du lieu sach\n");
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}