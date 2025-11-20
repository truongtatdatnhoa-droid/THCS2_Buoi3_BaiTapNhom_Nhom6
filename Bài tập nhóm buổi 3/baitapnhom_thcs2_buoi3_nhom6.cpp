#include <stdio.h>
#include <string.h>

#define MAX 100

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"
#define ANSI_BOLD          "\x1b[1m"
#define ANSI_BG_BLUE       "\x1b[44m"

typedef struct {
    int ngay;
    int thang;
    int nam;
} NgaySinh;

typedef struct {
    char maSV[7];   
    char hoTen[21]; 
    char gioiTinh[4];
    char sdt[11];   
    NgaySinh ns;
} SinhVien;


void nhapNgaySinh(NgaySinh *ns) {
    printf(ANSI_COLOR_CYAN "  >> Nhap ngay thang nam (dd mm yyyy): " ANSI_COLOR_RESET);
    if (scanf("%d%d%d", &ns->ngay, &ns->thang, &ns->nam) != 3) {
        printf(ANSI_COLOR_RED "Loi nhap du lieu ngay sinh.\n" ANSI_COLOR_RESET);
        while(getchar() != '\n');
        ns->ngay = 0; ns->thang = 0; ns->nam = 0;
    }
}

void nhapSinhVien(SinhVien *sv) {
    printf(ANSI_BOLD ANSI_COLOR_YELLOW "\n--- NHAP THONG TIN SINH VIEN ---\n" ANSI_COLOR_RESET);

    printf(ANSI_COLOR_CYAN "  >> Nhap ma sinh vien (max 6 ky tu): " ANSI_COLOR_RESET);
    scanf(" %6s", sv->maSV);

    printf(ANSI_COLOR_CYAN "  >> Nhap ho ten (max 20 ky tu, co dau cach): " ANSI_COLOR_RESET);
    scanf(" %20[^\n]", sv->hoTen);

    printf(ANSI_COLOR_CYAN "  >> Nhap gioi tinh (Nam/Nu, max 3 ky tu): " ANSI_COLOR_RESET);
    scanf(" %3s", sv->gioiTinh);

    printf(ANSI_COLOR_CYAN "  >> Nhap so dien thoai (max 10 so): " ANSI_COLOR_RESET);
    scanf(" %10s", sv->sdt);

    nhapNgaySinh(&sv->ns);
}

void capNhatThongTin(SinhVien *sv) {
    printf(ANSI_BOLD ANSI_COLOR_YELLOW "\n--- NHAP THONG TIN CAP NHAT ---\n" ANSI_COLOR_RESET);

    printf(ANSI_COLOR_CYAN "  >> Nhap ho ten moi (max 20 ky tu): " ANSI_COLOR_RESET);
    scanf(" %20[^\n]", sv->hoTen);

    printf(ANSI_COLOR_CYAN "  >> Nhap gioi tinh moi (Nam/Nu, max 3 ky tu): " ANSI_COLOR_RESET);
    scanf(" %3s", sv->gioiTinh);

    printf(ANSI_COLOR_CYAN "  >> Nhap so dien thoai moi (max 10 so): " ANSI_COLOR_RESET);
    scanf(" %10s", sv->sdt);

    nhapNgaySinh(&sv->ns);
}

void inMotSinhVien(SinhVien sv) {
    
    printf(ANSI_COLOR_GREEN "%-8s " ANSI_COLOR_MAGENTA "%-22s " ANSI_COLOR_GREEN "%-6s %-12s " ANSI_COLOR_MAGENTA "%02d/%02d/%04d",
           sv.maSV, sv.hoTen, sv.gioiTinh, sv.sdt,
           sv.ns.ngay, sv.ns.thang, sv.ns.nam);
}

void hienThiDanhSach(SinhVien ds[], int n) {
    if (n == 0) {
        printf(ANSI_COLOR_YELLOW "Danh sach rong\n" ANSI_COLOR_RESET);
        return;
    }

    printf(ANSI_BOLD ANSI_COLOR_YELLOW "\n--- DANH SACH SINH VIEN ---\n" ANSI_COLOR_RESET);
    
    printf(ANSI_COLOR_CYAN "+--------+----------------------+------+------------+------------+\n" ANSI_COLOR_RESET);
    
    printf(ANSI_BOLD ANSI_BG_BLUE ANSI_COLOR_YELLOW "| %-6s | %-20s | %-4s | %-10s | %-10s |" ANSI_COLOR_RESET "\n",
           "MaSV", "Ho ten", "GT", "SDT", "Ngay sinh");
           
    printf(ANSI_COLOR_CYAN "+--------+----------------------+------+------------+------------+\n" ANSI_COLOR_RESET);

    for (int i = 0; i < n; i++) {
        printf("| ");
        // Hàm inMotSinhVien không còn chứa \n
        inMotSinhVien(ds[i]);
        // Thêm ANSI_COLOR_RESET và \n ở đây
        printf(ANSI_COLOR_RESET "\n"); 
        printf(ANSI_COLOR_CYAN "+--------+----------------------+------+------------+------------+\n" ANSI_COLOR_RESET);
    }
}

