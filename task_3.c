#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct StaffMember {
    int uniqueID;
    char personName[60];
    char post[60];
    double annualSalary;
};

void showAllStaff(struct StaffMember personnel[], int count) {
    printf("\n--- Current Staff Roster ---\n");
    printf("%-5s %-20s %-20s %-15s\n", "ID", "Name", "Designation", "Salary");
    printf("------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-20s %-20s %-15.2f\n",
               personnel[i].uniqueID, personnel[i].personName,
               personnel[i].post, personnel[i].annualSalary);
    }
    printf("------------------------------------------------------------------\n");
}

void identifyTopEarner(struct StaffMember personnel[], int count) {
    if (count == 0) {
        printf("No staff records available.\n");
        return;
    }

    int highestPaidIndex = 0;
    for (int i = 1; i < count; i++) {
        if (personnel[i].annualSalary > personnel[highestPaidIndex].annualSalary) {
            highestPaidIndex = i;
        }
    }

    printf("\n--- Highest Earning Staff Member ---\n");
    printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
           personnel[highestPaidIndex].uniqueID, personnel[highestPaidIndex].personName,
           personnel[highestPaidIndex].post, personnel[highestPaidIndex].annualSalary);
}

void locateStaff(struct StaffMember personnel[], int count) {
    int searchOption;
    printf("\n--- Search Staff Records ---\n");
    printf("1. Search by Staff ID\n");
    printf("2. Search by Staff Name\n");
    printf("Enter your choice: ");
    scanf("%d", &searchOption);

    if (searchOption == 1) {
        int targetID;
        printf("Enter Staff ID to search: ");
        scanf("%d", &targetID);
        for (int i = 0; i < count; i++) {
            if (personnel[i].uniqueID == targetID) {
                printf("Staff member found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       personnel[i].uniqueID, personnel[i].personName,
                       personnel[i].post, personnel[i].annualSalary);
                return;
            }
        }
        printf("Staff member with ID %d not found.\n", targetID);
    } else if (searchOption == 2) {
        char targetName[60];
        printf("Enter Staff Name to search: ");
        scanf("%s", targetName);
        for (int i = 0; i < count; i++) {
            if (strcmp(personnel[i].personName, targetName) == 0) {
                printf("Staff member found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       personnel[i].uniqueID, personnel[i].personName,
                       personnel[i].post, personnel[i].annualSalary);
                return;
            }
        }
        printf("Staff member with name '%s' not found.\n", targetName);
    } else {
        printf("Invalid search option.\n");
    }
}

void awardIncentive(struct StaffMember **personnelPtr, int count, double minimumSalaryThreshold, double incentivePercentage) {
    printf("\n--- Applying Performance Incentives ---\n");
    for (int i = 0; i < count; i++) {
        if ((*personnelPtr)[i].annualSalary < minimumSalaryThreshold) {
            (*personnelPtr)[i].annualSalary *= (1 + incentivePercentage);
        }
    }
    printf("Incentives applied to eligible staff members.\n");
}


int main() {
    int staffCount;
    printf("Enter the number of staff members to record: ");
    scanf("%d", &staffCount);

    struct StaffMember *companyPersonnel = (struct StaffMember *) malloc(staffCount * sizeof(struct StaffMember));
    if (companyPersonnel == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    for (int i = 0; i < staffCount; i++) {
        printf("\nEnter details for staff member %d:\n", i + 1);
        companyPersonnel[i].uniqueID = i + 1;
        printf("Name: ");
        scanf("%s", companyPersonnel[i].personName);
        printf("Designation: ");
        scanf("%s", companyPersonnel[i].post);
        printf("Salary: ");
        scanf("%lf", &companyPersonnel[i].annualSalary);
    }

    showAllStaff(companyPersonnel, staffCount);
    identifyTopEarner(companyPersonnel, staffCount);
    locateStaff(companyPersonnel, staffCount);
    
    awardIncentive(&companyPersonnel, staffCount, 50000.0, 0.15);
    showAllStaff(companyPersonnel, staffCount);

    free(companyPersonnel);
    return 0;
}
