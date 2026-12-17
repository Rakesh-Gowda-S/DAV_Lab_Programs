#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Evidence {
    int id, caseId;
    char device[50], investigator[50], status[30];
    struct Evidence *next;
};

struct Undo {
    int id;
    char status[30], investigator[50];
    struct Undo *next;
};

struct Transfer {
    int evidenceId;
    char from[50], to[50], date[20];
};

struct Evidence *head = NULL;
struct Undo *top = NULL;

struct Transfer q[100];
int front = 0, rear = -1;

int cases[100], caseCount = 0;
char investigators[100][50];
int investigatorCount = 0;

void saveDetails(int caseId, char name[]) {
    int i, found = 0;

    for (i = 0; i < caseCount; i++)
        if (cases[i] == caseId)
            found = 1;

    if (!found)
        cases[caseCount++] = caseId;

    found = 0;

    for (i = 0; i < investigatorCount; i++)
        if (strcmp(investigators[i], name) == 0)
            found = 1;

    if (!found)
        strcpy(investigators[investigatorCount++], name);
}

struct Evidence *search(int id) {
    struct Evidence *p = head;

    while (p != NULL) {
        if (p->id == id)
            return p;
        p = p->next;
    }

    return NULL;
}

void insert() {
    struct Evidence *n = malloc(sizeof(struct Evidence));

    printf("Enter Evidence ID: ");
    scanf("%d", &n->id);

    if (search(n->id) != NULL) {
        printf("Evidence ID already exists!\n");
        free(n);
        return;
    }

    printf("Enter Case ID: ");
    scanf("%d", &n->caseId);

    printf("Enter Device: ");
    scanf("%49s", n->device);

    printf("Enter Investigator: ");
    scanf("%49s", n->investigator);

    printf("Enter Status: ");
    scanf("%29s", n->status);

    saveDetails(n->caseId, n->investigator);

    n->next = head;
    head = n;

    printf("Evidence registered successfully!\n");
}

void display() {
    struct Evidence *p = head;

    if (p == NULL) {
        printf("No evidence records found.\n");
        return;
    }

    while (p != NULL) {
        printf("\nID: %d  Case: %d", p->id, p->caseId);
        printf("\nDevice: %s", p->device);
        printf("\nInvestigator: %s", p->investigator);
        printf("\nStatus: %s\n", p->status);
        p = p->next;
    }
}

void searchEvidence() {
    int id;
    struct Evidence *p;

    printf("Enter Evidence ID: ");
    scanf("%d", &id);

    p = search(id);

    if (p == NULL)
        printf("Evidence not found.\n");
    else
        printf("Found: ID=%d Case=%d Device=%s Status=%s\n",
               p->id, p->caseId, p->device, p->status);
}

void update() {
    int id;
    struct Evidence *p;
    struct Undo *u;

    printf("Enter Evidence ID: ");
    scanf("%d", &id);

    p = search(id);

    if (p == NULL) {
        printf("Evidence not found.\n");
        return;
    }

    u = malloc(sizeof(struct Undo));
    u->id = id;
    strcpy(u->status, p->status);
    strcpy(u->investigator, p->investigator);

    u->next = top;
    top = u;

    printf("Enter new Status: ");
    scanf("%29s", p->status);

    printf("Enter new Investigator: ");
    scanf("%49s", p->investigator);

    saveDetails(p->caseId, p->investigator);

    printf("Evidence updated successfully!\n");
}

void undo() {
    struct Undo *u;
    struct Evidence *p;

    if (top == NULL) {
        printf("Nothing to undo.\n");
        return;
    }

    u = top;
    top = top->next;

    p = search(u->id);

    if (p != NULL) {
        strcpy(p->status, u->status);
        strcpy(p->investigator, u->investigator);
        printf("Previous modification restored.\n");
    } else {
        printf("Evidence record no longer exists.\n");
    }

    free(u);
}

void transfer() {
    if (rear == 99) {
        printf("Transfer queue is full.\n");
        return;
    }

    rear++;

    printf("Enter Evidence ID: ");
    scanf("%d", &q[rear].evidenceId);

    if (search(q[rear].evidenceId) == NULL) {      
        printf("Evidence not found.\n");
        rear--;
        return;
    }

    printf("Enter From: ");
    scanf("%49s", q[rear].from);

    printf("Enter To: ");
    scanf("%49s", q[rear].to);

    printf("Enter Date: ");
    scanf("%19s", q[rear].date);

    printf("Transfer recorded successfully!\n");
}

void transferHistory() {
    int i;

    if (front > rear) {
        printf("No transfer records.\n");
        return;
    }

    for (i = front; i <= rear; i++) {
        printf("\nEvidence ID: %d", q[i].evidenceId);
        printf("\nFrom: %s To: %s", q[i].from, q[i].to);
        printf("\nDate: %s\n", q[i].date);
    }
}

void deleteEvidence() {
    int id;
    struct Evidence *p = head, *prev = NULL;

    printf("Enter Evidence ID: ");
    scanf("%d", &id);

    while (p != NULL && p->id != id) {
        prev = p;
        p = p->next;
    }

    if (p == NULL) {
        printf("Evidence not found.\n");
        return;
    }

    if (prev == NULL)
        head = p->next;
    else
        prev->next = p->next;

    free(p);
    printf("Evidence deleted successfully!\n");
}

void caseReport() {
    int id;
    struct Evidence *p = head;

    printf("Enter Case ID: ");
    scanf("%d", &id);

    printf("\nEvidence Report for Case %d\n", id);

    while (p != NULL) {
        if (p->caseId == id)
            printf("ID: %d Device: %s Investigator: %s Status: %s\n",
                   p->id, p->device, p->investigator, p->status);
        p = p->next;
    }
}

void investigatorReport() {
    int i;

    printf("\nRegistered Cases:\n");
    for (i = 0; i < caseCount; i++)
        printf("%d ", cases[i]);

    printf("\nInvestigators:\n");
    for (i = 0; i < investigatorCount; i++)
        printf("%s\n", investigators[i]);
}

int main() {
    int choice;

    do {
        printf("\n\nDIGITAL FORENSIC EVIDENCE MANAGEMENT");
        printf("\n1. Register Evidence");
        printf("\n2. Display Evidence");
        printf("\n3. Search Evidence");
        printf("\n4. Update Evidence");
        printf("\n5. Undo Modification");
        printf("\n6. Record Evidence Transfer");
        printf("\n7. View Transfer History");
        printf("\n8. Delete Evidence");
        printf("\n9. Case-wise Report");
        printf("\n10. Investigator and Case Details");
        printf("\n11. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: insert(); break;
            case 2: display(); break;
            case 3: searchEvidence(); break;
            case 4: update(); break;
            case 5: undo(); break;
            case 6: transfer(); break;
            case 7: transferHistory(); break;
            case 8: deleteEvidence(); break;
            case 9: caseReport(); break;
            case 10: investigatorReport(); break;
            case 11: printf("Exiting program.\n"); break;
            default: printf("Invalid choice.\n");
        }

    } while (choice != 11);

    return 0;
}