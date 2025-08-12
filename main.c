#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define NAME_LEN 50
#define HOMETOWN_LEN 50
#define CLASS_LEN 30
#define PHONE_LEN 20

int count_id = 1;

typedef struct Student {
    int id;
    char name[NAME_LEN];
    int age;
    char hometown[HOMETOWN_LEN];
    char class_name[CLASS_LEN];
    char phone[PHONE_LEN];
} Student;

/* Node của danh sách đang học (singly) */
typedef struct SNode {
    Student s;
    struct SNode* next;
} SNode;

/* Node của danh sách đã tốt nghiệp (double) */
typedef struct DNode {
    Student s;
    struct DNode* prev;
    struct DNode* next;
} DNode;

void showMenu() {
    printf("\n--- STUDENT MANAGER ---\n");
    printf("1. Them sinh vien\n");
    printf("2. Hien thi danh sach sinh vien (dang hoc)\n");
    printf("3. Xoa sinh vien theo ID\n");
    printf("4. Cap nhat thong tin sinh vien\n");
    printf("5. Danh dau sinh vien tot nghiep (chuyen sang danh sach tot nghiep)\n");
    printf("6. Sap xep sinh vien theo lop\n");
    printf("7. Tim kiem sinh vien theo ten\n");
    printf("8. Thoat\n");
}

