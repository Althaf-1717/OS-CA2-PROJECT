#include <stdio.h>
#include <string.h>

#define DISK_SIZE 50
#define MAX_FILES 10

// Disk block states
// 0 = Free, 1 = Allocated, -1 = Corrupted
int disk[DISK_SIZE];

// Directory structure
struct File {
    char name[20];
    int size;
    int start;
    int status; // 1 = Active, 0 = Lost
};

struct File directory[MAX_FILES];
int fileCount = 0;

// Initialize disk
void initializeDisk() {
    for (int i = 0; i < DISK_SIZE; i++)
        disk[i] = 0;
}

// Display disk blocks
void displayDisk() {
    printf("\nDisk Blocks:\n");
    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == 0)
            printf("[F] ");
        else if (disk[i] == 1)
            printf("[A] ");
        else
            printf("[C] ");
    }
    printf("\n");
}

// Allocate file using contiguous allocation
void allocateFile() {
    char fname[20];
    int fsize;

    printf("\nEnter file name: ");
    scanf("%s", fname);
    printf("Enter file size: ");
    scanf("%d", &fsize);

    int start = -1, count = 0;

    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == 0) {
            if (start == -1)
                start = i;
            count++;
            if (count == fsize)
                break;
        } else {
            start = -1;
            count = 0;
        }
    }

    if (count < fsize) {
        printf("Insufficient contiguous space!\n");
        return;
    }

    for (int i = start; i < start + fsize; i++)
        disk[i] = 1;

    strcpy(directory[fileCount].name, fname);
    directory[fileCount].size = fsize;
    directory[fileCount].start = start;
    directory[fileCount].status = 1;
    fileCount++;

    printf("File allocated successfully.\n");
}

// Simulate disk crash
void simulateCrash() {
    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == 1)
            disk[i] = -1;
    }

    for (int i = 0; i < fileCount; i++)
        directory[i].status = 0;

    printf("\nDisk crash simulated! Metadata lost.\n");
}

// Recover disk
void recoverDisk() {
    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == -1)
            disk[i] = 1;
    }

    for (int i = 0; i < fileCount; i++)
        directory[i].status = 1;

    printf("\nDisk recovered successfully.\n");
}

// Optimize disk (defragmentation)
void optimizeDisk() {
    int newDisk[DISK_SIZE];
    for (int i = 0; i < DISK_SIZE; i++)
        newDisk[i] = 0;

    int pointer = 0;

    for (int i = 0; i < fileCount; i++) {
        directory[i].start = pointer;
        for (int j = 0; j < directory[i].size; j++)
            newDisk[pointer++] = 1;
    }

    for (int i = 0; i < DISK_SIZE; i++)
        disk[i] = newDisk[i];

    printf("\nDisk optimized successfully.\n");
}

// Display directory
void displayDirectory() {
    printf("\nDirectory Table:\n");
    printf("Name\tSize\tStart\tStatus\n");
    for (int i = 0; i < fileCount; i++) {
        printf("%s\t%d\t%d\t%s\n",
               directory[i].name,
               directory[i].size,
               directory[i].start,
               directory[i].status ? "Active" : "Lost");
    }
}

int main() {
    int choice;
    initializeDisk();

    while (1) {
        printf("\n--- File System Recovery & Optimization ---\n");
        printf("1. Allocate File\n");
        printf("2. Simulate Disk Crash\n");
        printf("3. Recover Disk\n");
        printf("4. Optimize Disk\n");
        printf("5. Display Disk\n");
        printf("6. Display Directory\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: allocateFile(); break;
            case 2: simulateCrash(); break;
            case 3: recoverDisk(); break;
            case 4: optimizeDisk(); break;
            case 5: displayDisk(); break;
            case 6: displayDirectory(); break;
            case 7: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
