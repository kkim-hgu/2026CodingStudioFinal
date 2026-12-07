/*
학번:
이름:
아너코드 선언: 나 OOO는 하나님과 사람 앞에서 정직하고 성실하게 코딩 테스트를 수행하겠습니다.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ORDERS 100  // 최대 주문정보 개수
#define STATUS_COUNT 3  // 주문 처리 상태 수
#define MENU_COUNT 3    // 주문 가능한 메뉴 개수

char* status_names[STATUS_COUNT] = {
    "Waiting",
    "Cooking",
    "Completed"
};

char* menu_names[MENU_COUNT] = {
    "Steak",
    "Pasta",
    "Pizza"
};

int menu_prices[MENU_COUNT] = {
    30000,
    18000,
    22000
};

typedef struct {
    char customer[50];        // 주문자 이름
    char memo[200];           // 요청사항 메모
    int steak;                // 스테이크 수량 (30,000원)
    int pasta;                // 파스타 수량 (18,000원)
    int pizza;                // 피자 수량 (22,000원)
    int total;                // 총 결제 금액
    int status;               // 0: Waiting, 1: Cooking, 2: Completed
    int remain_time;          // 남은 조리 시간 (분: 0, 10, 20, 30)
    char completed_time[20];  // 조리 완료 시각 (미완료 시 "-", 완료 시 "HH:MM")
} ORDER;

// 프로그램 핵심 전역 변수 3개
ORDER* list[MAX_ORDERS];        // 주문 정보 포인터 배열
int count = 0;                  // 현재 주문내역 개수
int current_time = 650;         // 분단위 가상 시각, 10:50으로 초기화 (첫 메뉴 출력 시 +10분 되어 11:00 시작)

// 시간 및 주방 상태 유틸리티 함수 (완성코드 제공)
void setTime(int hour, int minute);
void addMinutes(int minutes);
void getFormattedTime(char* buf);
void printCurrentTime();
void updateKitchen();

// 일반 유틸리티 및 기본 CRUD 함수 (완성코드 제공)
void printMenu();
void removeNewline(char* str);
int calcTotalPrice(ORDER* p);
void printOneOrder(ORDER* p, int index);
void printOneOrderDetail(ORDER* p, int index);
void loadOrders();
void saveOrders();
void listOrders();
void addOrder();

// 직접 구현해야 하는 함수들 (TODO)
void searchOrder();
void editOrder();
void removeOrder();
void startCooking();
void printReport();

int main() {
    int menu;

    loadOrders();
    setTime(10, 50);

    while (1) {
        addMinutes(10);
        updateKitchen();
        printMenu();

        if (scanf("%d", &menu) != 1) break;
        getchar();

        if (menu == 1) {
            listOrders();
        }
        else if (menu == 2) {
            addOrder();
        }
        else if (menu == 3) {
            searchOrder();
        }
        else if (menu == 4) {
            editOrder();
        }
        else if (menu == 5) {
            removeOrder();
        }
        else if (menu == 6) {
            startCooking();
        }
        else if (menu == 7) {
            printReport();
        }
        else if (menu == 0) {
            saveOrders();
            for (int i = 0; i < count; i++) {
                free(list[i]);
            }
            printf("Data saved. Bye!\n");
            break;
        }
        else {
            printf("Invalid menu.\n");
        }
    }
    return 0;
}

void setTime(int hour, int minute) {
    current_time = hour * 60 + minute;
}

void addMinutes(int minutes) {
    current_time = (current_time + minutes) % (24 * 60);
}

void getFormattedTime(char* buf) {
    sprintf(buf, "%02d:%02d", current_time / 60, current_time % 60);
}

void printCurrentTime() {
    char buf[10];
    getFormattedTime(buf);
    printf("%s", buf);
}

void updateKitchen() {
    for (int i = 0; i < count; i++) {
        if (list[i]->status == 1) { // Cooking 상태인 주문만 시간 차감
            list[i]->remain_time -= 10;
            if (list[i]->remain_time <= 0) {
                list[i]->remain_time = 0;
                list[i]->status = 2; // Completed 전환
                getFormattedTime(list[i]->completed_time);
            }
        }
    }
}

void printMenu() {
    int waiting = 0, cooking = 0, completed = 0;
    for (int i = 0; i < count; i++) {
        if (list[i]->status == 0) waiting++;
        else if (list[i]->status == 1) cooking++;
        else if (list[i]->status == 2) completed++;
    }

    printf("\n===== Kitchen Order Manager [");
    printCurrentTime();
    printf("] =====\n");
    printf("(Waiting: %d | Cooking: %d | Completed: %d)\n", waiting, cooking, completed);
    printf("1. List All Orders\n");
    printf("2. Add Order\n");
    printf("3. Search Customer\n");
    printf("4. Edit Order\n");
    printf("5. Cancel Order\n");
    printf("6. Start Cooking\n");
    printf("7. Kitchen Status Report\n");
    printf("0. Save and Exit\n");
    printf("Select menu: ");
}

void removeNewline(char* str) {
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') str[len - 1] = '\0';
}

int calcTotalPrice(ORDER* p) {
    return (p->steak * menu_prices[0]) + (p->pasta * menu_prices[1]) + (p->pizza * menu_prices[2]);
}

void printOneOrder(ORDER* p, int index) {
    printf("[%d] %s (S:%d, P:%d, Z:%d | %d Won) - ",
           index + 1, p->customer, p->steak, p->pasta, p->pizza, p->total);
    if (p->status == 0) {
        printf("[Waiting]\n");
    }
    else if (p->status == 1) {
        printf("[Cooking - %d min left]\n", p->remain_time);
    }
    else {
        printf("[Completed at %s]\n", p->completed_time);
    }
}

void printOneOrderDetail(ORDER* p, int index) {
    printf("\n[%d] Customer: %s\n", index + 1, p->customer);
    printf("Menu      : Steak %d, Pasta %d, Pizza %d\n", p->steak, p->pasta, p->pizza);
    printf("Total     : %d Won\n", p->total);
    printf("Status    : %s", status_names[p->status]);
    if (p->status == 1) {
        printf(" (%d min left)", p->remain_time);
    }
    else if (p->status == 2) {
        printf(" (at %s)", p->completed_time);
    }
    printf("\n");
    printf("Memo      : %s\n", p->memo);
}

void loadOrders() {
    FILE* fp;
    ORDER* p;
    int result;

    fp = fopen("orders.txt", "r");
    count = 0;
    if (fp == NULL) {
        printf("orders.txt file not found. Start with empty list.\n");
        return;
    }

    while (count < MAX_ORDERS) {
        p = (ORDER*)malloc(sizeof(ORDER));
        if (p == NULL) {
            printf("Memory allocation failed.\n");
            break;
        }
        if (fgets(p->customer, sizeof(p->customer), fp) == NULL) {
            free(p);
            break;
        }
        removeNewline(p->customer);

        if (fgets(p->memo, sizeof(p->memo), fp) == NULL) {
            free(p);
            break;
        }
        removeNewline(p->memo);

        result = fscanf(fp, "%d %d %d",
                        &p->steak,
                        &p->pasta,
                        &p->pizza);
        if (result != 3) {
            free(p);
            break;
        }
        fgetc(fp); // consume newline
        p->total = calcTotalPrice(p);
        p->status = 0;
        p->remain_time = 0;
        strcpy(p->completed_time, "-");
        list[count] = p;
        count++;
    }
    fclose(fp);
}

void saveOrders() {
    FILE* fp;
    fp = fopen("orders.txt", "w");
    if (fp == NULL) {
        printf("File save error.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n", list[i]->customer);
        fprintf(fp, "%s\n", list[i]->memo);
        fprintf(fp, "%d %d %d\n",
                list[i]->steak,
                list[i]->pasta,
                list[i]->pizza);
    }
    fclose(fp);
}

void listOrders() {
    if (count == 0) {
        printf("No orders.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printOneOrder(list[i], i);
    }
}

void addOrder() {
    ORDER* p;

    if (count >= MAX_ORDERS) {
        printf("Order list is full.\n");
        return;
    }

    p = (ORDER*)malloc(sizeof(ORDER));
    if (p == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    printf("Customer Name: ");
    fgets(p->customer, sizeof(p->customer), stdin);
    removeNewline(p->customer);

    printf("Memo: ");
    fgets(p->memo, sizeof(p->memo), stdin);
    removeNewline(p->memo);

    printf("Steak count (30,000 Won): ");
    scanf("%d", &p->steak);

    printf("Pasta count (18,000 Won): ");
    scanf("%d", &p->pasta);

    printf("Pizza count (22,000 Won): ");
    scanf("%d", &p->pizza);
    getchar();

    p->total = calcTotalPrice(p);
    p->status = 0;          // Waiting
    p->remain_time = 0;
    strcpy(p->completed_time, "-");

    list[count] = p;
    count++;

    printf("Order added. (Total: %d Won)\n", p->total);
}

void searchOrder() {
    /*
        TODO:
        1. 전체 주문(list)의 customer에 keyword가 포함되어 있는지 strstr()로 확인한다.
        2. 일치하는 주문은 printOneOrderDetail()로 출력한다.
        3. 검색 결과가 없으면 안내 메시지("No matching order.")를 출력한다.
    */
    char keyword[50];
    int found = 0;

    printf("Enter customer keyword: ");
    fgets(keyword, sizeof(keyword), stdin);
    removeNewline(keyword);

    // TODO: Write your code here

}

