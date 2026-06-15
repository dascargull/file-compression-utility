#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void writeLog(const char *message);
void checkDirectories();
void showArchiveInfo();
void runTests();
void utilitiesMenu();

int main() {
    int choice;
    char command[300];
    char archive_path[] = "output/managed_archive";

    while (1) {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Compress Files\n");
        printf("2. Extract Files\n");
        printf("3. Utilities\n");
        printf("4. Exit\n");
        printf("Enter choice: ");

        scanf("%d", &choice);

        switch(choice) {

            case 1:
                printf("\n[INFO] Starting Compression...\n");

                if (system("ls input/* > /dev/null 2>&1") != 0) {
                    printf("ERROR: No files found in 'input/' directory.\n");
                    break;
                }

                sprintf(command, "tar -cf %s.tar input/*", archive_path);
                if (system(command) == 0) {

                    sprintf(command, "gzip -f %s.tar", archive_path);
                    if (system(command) == 0) {
                        printf("SUCCESS: Archive created at %s.tar.gz\n", archive_path);
                    }
                }
                break;

            case 2:
                printf("\n[INFO] Starting Extraction...\n");

                sprintf(command, "gzip -d %s.tar.gz", archive_path);
                system(command);

                sprintf(command, "tar -xf %s.tar -C output/", archive_path);
                system(command);

                printf("Extraction complete!\n");
                break;

            case 3:
                utilitiesMenu();
                break;

            case 4:
                printf("Exiting program...\n");
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

//
// ================= UTILITIES SECTION =================
//

void utilitiesMenu() {
    int choice;

    do {
        printf("\n========== UTILITIES MENU ==========\n");
        printf("1. Check Required Directories\n");
        printf("2. Show Archive Information\n");
        printf("3. Run System Tests\n");
        printf("4. Back to Main Menu\n");
        printf("Enter choice: ");

        scanf("%d", &choice);

        switch(choice) {

            case 1:
                checkDirectories();
                break;

            case 2:
                showArchiveInfo();
                break;

            case 3:
                runTests();
                break;

            case 4:
                return;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 4);
}

void writeLog(const char *message) {

    FILE *logFile;
    time_t now;
    char *dateTime;

    logFile = fopen("log.txt", "a");

    if(logFile == NULL) {
        printf("Error opening log file!\n");
        return;
    }

    now = time(NULL);
    dateTime = ctime(&now);

    fprintf(logFile, "[%s] %s\n", dateTime, message);

    fclose(logFile);
}

void checkDirectories() {

    if(system("test -d input") == 0)
        printf("Input directory exists.\n");
    else
        printf("Input directory NOT found!\n");

    if(system("test -d output") == 0)
        printf("Output directory exists.\n");
    else
        printf("Output directory NOT found!\n");
}

void showArchiveInfo() {

    printf("\nArchive Information:\n");

    if(system("ls -lh output/managed_archive.tar.gz") == 0) {
        printf("Archive displayed successfully.\n");
    } else {
        printf("Archive file not found!\n");
    }
}

void runTests() {

    printf("\nRunning tests...\n");

    if(system("test -d input") == 0)
        printf("TEST 1 PASSED: Input folder exists.\n");
    else
        printf("TEST 1 FAILED\n");

    if(system("test -d output") == 0)
        printf("TEST 2 PASSED: Output folder exists.\n");
    else
        printf("TEST 2 FAILED\n");

    printf("Testing completed.\n");
}