/* fgets + strip newline using strcspn */
void read_str_strip(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

/* tao node SNode */
SNode* createStudentNode(const char* name, int age, const char* hometown, const char* class_name, const char* phone) {
    SNode* node = malloc(sizeof(SNode));
    if (!node) { perror("malloc"); exit(EXIT_FAILURE); }
    node->s.id = count_id++;
    strncpy(node->s.name, name, NAME_LEN-1); node->s.name[NAME_LEN-1] = '\0';
    node->s.age = age;
    strncpy(node->s.hometown, hometown, HOMETOWN_LEN-1); node->s.hometown[HOMETOWN_LEN-1] = '\0';
    strncpy(node->s.class_name, class_name, CLASS_LEN-1); node->s.class_name[CLASS_LEN-1] = '\0';
    strncpy(node->s.phone, phone, PHONE_LEN-1); node->s.phone[PHONE_LEN-1] = '\0';
    node->next = NULL;
    return node;
}

/* Them sinh vien vao cuoi danh sach (SLL) */
SNode* addStudent(SNode* head) {
    char name[NAME_LEN], hometown[HOMETOWN_LEN], class_name[CLASS_LEN], phone[PHONE_LEN];
    int age;

    printf("Nhap ten: ");
    read_str_strip(name, NAME_LEN);

    printf("Nhap age: ");
    if (scanf("%d", &age) != 1) { age = 0; }
    getchar(); /* consume newline after scanf */

    printf("Nhap hometown: ");
    read_str_strip(hometown, HOMETOWN_LEN);

    printf("Nhap class: ");
    read_str_strip(class_name, CLASS_LEN);

    printf("Nhap phone: ");
    read_str_strip(phone, PHONE_LEN);

    SNode* node = createStudentNode(name, age, hometown, class_name, phone);
    if (head == NULL) {
        head = node;
    } else {
        SNode* cur = head;
        while (cur->next != NULL) cur = cur->next;
        cur->next = node;
    }
    printf("Da them sinh vien (ID = %d)\n", node->s.id);
    return head;
}

/* Hien thi danh sach dang hoc */
void showList(SNode* head) {
    if (head == NULL) {
        printf("Danh sach dang hoc rong\n");
        return;
    }
    printf("\n--- Danh sach dang hoc ---\n");
    SNode* cur = head;
    while (cur) {
        Student *p = &cur->s;
        printf("ID=%d, Name=%s, Age=%d, Hometown=%s, Class=%s, Phone=%s\n",
               p->id, p->name, p->age, p->hometown, p->class_name, p->phone);
        cur = cur->next;
    }
}

/* Xoa theo ID (SLL) */
SNode* deleteByID(SNode* head) {
    if (!head) {
        printf("Danh sach rong\n");
        return NULL;
    }
    int id;
    printf("Nhap ID can xoa: ");
    if (scanf("%d", &id) != 1) id = -1;
    getchar(); /* consume newline */

    SNode* cur = head;
    SNode* prev = NULL;
    while (cur) {
        if (cur->s.id == id) break;
        prev = cur;
        cur = cur->next;
    }
    if (!cur) {
        printf("ID khong ton tai\n");
        return head;
    }
    if (prev == NULL) {
        SNode* nxt = head->next;
        free(head);
        printf("Da xoa sinh vien ID=%d\n", id);
        return nxt;
    } else {
        prev->next = cur->next;
        free(cur);
        printf("Da xoa sinh vien ID=%d\n", id);
        return head;
    }
}

/* Cap nhat thong tin theo ID (name, age, class_name, phone) */
void updateByID(SNode* head) {
    if (!head) {
        printf("Danh sach rong\n");
        return;
    }
    int id;
    printf("Nhap ID muon cap nhat: ");
    if (scanf("%d", &id) != 1) id = -1;
    getchar(); /* consume newline */

    SNode* cur = head;
    while (cur && cur->s.id != id) cur = cur->next;
    if (!cur) {
        printf("Khong tim thay ID\n");
        return;
    }
    char buf[MAX];

    printf("Nhap ten moi (enter de giu nguyen): ");
    read_str_strip(buf, MAX);
    if (strlen(buf) > 0) {
        strncpy(cur->s.name, buf, NAME_LEN-1);
        cur->s.name[NAME_LEN-1] = '\0';
    }

    printf("Nhap age moi (enter de giu nguyen): ");
    /* read integer via scanf, then getchar */
    char tmp[MAX];
    read_str_strip(tmp, MAX);
    if (strlen(tmp) > 0) {
        cur->s.age = atoi(tmp);
    }

    printf("Nhap class moi (enter de giu nguyen): ");
    read_str_strip(buf, MAX);
    if (strlen(buf) > 0) {
        strncpy(cur->s.class_name, buf, CLASS_LEN-1);
        cur->s.class_name[CLASS_LEN-1] = '\0';
    }

    printf("Nhap phone moi (enter de giu nguyen): ");
    read_str_strip(buf, MAX);
    if (strlen(buf) > 0) {
        strncpy(cur->s.phone, buf, PHONE_LEN-1);
        cur->s.phone[PHONE_LEN-1] = '\0';
    }

    printf("Da cap nhat ID=%d\n", id);
}

/* Append to DLL tail */
DNode* appendToDone(DNode* doneHead, Student s) {
    DNode* node = malloc(sizeof(DNode));
    if (!node) { perror("malloc"); exit(EXIT_FAILURE); }
    node->s = s;
    node->prev = node->next = NULL;
    if (!doneHead) return node;
    DNode* t = doneHead;
    while (t->next) t = t->next;
    t->next = node;
    node->prev = t;
    return doneHead;
}

/* Danh dau tot nghiep: tim ID trong SLL, remove tu SLL va push vao DLL */
SNode* markGraduated(SNode* head, DNode** doneHead) {
    if (!head) {
        printf("Danh sach dang hoc rong\n");
        return NULL;
    }
    int id;
    printf("Nhap ID can danh dau tot nghiep: ");
    if (scanf("%d", &id) != 1) id = -1;
    getchar(); /* consume newline */

    SNode* cur = head;
    SNode* prev = NULL;
    while (cur && cur->s.id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) {
        printf("Khong tim thay ID\n");
        return head;
    }

    Student copy = cur->s;
    if (prev == NULL) {
        head = cur->next;
    } else {
        prev->next = cur->next;
    }
    free(cur);

    *doneHead = appendToDone(*doneHead, copy);
    printf("Da chuyen ID=%d sang danh sach tot nghiep\n", id);
    return head;
}

/* Hien thi danh sach tot nghiep (DLL) */
void showDone(DNode* doneHead) {
    if (!doneHead) {
        printf("Danh sach tot nghiep rong\n");
        return;
    }
    printf("\n--- Danh sach tot nghiep ---\n");
    DNode* cur = doneHead;
    while (cur) {
        Student *p = &cur->s;
        printf("ID=%d, Name=%s, Age=%d, Hometown=%s, Class=%s, Phone=%s\n",
               p->id, p->name, p->age, p->hometown, p->class_name, p->phone);
        cur = cur->next;
    }
}

/* Tim kiem theo ten (su dung strstr) */
void searchByName(SNode* head) {
    if (!head) {
        printf("Danh sach rong\n");
        return;
    }
    char key[MAX];
    printf("Nhap tu khoa ten can tim: ");
    read_str_strip(key, MAX);

    int found = 0;
    SNode* cur = head;
    printf("\n--- Ket qua tim kiem ---\n");
    while (cur) {
        if (strstr(cur->s.name, key)) {
            Student *p = &cur->s;
            printf("ID=%d, Name=%s, Age=%d, Hometown=%s, Class=%s, Phone=%s\n",
                   p->id, p->name, p->age, p->hometown, p->class_name, p->phone);
            found = 1;
        }
        cur = cur->next;
    }
    if (!found) printf("Khong tim thay\n");
}

/* Sap xep theo class_name (bubble sort, hoan doi Student data) */
void sortByClass(SNode* head) {
    if (!head || !head->next) {
        printf("Khong co hoac chi 1 phan tu, khong can sap xep\n");
        return;
    }
    int swapped;
    do {
        swapped = 0;
        SNode* cur = head;
        while (cur->next) {
            if (strcmp(cur->s.class_name, cur->next->s.class_name) > 0) {
                Student tmp = cur->s;
                cur->s = cur->next->s;
                cur->next->s = tmp;
                swapped = 1;
            }
            cur = cur->next;
        }
    } while (swapped);
    printf("Da sap xep theo lop\n");
}

/* Giai phong SLL */
void freeSLL(SNode* head) {
    SNode* cur = head;
    while (cur) {
        SNode* n = cur->next;
        free(cur);
        cur = n;
    }
}

/* Giai phong DLL */
void freeDLL(DNode* head) {
    DNode* cur = head;
    while (cur) {
        DNode* n = cur->next;
        free(cur);
        cur = n;
    }
}

int main(void) {
    SNode* head = NULL;
    DNode* doneHead = NULL;

    int choice;
    do {
        showMenu();
        printf("Lua chon cua ban: ");
        if (scanf("%d", &choice) != 1) choice = -1;
        getchar(); /* consume newline */

        switch (choice) {
            case 1:
                head = addStudent(head);
                break;
            case 2:
                showList(head);
                showDone(doneHead);
                break;
            case 3:
                head = deleteByID(head);
                break;
            case 4:
                updateByID(head);
                break;
            case 5:
                head = markGraduated(head, &doneHead);
                break;
            case 6:
                sortByClass(head);
                break;
            case 7:
                searchByName(head);
                break;
            case 8:
                printf("Thoat va giai phong bo nho...\n");
                freeSLL(head);
                freeDLL(doneHead);
                break;
            default:
                printf("Lua chon khong hop le\n");
                break;
        }
    } while (choice != 8);

    return 0;
}
