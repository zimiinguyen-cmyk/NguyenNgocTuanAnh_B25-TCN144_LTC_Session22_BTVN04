#include <stdio.h>
#include <string.h>

struct Date {
    int day;
    int month;
    int year;
};

struct Order {
    char orderID[20];
    char customerName[50];
    struct Date orderDate;
    float totalAmount;
    char status[20];
};

void inputString(char *str, int size) {
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

void addOrder(struct Order orders[], int *count) {
    printf("Nhap ma don hang: ");
    inputString(orders[*count].orderID, 20);

    printf("Nhap ten khach hang: ");
    inputString(orders[*count].customerName, 50);

    printf("Nhap ngay dat hang (day month year): ");
    scanf("%d %d %d", 
          &orders[*count].orderDate.day,
          &orders[*count].orderDate.month,
          &orders[*count].orderDate.year);
    getchar();

    printf("Nhap tong tien: ");
    scanf("%f", &orders[*count].totalAmount);
    getchar();

    printf("Nhap trang thai (Dang xu ly / Da giao / Huy): ");
    inputString(orders[*count].status, 20);

    (*count)++;
}

void showOrders(struct Order orders[], int count) {
    if (count == 0) {
        printf("Chua co don hang nao\n");
        return;
    }

    printf("\nDanh sach don hang\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s | %s | %02d/%02d/%04d | %.2f | %s\n",
               i + 1,
               orders[i].orderID,
               orders[i].customerName,
               orders[i].orderDate.day,
               orders[i].orderDate.month,
               orders[i].orderDate.year,
               orders[i].totalAmount,
               orders[i].status);
    }
}

void searchOrder(struct Order orders[], int count) {
    char id[20];
    printf("Nhap ma don hang can tim: ");
    inputString(id, 20);

    for (int i = 0; i < count; i++) {
        if (strcmp(orders[i].orderID, id) == 0) {
            printf("Tim thay: %s | %s | %02d/%02d/%04d | %.2f | %s\n",
                   orders[i].orderID,
                   orders[i].customerName,
                   orders[i].orderDate.day,
                   orders[i].orderDate.month,
                   orders[i].orderDate.year,
                   orders[i].totalAmount,
                   orders[i].status);
            return;
        }
    }

    printf("Khong tim thay don hang\n");
}

void deleteOrder(struct Order orders[], int *count) {
    char id[20];
    printf("Nhap ma don hang can xoa: ");
    inputString(id, 20);

    for (int i = 0; i < *count; i++) {
        if (strcmp(orders[i].orderID, id) == 0) {
            for (int j = i; j < *count - 1; j++) {
                orders[j] = orders[j + 1];
            }
            (*count)--;
            printf("Da xoa thanh cong\n");
            return;
        }
    }

    printf("Khong tim thay don hang de xoa\n");
}

int main() {
    struct Order orders[100];
    int count = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Them don hang\n");
        printf("2. Hien thi danh sach don hang\n");
        printf("3. Tim kiem don hang theo ma\n");
        printf("4. Xoa don hang theo ma\n");
        printf("0. Thoat\n");
        printf("Chon: ");

        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                addOrder(orders, &count);
                break;
            case 2:
                showOrders(orders, count);
                break;
            case 3:
                searchOrder(orders, count);
                break;
            case 4:
                deleteOrder(orders, &count);
                break;
            case 0:
                printf("Thoat chuong trinh\n");
                break;
            default:
                printf("Lua chon khong hop le\n");
        }

    } while (choice != 0);

    return 0;
}