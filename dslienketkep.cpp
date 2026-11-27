#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char hoten[30];
    int masv;
    float d1, d2, d3;
} Data;

typedef struct tagNode {
    Data infor;
    struct tagNode *next, *prev;
} Node;

typedef struct {
    Node *pHead;
    Node *pTail;
    int spt;
} LList;

void initList(LList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}

int emptyList(LList L) {
    return (L.spt == 0);
}

//void insert_Head(LList *L, Data x) {
//    Node *pp = (Node*)malloc(sizeof(Node));
//    pp->infor = x;
//    pp->next = NULL;
//    pp->prev = NULL;
//
//    if (emptyList(*L)) {
//        L->pHead = pp;
//        L->pTail = pp;
//    } else {
//        pp->next = L->pHead;
//        L->pHead->prev = pp;
//        L->pHead = pp;
//    }
//
//    L->spt++;
//}

void insert_Tail(LList *L, Data x) {
    Node *pp = (Node*)malloc(sizeof(Node));
    pp->infor = x;
    pp->next = NULL;
    pp->prev = NULL;

    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        L->pTail->next = pp;
        pp->prev = L->pTail;
        L->pTail = pp;
    }

    L->spt++;
}

void insert_After(LList *L, Data x, int ma) {
    Node *pp = L->pHead;

    while (pp != NULL && pp->infor.masv != ma) {
        pp = pp->next;
    }

    if (pp == NULL) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    Node *q = (Node*)malloc(sizeof(Node));
    q->infor = x;
    q->next = pp->next;
    q->prev = pp;

    if (pp->next != NULL) {
        pp->next->prev = q;
    } else {
        L->pTail = q;
    }
    
    pp->next = q;
    L->spt++;
}

void delete_Node(LList *L, int ma) {
    if (emptyList(*L)) {
        printf("Danh sach rong!\n");
        return;
    }

    Node *pp = L->pHead;
    while (pp != NULL && pp->infor.masv != ma) {
        pp = pp->next;
    }

    if (pp == NULL) {
        printf("Khong tim thay sinh vien!\n");
        return;
    }

    if (pp == L->pHead) {
        L->pHead = pp->next;
    } else {
        pp->prev->next = pp->next;
    }

    if (pp == L->pTail) {
        L->pTail = pp->prev;
    } else {
        pp->next->prev = pp->prev;
    }

    free(pp);
    L->spt--;

    printf("Da xoa sinh vien!\n");
}

void nhap(Data *x) {
    printf("Nhap ma SV: ");
    scanf("%d", &x->masv);

    if (x->masv > 0) {
        printf("Nhap ho ten: ");
        scanf(" %29[^\n]", x->hoten);

        printf("Nhap diem mon 1: ");
        scanf("%f", &x->d1);

        printf("Nhap diem mon 2: ");
        scanf("%f", &x->d2);

        printf("Nhap diem mon 3: ");
        scanf("%f", &x->d3);
    }
}

void in(Data x) {
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",
           x.hoten, x.masv, x.d1, x.d2, x.d3);
}

void processList_next(LList L) {
    Node *pp = L.pHead;
    if (emptyList(L)) {
        printf("Danh sach rong!\n");
        return;
    }
    while (pp != NULL) {
        in(pp->infor);
        pp = pp->next;
    }
}

void processList_prev(LList L) {
    Node *pp = L.pTail;
    if (emptyList(L)) {
        printf("Danh sach rong!\n");
        return;
    }
    while (pp != NULL) {
        in(pp->infor);
        pp = pp->prev;
    }
}

int main() {
    LList L;
    int kt = 0;
    Data x;
    int ma;

    initList(&L);

    do {
        printf("\nCHUONG TRINH DSLK KEP SINH VIEN\n");
        printf("\n1: Them nut vao dau danh sach");
        printf("\n2: Them nut vao cuoi danh sach");
        printf("\n3: Them nut vao sau mot nut khac");
        printf("\n4: Xoa sinh vien theo ma");
        printf("\n9: Duyet danh sach dau ve cuoi");
        printf("\n10: Duyet danh sach cuoi ve dau");
        printf("\n0: Thoat");
        printf("\nMoi chon: ");

        int chon;
        scanf("%d", &chon);

        switch (chon) {
            case 1:
                nhap(&x);
                if (x.masv > 0)
                    insert_Head(&L, x);
                break;

            case 2:
                nhap(&x);
                if (x.masv > 0)
                    insert_Tail(&L, x);
                break;

            case 3:
                printf("Nhap ma SV can chen sau: ");
                scanf("%d", &ma);
                nhap(&x);
                if (x.masv > 0)
                    insert_After(&L, x, ma);
                break;

            case 4:
                printf("Nhap ma SV can xoa: ");
                scanf("%d", &ma);
                delete_Node(&L, ma);
                break;

            case 9:
                processList_next(L);
                break;

            case 10:
                processList_prev(L);
                break;

            case 0:
                printf("Bye bye\n");
                kt = 1;
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while (kt == 0);

    return 0;
}