void editOrder() {
    /*
        TODO:
        1. 선택한 주문이 Waiting(0) 상태가 아니면 수정 불가 메시지를 출력하고 종료한다.
        2. 주문자 이름, 요청사항 메모, 스테이크/파스타/피자 수량을 새로 입력받는다.
        3. calcTotalPrice(p)를 호출하여 총 결제 금액(p->total)을 다시 계산한다.
    */
    ORDER* p;
    int no;
    if (count == 0) {
        printf("No orders to edit.\n");
        return;
    }
    printf("\nEnter order number to edit: ");
    scanf("%d", &no);
    getchar();
    if (no < 1 || no > count) {
        printf("Invalid number.\n");
        return;
    }
    p = list[no - 1];
    printOneOrderDetail(p, no - 1);

    // TODO: Write your code here

}

void removeOrder() {
    /*
        TODO:
        1. 선택한 주문이 Waiting(0) 상태가 아니면 취소 불가 메시지를 출력하고 종료한다.
        2. 선택한 주문의 메모리를 free()로 해제한다.
        3. 뒤쪽 포인터 배열 요소를 한 칸씩 앞으로 이동한다.
        4. 전역 변수 count를 1 감소시킨다.
    */
    int no;
    if (count == 0) {
        printf("No orders to cancel.\n");
        return;
    }
    printf("\nEnter order number to cancel: ");
    scanf("%d", &no);
    getchar();
    if (no < 1 || no > count) {
        printf("Invalid number.\n");
        return;
    }
    printOneOrderDetail(list[no - 1], no - 1);

    // TODO: Write your code here

}

