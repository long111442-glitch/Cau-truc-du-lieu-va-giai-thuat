#include <stdio.h>
#include <stdlib.h>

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
} DList;

void initList(DList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}

int emptyList(DList L) {
    return (L.spt == 0);
}

void insert_Head(DList *L, Data x) {
    Node *pp = (Node *)malloc(sizeof(Node));
    if (pp == NULL) return;
    pp->infor = x;

    if (emptyList(*L)) {
        pp->next = pp;
        pp->prev = pp;
        L->pHead = pp;
        L->pTail = pp;
    } else {
        pp->next = L->pHead;
        pp->prev = L->pTail;
        L->pHead->prev = pp;
        L->pTail->next = pp;
        L->pHead = pp;
    }
    L->spt++;
}

void insert_Tail(DList *L, Data x) {
    Node *pp = (Node *)malloc(sizeof(Node));
    if (pp == NULL) return;
    pp->infor = x;

    if (emptyList(*L)) {
        pp->next = pp;
        pp->prev = pp;
        L->pHead = pp;
        L->pTail = pp;
    } else {
        pp->prev = L->pTail;
        pp->next = L->pHead;
        L->pTail->next = pp;
        L->pHead->prev = pp;
        L->pTail = pp;
    }
    L->spt++;
}

void insert_After(DList *L, Node *q, Data x) {
    if (q == NULL || emptyList(*L)) return;

    if (q == L->pTail) {
        insert_Tail(L, x);
        return;
    }

    Node *pp = (Node *)malloc(sizeof(Node));
    if (pp == NULL) return;
    pp->infor = x;
    pp->next = q->next;
    pp->prev = q;
    q->next->prev = pp;
    q->next = pp;
    L->spt++;
}

Node* search(DList *L, int msv) {
    if (emptyList(*L)) return NULL;

    Node *pp = L->pHead;
    int i = 0;
    while (i < L->spt) {
        if (pp->infor.masv == msv) return pp;
        pp = pp->next;
        i++;
    }
    return NULL;
}

void del_Head(DList *L) {
    if (emptyList(*L)) return;

    Node *pp = L->pHead;
    if (L->spt == 1) {
        L->pHead = NULL;
        L->pTail = NULL;
    } else {
        L->pHead = pp->next;
        L->pHead->prev = L->pTail;
        L->pTail->next = L->pHead;
    }
    free(pp);
    L->spt--;
}

void del_After(DList *L, Node *q) {
    if (emptyList(*L) || q == NULL || L->spt == 1) return;

    Node *pp = q->next;
    if (pp == L->pHead) {
        del_Head(L);
        return;
    }

    q->next = pp->next;
    pp->next->prev = q;
    if (pp == L->pTail) {
        L->pTail = q;
    }
    free(pp);
    L->spt--;
}

void del_K(DList *L, int msv) {
    if (emptyList(*L)) return;

    Node *pp = L->pHead;
    Node *q = L->pTail;
    int i = 0;
    while (i < L->spt && pp->infor.masv != msv) {
        q = pp;
        pp = pp->next;
        i++;
    }

    if (i == L->spt) return;

    if (pp == L->pHead) {
        del_Head(L);
    } else {
        del_After(L, q);
    }
}

void nhap(Data *x) {
    printf("Nhap ma sv: ");
    scanf("%d", &(x->masv));
    if (x->masv > 0) {
        printf("Nhap ten sv: ");
        scanf("%29s", x->hoten);
        printf("Nhap diem mon 1: ");
        scanf("%f", &(x->d1));
        printf("Nhap diem mon 2: ");
        scanf("%f", &(x->d2));
        printf("Nhap diem mon 3: ");
        scanf("%f", &(x->d3));
    }
}

void in(Data x) {
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",
           x.hoten, x.masv, x.d1, x.d2, x.d3);
}

void processList(DList L) {
    if (emptyList(L)) return;

    Node *pp = L.pHead;
    int i = 0;
    while (i < L.spt) {
        in(pp->infor);
        pp = pp->next;
        i++;
    }
}

void processList1(DList L) {
    if (emptyList(L)) return;

    Node *pp = L.pTail;
    int i = 0;
    while (i < L.spt) {
        in(pp->infor);
        pp = pp->prev;
        i++;
    }
}

int main() {
    DList L;
    int kt = 0;
    Data x;
    initList(&L);

    do {
        printf("\nChuong trinh lam viec voi DSLK kep vong SV\n");
        printf("1: Them nut vao dau danh sach\n");
        printf("2: Them nut vao cuoi danh sach\n");
        printf("3: Them nut vao sau mot nut co ma SV\n");
        printf("4: Xoa nut theo ma SV\n");
        printf("9: Duyet ds tu dau (next)\n");
        printf("10: Duyet ds tu cuoi (prev)\n");
        printf("0: Thoat\n");
        printf("Moi ban chon: ");

        int chon;
        scanf("%d", &chon);

        switch (chon) {
            case 1:
                printf("Nhap thong tin sv can them:\n");
                nhap(&x);
                if (x.masv > 0) {
                    insert_Head(&L, x);
                }
                break;
            case 2:
                printf("Nhap thong tin sv can them:\n");
                nhap(&x);
                if (x.masv > 0) {
                    insert_Tail(&L, x);
                }
                break;
            case 3: {
                int msv;
                printf("Nhap ma sv can chen sau: ");
                scanf("%d", &msv);
                Node *q = search(&L, msv);
                if (q != NULL) {
                    printf("Nhap thong tin sv can them:\n");
                    nhap(&x);
                    if (x.masv > 0) {
                        insert_After(&L, q, x);
                    }
                } else {
                    printf("Khong tim thay ma sv %d\n", msv);
                }
                break;
            }
            case 4: {
                int msv;
                printf("Nhap ma sv can xoa: ");
                scanf("%d", &msv);
                del_K(&L, msv);
                break;
            }
            case 9:
                processList(L);
                break;
            case 10:
                processList1(L);
                break;
            case 0:
                printf("Bye bye\n");
                kt = 1;
                break;
            default:
                printf("Lua chon khong hop le!\n");
                break;
        }
    } while (kt == 0);

    while (!emptyList(L)) {
        del_Head(&L);
    }

    return 0;
}