void themSinhVienDauMang(SinhVien ds[], int *n) {
    if (*n >= MAX) {
        printf(ANSI_COLOR_RED "Danh sach day, khong the them\n" ANSI_COLOR_RESET);
        return;
    }

    SinhVien svMoi;
    nhapSinhVien(&svMoi);

    for (int i = *n; i > 0; i--) {
        ds[i] = ds[i - 1];
    }

    ds[0] = svMoi;
    (*n)++;
    printf(ANSI_COLOR_GREEN "\nDa them sinh vien vao dau danh sach\n" ANSI_COLOR_RESET);
}

int timViTriTheoMa(SinhVien ds[], int n, const char *maSV) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].maSV, maSV) == 0) return i;
    }
    return -1;
}

void capNhatSinhVien(SinhVien ds[], int n) {
    if (n == 0) {
        printf(ANSI_COLOR_YELLOW "Danh sach rong\n" ANSI_COLOR_RESET);
        return;
    }

    char ma[7];
    printf(ANSI_COLOR_CYAN "  >> Nhap ma sinh vien can cap nhat (max 6 ky tu): " ANSI_COLOR_RESET);
    scanf(" %6s", ma);

    int pos = timViTriTheoMa(ds, n, ma);
    if (pos == -1) {
        printf(ANSI_COLOR_RED "Khong tim thay sinh vien co ma %s\n" ANSI_COLOR_RESET, ma);
    } else {
        printf(ANSI_COLOR_GREEN "Tim thay sinh vien:\n" ANSI_COLOR_RESET);
        printf("| ");
        inMotSinhVien(ds[pos]);
        printf(ANSI_COLOR_RESET "\n"); // Đảm bảo reset sau khi in
        capNhatThongTin(&ds[pos]);
        printf(ANSI_COLOR_GREEN "Da cap nhat thong tin sinh vien co ma %s\n" ANSI_COLOR_RESET, ma);
    }
}

void xoaSinhVienTheoMa(SinhVien ds[], int *n) {
    if (*n == 0) {
        printf(ANSI_COLOR_YELLOW "Danh sach rong\n" ANSI_COLOR_RESET);
        return;
    }

    char ma[7];
    printf(ANSI_COLOR_CYAN "  >> Nhap ma sinh vien can xoa (max 6 ky tu): " ANSI_COLOR_RESET);
    scanf(" %6s", ma);

    int pos = timViTriTheoMa(ds, *n, ma);
    if (pos == -1) {
        printf(ANSI_COLOR_RED "Khong tim thay sinh vien co ma %s\n" ANSI_COLOR_RESET, ma);
    } else {
        for (int i = pos; i < *n - 1; i++) {
            ds[i] = ds[i + 1];
        }
        (*n)--;
        printf(ANSI_COLOR_GREEN "Da xoa sinh vien co ma %s\n" ANSI_COLOR_RESET, ma);
    }
}

void timKiemTheoTen(SinhVien ds[], int n) {
    if (n == 0) {
        printf(ANSI_COLOR_YELLOW "Danh sach rong\n" ANSI_COLOR_RESET);
        return;
    }

    char ten[21];
    printf(ANSI_COLOR_CYAN "  >> Nhap ho ten can tim (chinh xac, phan biet chu hoa/thuong): " ANSI_COLOR_RESET);
    scanf(" %20[^\n]", ten);

    int found = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].hoTen, ten) == 0) {
            if (!found) { 
                printf(ANSI_BOLD ANSI_COLOR_YELLOW "\n--- KET QUA TIM KIEM ---\n" ANSI_COLOR_RESET);
                
                // Đảm bảo RESET nằm sau \n
                printf(ANSI_COLOR_CYAN "+--------+----------------------+------+------------+------------+\n" ANSI_COLOR_RESET);
                
                // SỬA: Đặt ANSI_COLOR_RESET ngay sau | cuối cùng
                printf(ANSI_BOLD ANSI_BG_BLUE ANSI_COLOR_YELLOW "| %-6s | %-20s | %-4s | %-10s | %-10s |" ANSI_COLOR_RESET "\n",
                        "MaSV", "Ho ten", "GT", "SDT", "Ngay sinh");
                        
                printf(ANSI_COLOR_CYAN "+--------+----------------------+------+------------+------------+\n" ANSI_COLOR_RESET);
            }
            printf("| ");
            // Hàm inMotSinhVien không còn chứa \n
            inMotSinhVien(ds[i]);
            // Thêm ANSI_COLOR_RESET và \n ở đây
            printf(ANSI_COLOR_RESET "\n"); 
            found = 1;
        }
    }

    if (!found) {
        printf(ANSI_COLOR_RED "Khong tim thay sinh vien co ten \"%s\"\n" ANSI_COLOR_RESET, ten);
    } else {
        printf(ANSI_COLOR_CYAN "+--------+----------------------+------+------------+------------+\n" ANSI_COLOR_RESET);
    }
}