void startCooking() {
    /*
        TODO:
        1. 선택한 주문이 Waiting(0) 상태인지 확인한다. (이미 Cooking 또는 Completed 상태면 안내 메시지 출력 후 종료)
        2. 상태를 Cooking(1)으로 변경하고, 남은 조리 시간(remain_time)을 30으로 설정한다.
        3. 조리 시작 안내 메시지를 출력한다.
    */
    ORDER* p;
    int no;
    if (count == 0) {
        printf("No orders to cook.\n");
        return;
    }
    printf("\nEnter order number to start cooking: ");
    scanf("%d", &no);
    getchar();
    if (no < 1 || no > count) {
        printf("Invalid number.\n");
        return;
    }
    p = list[no - 1];
    printOneOrderDetail(p, no - 1);

    // TODO: Write your code here

}

void printReport() {
    /*
        TODO:
        1. 상태별 주문 건수(Waiting, Cooking, Completed)와 확정 매출(Completed 합계), 미완료 예상 매출을 계산하여 출력한다.
        2. 메뉴별(Steak, Pasta, Pizza) 전체 주문 수량을 집계하여 출력한다.
        3. 완료된 주문 목록(Completed)과 미완료 주문 목록(Waiting / Cooking)을 구분하여 출력한다.
        4. 결제 금액 기준 Top 3 주문을 출력한다.
    */
    int status_count[STATUS_COUNT] = {0};
    int total_menu[MENU_COUNT] = {0};
    int selected[MAX_ORDERS] = {0};
    int completed_sales = 0;
    int pending_sales = 0;

    if (count == 0) {
        printf("No orders for report.\n");
        return;
    }

    printf("\n===== Kitchen Sales & Status Report =====\n");
    // TODO 1: 상태별 건수, 확정 매출, 미완료 예상 매출 출력


    printf("\n===== Menu Sales Statistics =====\n");
    // TODO 2: 메뉴별 전체 판매 수량 출력


    printf("\n===== Completed Orders =====\n");
    // TODO 3-1: 완료된 주문(status == 2) 목록 출력 (printOneOrder 활용)


    printf("\n===== Pending Orders (Waiting / Cooking) =====\n");
    // TODO 3-2: 미완료 주문(status != 2) 목록 출력 (printOneOrder 활용)


    printf("\n===== Top 3 Orders by Amount =====\n");
    // TODO 4: 결제 금액 기준 Top 3 주문 출력


}
