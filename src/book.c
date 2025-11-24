#include <stdio.h>
#include <string.h>

#include "utils.h"
#include "book.h"

void print_sach_theo_hang(int i) {
    printf("📘 SÁCH #%d\n", i + 1);
    printf("──────────────────────────────────────────────────────────────\n");
    printf("  ISBN          : %s\n", g_sach[i].isbn);
    printf("  Tiêu đề       : %s\n", g_sach[i].tieu_de);
    printf("  Tác giả       : %s\n", g_sach[i].tac_gia);
    printf("  Nhà xuất bản  : %s\n", g_sach[i].nxb);
    printf("  Năm xuất bản  : %d\n", g_sach[i].nam_xuat_ban);
    printf("  Thể loại      : %s\n", g_sach[i].the_loai);
    printf("  Giá bán       : %d VND\n", g_sach[i].gia);
    printf("  Tổng số lượng : %d\n", g_sach[i].ban_sao);
    printf("  Còn lại       : %d\n", g_sach[i].ban_sao_co_san);
    printf("──────────────────────────────────────────────────────────────\n\n");
}

void get_list_sach() {
    printf("\n===Danh sach cac dau sach===\n\n");
    printf("Tong so luong sach hien co: %d\n\n", tong_so_luong_sach);

    int i;
    for (i = 0; i < tong_so_luong_sach; i++) {
        print_sach_theo_hang(i);
    }

    if (tong_so_luong_sach == 0) printf("Hien tai chua co sach trong thu vien.\n\n");

}

int them_sach() {
    printf("\n===Them sach vao thu vien===\n\n");
    if (tong_so_luong_sach >= MAX_SO_LUONG_SACH) {
        printf("Khong the them sach vao thu vien, so luong sach da toi gioi han.");
        return 0;
    }
    // nhập ISBN với kiểm tra trùng lặp
    char isbn[LENGTH_ISBN];
    int isbn_valid = 0;
    while (!isbn_valid) {
        nhap_chuoi("ISBN: ", isbn, LENGTH_ISBN);
        isbn_valid = validate_sach_by_isbn(isbn);
    }
    char tieu_de[LENGTH_TIEU_DE];
    nhap_chuoi("Tieu de: ", tieu_de, LENGTH_TIEU_DE);
    char tac_gia[LENGTH_TAC_GIA];
    nhap_chuoi("Tac gia: ", tac_gia, LENGTH_TAC_GIA);
    char nha_xuat_ban[LENGTH_NXB];
    nhap_chuoi("Nha xuat ban: ", nha_xuat_ban, LENGTH_NXB);
    int year = nhap_so_nguyen("Nam xuat ban: ", 1, 9999);
    char the_loai[LENGTH_THE_LOAI];
    chon_the_loai_sach(the_loai);
    int gia = nhap_so_nguyen("Gia: ", 0, 999999999);
    int so_luong = nhap_so_nguyen("So luong: ", 0, 99999999);

    // lưu từng mục thông tin của sách vào struct
    int i = tong_so_luong_sach;
    strcpy(g_sach[i].isbn, isbn);
    strcpy(g_sach[i].tieu_de, tieu_de);
    strcpy(g_sach[i].tac_gia, tac_gia);
    strcpy(g_sach[i].nxb, nha_xuat_ban);
    strcpy(g_sach[i].the_loai, the_loai);
    g_sach[i].nam_xuat_ban = year;
    g_sach[i].gia = gia;
    g_sach[i].ban_sao = so_luong;
    g_sach[i].ban_sao_co_san = so_luong;

    tong_so_luong_sach++;
    printf("Them sach vao thu vien thanh cong!\n\n");

    // Save to file after adding
    luu_sach_vao_file("books.dat");
    return 1;

}

void xoa_sach() {
    char isbn[LENGTH_ISBN];
    nhap_chuoi("Nhap ISBN can xoa: ", isbn, LENGTH_ISBN);
    int index_cua_sach = tim_sach_bang_ISBN(isbn);
    if (index_cua_sach == -1) {
        printf("Khong tim thay sach voi ISBN.\n");
        return;
    }
    int i;
    for (i = index_cua_sach + 1; i < tong_so_luong_sach; i++) {
        g_sach[i - 1] = g_sach[i];
    }
    tong_so_luong_sach--;
    printf("\nDa xoa sach isbn %s thanh cong\n\n", isbn);

    // Save to file after deleting
    luu_sach_vao_file("books.dat");

}