void sapXepTheoTen(SinhVien ds[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            // Dùng strcmp để sắp xếp tên theo thứ tự từ điển (A-Z)
            if (strcmp(ds[i].hoTen, ds[j].hoTen) > 0) {
                SinhVien tmp = ds[i];
                ds[i] = ds[j];
                ds[j] = tmp;
            }
        }
    }
    printf(ANSI_COLOR_GREEN "Da sap xep danh sach theo ten tang dan (A-Z)\n" ANSI_COLOR_RESET);
}

void hienThiMenu() {
    printf(ANSI_BOLD ANSI_COLOR_YELLOW "\n+================================================+\n" ANSI_COLOR_RESET);
    printf(ANSI_BOLD ANSI_BG_BLUE ANSI_COLOR_YELLOW "|           QUAN LY SINH VIEN                    |" ANSI_COLOR_RESET "\n");
    printf(ANSI_BOLD ANSI_COLOR_YELLOW "+================================================+\n" ANSI_COLOR_RESET);
    printf(ANSI_COLOR_GREEN "| 1. Hien thi danh sach sinh vien (bang)         |\n" ANSI_COLOR_RESET);
    printf(ANSI_COLOR_GREEN "| 2. Them moi 1 sinh vien (them vao dau mang)    |\n" ANSI_COLOR_RESET);
    printf(ANSI_COLOR_GREEN "| 3. Cap nhat thong tin sinh vien theo ma        |\n" ANSI_COLOR_RESET);
    printf(ANSI_COLOR_GREEN "| 4. Xoa sinh vien theo ma                       |\n" ANSI_COLOR_RESET);
    printf(ANSI_COLOR_GREEN "| 5. Tim kiem thong tin sinh vien theo ten       |\n" ANSI_COLOR_RESET);
    printf(ANSI_COLOR_GREEN "| 6. Sap xep danh sach sinh vien theo ten tang dan|\n" ANSI_COLOR_RESET);
    printf(ANSI_COLOR_RED "| 0. Thoat chuong trinh                          |\n" ANSI_COLOR_RESET);
    printf(ANSI_BOLD ANSI_COLOR_YELLOW "+------------------------------------------------+\n" ANSI_COLOR_RESET);
}

int main() {
    SinhVien ds[MAX];
    int n = 0;
    int chon;

    do {
        hienThiMenu();
        printf(ANSI_COLOR_YELLOW "  >>> Nhap lua chon cua ban (0-6): " ANSI_COLOR_RESET);

        if (scanf("%d", &chon) != 1) {
            printf(ANSI_COLOR_RED "\nLoi: Lua chon khong hop le, vui long nhap lai bang so.\n" ANSI_COLOR_RESET);
            while(getchar() != '\n');
            chon = -1;
            continue;
        }

        switch (chon) {
            case 1:
                hienThiDanhSach(ds, n);
                break;
            case 2:
                themSinhVienDauMang(ds, &n);
                break;
            case 3:
                capNhatSinhVien(ds, n);
                break;
            case 4:
                xoaSinhVienTheoMa(ds, &n);
                break;
            case 5:
                timKiemTheoTen(ds, n);
                break;
            case 6:
                sapXepTheoTen(ds, n);
                break;
            case 0:
                printf(ANSI_BOLD ANSI_COLOR_RED "\n--- THOAT CHUONG TRINH ---\n" ANSI_COLOR_RESET);
                break;
            default:
                printf(ANSI_COLOR_RED "Lua chon khong hop le, vui long chon lai tu 0 den 6.\n" ANSI_COLOR_RESET);
        }
    } while (chon != 0);

    return 0;
}