void cap_nhat_sach() {
    char isbn[LENGTH_ISBN];
    nhap_chuoi("Nhap ISBN can cap nhat: ", isbn, LENGTH_ISBN);
    int index_cua_sach = tim_sach_bang_ISBN(isbn);
    if (index_cua_sach == -1) {
        printf("Khong tim thay sach voi ISBN.\n");
        return;
    }
    print_sach_theo_hang(index_cua_sach);
    printf("Chon option de update: \n1.Ten tieu de\n2.Tac gia\n3.Nha xuat ban\n4.Nam xuat ban\n5.The loai\n6.Gia\n7.So luong\n");
    int option = nhap_so_nguyen("Lua chon cua ban: ", 1, 7);

    if (option == 1) {
        char tieu_de_moi[LENGTH_TIEU_DE];
        nhap_chuoi("Tieu de moi: ", tieu_de_moi, LENGTH_TIEU_DE );
        strcpy(g_sach[index_cua_sach].tieu_de, tieu_de_moi);
    }
    if (option == 2) {
        char tac_gia_moi[LENGTH_TAC_GIA];
        nhap_chuoi("Tac gia moi: ", tac_gia_moi, LENGTH_TAC_GIA);
        strcpy(g_sach[index_cua_sach].tac_gia, tac_gia_moi);
    }
    if (option == 3) {
        char nxb_moi[LENGTH_NXB];
        nhap_chuoi("Nha xuat ban moi: ", nxb_moi, LENGTH_NXB);
        strcpy(g_sach[index_cua_sach].nxb, nxb_moi);
    }
    if (option == 4) {
        int nam_xuat_ban_moi = nhap_so_nguyen("Nam xuat ban moi: ", 1, 9999);
        g_sach[index_cua_sach].nam_xuat_ban = nam_xuat_ban_moi;
    }
    if (option == 5) {
        char the_loai_moi[LENGTH_THE_LOAI];
        chon_the_loai_sach(the_loai_moi);
        strcpy(g_sach[index_cua_sach].the_loai, the_loai_moi);
    }
    if (option == 6) {
        int gia_moi = nhap_so_nguyen("Gia moi: ", 0, 999999999);
        g_sach[index_cua_sach].gia = gia_moi;
    }
    if (option == 7) {
        int so_luong_moi = nhap_so_nguyen("So luong moi: ", 0, 99999999);
        g_sach[index_cua_sach].ban_sao = so_luong_moi;
        cap_nhat_so_luong_sach_co_san(index_cua_sach);
    }
    printf("\nDa cap nhat sach isbn %s thanh cong\n\n", isbn);

    // Save to file after updating
    luu_sach_vao_file("books.dat");
}

void tim_sach_theo_ISBN() {
    char isbn[LENGTH_ISBN];
    nhap_chuoi("Nhap ISBN can tim: ", isbn, LENGTH_ISBN);
    int index_cua_sach = tim_sach_bang_ISBN(isbn);
    if (index_cua_sach == -1) {
        printf("Khong tim thay sach voi ISBN.\n");
        return;
    }
    print_sach_theo_hang(index_cua_sach);
}

void tim_sach_theo_tieu_de() {
    char tieu_de[LENGTH_TIEU_DE];
    nhap_chuoi("Nhap tieu de sach can tim: ", tieu_de, LENGTH_TIEU_DE);
    int index_cua_sach = tim_sach_bang_tieu_de(tieu_de);
    if (index_cua_sach == -1) {
        printf("Khong tim thay sach voi tieu de %s.\n", tieu_de);
        return;
    }
    print_sach_theo_hang(index_cua_sach);
}

int tim_sach_bang_ISBN(const char* isbn) {
    int i;
    for (i = 0; i < tong_so_luong_sach; i++) {
        if (strcmp(g_sach[i].isbn, isbn) == 0) {
            return i;
        }
    }
    return -1;
}

int tim_sach_bang_tieu_de(const char* tieu_de) {
    int i;
       for (i = 0; i < tong_so_luong_sach; i++) {
        if (strcmp(g_sach[i].tieu_de, tieu_de) == 0) {
            return i;
        }
    }
    return -1;
}

int validate_sach_by_isbn(const char* isbn) {
    int result = tim_sach_bang_ISBN(isbn);

    if (result != -1) {
        printf("------------------------------\n");
        printf("Loi: ISBN cua sach da ton tai.\n");
        printf("Vui long nhap ISBN khac.\n");
        printf("------------------------------\n");
        return 0;
    }
    return 1;
}

void cap_nhat_so_luong_sach_co_san(int index) {
    int tong_so_luong_sach_hien_tai = g_sach[index].ban_sao;
    int tong_so_luong_sach_co_san_hien_tai = g_sach[index].ban_sao_co_san;

    int chenh_lech = tong_so_luong_sach_hien_tai - tong_so_luong_sach_co_san_hien_tai;
    g_sach[index].ban_sao_co_san = chenh_lech;
}

void chon_the_loai_sach(char* the_loai_output) {
    printf("\n=== CHON THE LOAI SACH ===\n");
    printf("1. Programming (Lap trinh)\n");
    printf("2. Database (Co so du lieu)\n");
    printf("3. Web Development (Phat trien Web)\n");
    printf("4. Software Design (Thiet ke phan mem)\n");
    printf("5. Testing (Kiem thu)\n");
    printf("6. Networking (Mang may tinh)\n");
    printf("7. Security (Bao mat)\n");
    printf("8. AI/Machine Learning (Tri tue nhan tao)\n");
    printf("9. Mobile Development (Phat trien ung dung di dong)\n");
    printf("10. Other (Khac)\n");

    int choice = nhap_so_nguyen("Chon the loai (1-10): ", 1, 10);

    switch (choice) {
        case 1:
            strcpy(the_loai_output, "Programming");
            break;
        case 2:
            strcpy(the_loai_output, "Database");
            break;
        case 3:
            strcpy(the_loai_output, "Web Development");
            break;
        case 4:
            strcpy(the_loai_output, "Software Design");
            break;
        case 5:
            strcpy(the_loai_output, "Testing");
            break;
        case 6:
            strcpy(the_loai_output, "Networking");
            break;
        case 7:
            strcpy(the_loai_output, "Security");
            break;
        case 8:
            strcpy(the_loai_output, "AI/Machine Learning");
            break;
        case 9:
            strcpy(the_loai_output, "Mobile Development");
            break;
        case 10:
            printf("Nhap the loai khac: ");
            nhap_chuoi("", the_loai_output, LENGTH_THE_LOAI);
            break;
        default:
            strcpy(the_loai_output, "Unknown");
            break;
    }
    printf("Da chon the loai: %s\n", the_loai_output);
}