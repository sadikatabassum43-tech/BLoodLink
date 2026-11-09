#include <stdio.h>

#include <string.h>

#include <stdlib.h>

struct Donor

{

    int id;

    char name[50];

    int age;

    char bloodGroup[5];

    char phone[20];

    char address[100];

};

void registerDonor()

{

    struct Donor d;

    FILE *fp;

    printf("\n===== DONOR REGISTRATION =====\n");

    printf("Enter Donor ID: ");

    scanf("%d", &d.id);

    getchar();

    printf("Enter Full Name: ");

    fgets(d.name, sizeof(d.name), stdin);

    d.name[strcspn(d.name, "\n")] = '\0';

    printf("Enter Age: ");

    scanf("%d", &d.age);

    getchar();

    printf("Enter Blood Group: ");

    fgets(d.bloodGroup, sizeof(d.bloodGroup), stdin);

    d.bloodGroup[strcspn(d.bloodGroup, "\n")] = '\0';

    printf("Enter Phone Number: ");

    fgets(d.phone, sizeof(d.phone), stdin);

    d.phone[strcspn(d.phone, "\n")] = '\0';

    printf("Enter Address: ");

    fgets(d.address, sizeof(d.address), stdin);

    d.address[strcspn(d.address, "\n")] = '\0';

    fp = fopen("data/donors.txt", "a");

    if (fp == NULL)

    {

        printf("Error opening donor file!\n");

        return;

    }

    fprintf(fp, "%d|%s|%d|%s|%s|%s\n",

            d.id, d.name, d.age,

            d.bloodGroup, d.phone, d.address);

    fclose(fp);

    printf("\nDonor Registered Successfully!\n");

}

void viewAllDonors()

{

    FILE *fp;

    char line[300];

    fp = fopen("data/donors.txt", "r");

    if (fp == NULL)

    {

        printf("\nNo donor records found!\n");

        return;

    }

    printf("\n========== ALL DONORS ==========\n");

    while (fgets(line, sizeof(line), fp) != NULL)

    {

        printf("%s", line);

    }

    fclose(fp);

    printf("\n================================\n");

}

void searchDonor()

{

    FILE *fp;

    char line[300];

    int searchID;

    int found = 0;

    int id;

    printf("\n===== SEARCH DONOR =====\n");

    printf("Enter Donor ID: ");

    scanf("%d", &searchID);

    fp = fopen("data/donors.txt", "r");

    if (fp == NULL)

    {

        printf("Error opening donor file!\n");

        return;

    }

    while (fgets(line, sizeof(line), fp) != NULL)

    {

        sscanf(line, "%d", &id);

        if (id == searchID)

        {

            printf("\nDonor Found!\n");

            printf("%s", line);

            found = 1;

            break;

        }

    }

    if (found == 0)

    {

        printf("\nDonor Not Found!\n");

    }

    fclose(fp);

}

void updateDonor()

{

    FILE *fp, *temp;

    char line[300];

    int searchID, id;

    int age, found = 0;

    char name[50];

    char bloodGroup[5];

    char phone[20];

    char address[100];

    char oldName[50];

    char oldBloodGroup[5];

    char oldPhone[20];

    char oldAddress[100];

    int oldAge;

    printf("\n===== UPDATE DONOR =====\n");

    printf("Enter Donor ID to Update: ");

    scanf("%d", &searchID);

    getchar();

    fp = fopen("data/donors.txt", "r");

    if (fp == NULL)

    {

        printf("Error opening donor file!\n");

        return;

    }

    temp = fopen("data/temp.txt", "w");

    if (temp == NULL)

    {

        printf("Error creating temporary file!\n");

        fclose(fp);

        return;

    }

    while (fgets(line, sizeof(line), fp) != NULL)

    {

        if (sscanf(line, "%d|%49[^|]|%d|%4[^|]|%19[^|]|%99[^\n]",

           &id, oldName, &oldAge,

           oldBloodGroup, oldPhone, oldAddress) == 6

           && id == searchID)

        {

            found = 1;

            printf("\nDonor Found! Enter New Information.\n");

            printf("Enter New Name: ");

            fgets(name, sizeof(name), stdin);

            name[strcspn(name, "\n")] = '\0';

            printf("Enter New Age: ");

            scanf("%d", &age);

            getchar();

            printf("Enter New Blood Group: ");

            fgets(bloodGroup, sizeof(bloodGroup), stdin);

            bloodGroup[strcspn(bloodGroup, "\n")] = '\0';

            printf("Enter New Phone: ");

            fgets(phone, sizeof(phone), stdin);

            phone[strcspn(phone, "\n")] = '\0';

            printf("Enter New Address: ");

            fgets(address, sizeof(address), stdin);

            address[strcspn(address, "\n")] = '\0';

            fprintf(temp, "%d|%s|%d|%s|%s|%s\n",

                    id, name, age,

                    bloodGroup, phone, address);

        }

        else

        {

            fputs(line, temp);

        }

    }

    fclose(fp);

    fclose(temp);

    if (found)

    {

        if (rename("data/temp.txt", "data/donors.txt") == 0)

        {

            printf("\nDonor Information Updated Successfully!\n");

        }

        else

        {

            printf("\nError updating donor file!\n");

        }

    }

    else

    {

        remove("data/temp.txt");

        printf("\nDonor Not Found!\n");

    }

}

void deleteDonor()

{

    FILE *fp, *temp;

    char line[300];

    int searchID, id;

    int found = 0;

    printf("\n===== DELETE DONOR =====\n");

    printf("Enter Donor ID to Delete: ");

    scanf("%d", &searchID);

    fp = fopen("data/donors.txt", "r");

    if (fp == NULL)

    {

        printf("Error opening donor file!\n");

        return;

    }

    temp = fopen("data/temp.txt", "w");

    if (temp == NULL)

    {

        printf("Error creating temporary file!\n");

        fclose(fp);

        return;

    }

    while (fgets(line, sizeof(line), fp) != NULL)

    {

        sscanf(line, "%d", &id);

        if (id == searchID)

        {

            found = 1;

        }

        else

        {

            fputs(line, temp);

        }

    }

    fclose(fp);

    fclose(temp);

    if (found == 1)

    {

        if (rename("data/temp.txt", "data/donors.txt") == 0)

        {

            printf("\nDonor Deleted Successfully!\n");

        }

        else

        {

            printf("\nError deleting donor!\n");

        }

    }

    else

    {

        remove("data/temp.txt");

        printf("\nDonor Not Found!\n");

    }

}

void bloodStockManagement()

{

    FILE *fp, *temp;

    char line[100];

    char bloodGroup[5];

    char oldGroup[5];

    int choice, units, oldUnits;

    int found = 0;

    printf("\n===== BLOOD STOCK MANAGEMENT =====\n");

    printf("1. View Blood Stock\n");

    printf("2. Add Blood Stock\n");

    printf("Enter your choice: ");

    scanf("%d", &choice);

    if (choice == 1)

    {

        fp = fopen("data/stock.txt", "r");

        if (fp == NULL)

        {

            printf("Error opening stock file!\n");

            return;

        }

        printf("\n===== AVAILABLE BLOOD STOCK =====\n");

        while (fgets(line, sizeof(line), fp) != NULL)

        {

            printf("%s", line);

        }

        fclose(fp);

    }

    else if (choice == 2)

    {

        getchar();

        printf("Enter Blood Group: ");

        fgets(bloodGroup, sizeof(bloodGroup), stdin);

        bloodGroup[strcspn(bloodGroup, "\n")] = '\0';

        printf("Enter Units to Add: ");

        scanf("%d", &units);

        if (units <= 0)

        {

            printf("Invalid unit amount!\n");

            return;

        }

        fp = fopen("data/stock.txt", "r");

        if (fp == NULL)

        {

            printf("Error opening stock file!\n");

            return;

        }

        temp = fopen("data/temp.txt", "w");

        if (temp == NULL)

        {

            printf("Error creating temporary file!\n");

            fclose(fp);

            return;

        }

        while (fgets(line, sizeof(line), fp) != NULL)

        {

            if (sscanf(line, "%4[^|]|%d", oldGroup, &oldUnits) == 2

                && strcmp(oldGroup, bloodGroup) == 0)

            {

                oldUnits = oldUnits + units;

                fprintf(temp, "%s|%d\n", oldGroup, oldUnits);

                found = 1;

            }

            else

            {

                fputs(line, temp);

            }

        }

        fclose(fp);

        fclose(temp);

        if (found == 1)

        {

            rename("data/temp.txt", "data/stock.txt");

            printf("\nBlood Stock Updated Successfully!\n");

        }

        else

        {

            remove("data/temp.txt");

            printf("\nBlood Group Not Found!\n");

        }

    }

    else

    {

        printf("Invalid choice!\n");

    }

}

void bloodRequestManagement()

{

    FILE *fp;

    char name[50];

    char bloodGroup[5];

    char phone[20];

    char address[100];

    char line[300];

    int units;

    int choice;

    printf("\n===== BLOOD REQUEST MANAGEMENT =====\n");

    printf("1. Add Blood Request\n");

    printf("2. View All Requests\n");

    printf("Enter your choice: ");

    scanf("%d", &choice);

    getchar();

    if (choice == 1)

    {

        printf("\nEnter Patient Name: ");

        fgets(name, sizeof(name), stdin);

        name[strcspn(name, "\n")] = '\0';

        printf("Enter Blood Group: ");

        fgets(bloodGroup, sizeof(bloodGroup), stdin);

        bloodGroup[strcspn(bloodGroup, "\n")] = '\0';

        printf("Enter Required Units: ");

        scanf("%d", &units);

        getchar();

        if (units <= 0)

        {

            printf("Invalid unit amount!\n");

            return;

        }

        printf("Enter Phone Number: ");

        fgets(phone, sizeof(phone), stdin);

        phone[strcspn(phone, "\n")] = '\0';

        printf("Enter Address: ");

        fgets(address, sizeof(address), stdin);

        address[strcspn(address, "\n")] = '\0';

        fp = fopen("data/requests.txt", "a");

        if (fp == NULL)

        {

            printf("Error opening request file!\n");

            return;

        }

        fprintf(fp, "%s|%s|%d|%s|%s\n",

                name, bloodGroup, units, phone, address);

        fclose(fp);

        printf("\nBlood Request Added Successfully!\n");

    }

    else if (choice == 2)

    {

        fp = fopen("data/requests.txt", "r");

        if (fp == NULL)

        {

            printf("No requests found!\n");

            return;

        }

        printf("\n===== ALL BLOOD REQUESTS =====\n");

        while (fgets(line, sizeof(line), fp) != NULL)

        {

            printf("%s", line);

        }

        fclose(fp);

    }

    else

    {

        printf("Invalid choice!\n");

    }

}

void donationHistory()

{

    FILE *fp;

    char name[50];

    char bloodGroup[5];

    char line[300];

    int donorID, units;

    int choice;

    printf("\n===== DONATION HISTORY =====\n");

    printf("1. Add Donation Record\n");

    printf("2. View Donation History\n");

    printf("Enter your choice: ");

    scanf("%d", &choice);

    getchar();

    if (choice == 1)

    {

        printf("\nEnter Donor ID: ");

        scanf("%d", &donorID);

        getchar();

        printf("Enter Donor Name: ");

        fgets(name, sizeof(name), stdin);

        name[strcspn(name, "\n")] = '\0';

        printf("Enter Blood Group: ");

        fgets(bloodGroup, sizeof(bloodGroup), stdin);

        bloodGroup[strcspn(bloodGroup, "\n")] = '\0';

        printf("Enter Donated Units: ");

        scanf("%d", &units);

        if (units <= 0)

        {

            printf("Invalid unit amount!\n");

            return;

        }

        fp = fopen("data/history.txt", "a");

        if (fp == NULL)

        {

            printf("Error opening history file!\n");

            return;

        }

        fprintf(fp, "%d|%s|%s|%d\n",

                donorID, name, bloodGroup, units);

        fclose(fp);

        printf("\nDonation Record Added Successfully!\n");

    }

    else if (choice == 2)

    {

        fp = fopen("data/history.txt", "r");

        if (fp == NULL)

        {

            printf("No donation history found!\n");

            return;

        }

        printf("\n===== ALL DONATION RECORDS =====\n");

        while (fgets(line, sizeof(line), fp) != NULL)

        {

            printf("%s", line);

        }

        fclose(fp);

    }

    else

    {

        printf("Invalid choice!\n");

    }

}

void backupData()

{

    int result;

    printf("\n===== DATA BACKUP =====\n");

    result = system("cp data/*.txt backup/");

    if (result == 0)

    {

        printf("\nData Backup Successful!\n");

    }

    else

    {

        printf("\nBackup Failed!\n");

    }

}

int main()
{
    int choice;

    while (1)
    {
        printf("\n================================\n");
        printf("       WELCOME TO BLOODLINK\n");
        printf("   Blood Bank Management System\n");
        printf("================================\n");

        printf("\n1. Donor Registration");
        printf("\n2. View All Donors");
        printf("\n3. Search Donor");
        printf("\n4. Update Donor");
        printf("\n5. Delete Donor");
        printf("\n6. Blood Stock Management");
        printf("\n7. Blood Request Management");
        printf("\n8. Donation History");
        printf("\n9. Data Backup");
        printf("\n10. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");

            while (getchar() != '\n')
            {
               
            }

            continue;
        }

        switch (choice)
        {
            case 1:
                registerDonor();
                break;

            case 2:
                viewAllDonors();
                break;

            case 3:
                searchDonor();
                break;

            case 4:
                updateDonor();
                break;

            case 5:
                deleteDonor();
                break;

            case 6:
                bloodStockManagement();
                break;

            case 7:
                bloodRequestManagement();
                break;

            case 8:
                donationHistory();
                break;

            case 9:
                backupData();
                break;

            case 10:
                printf("\nThank you for using BloodLink!\n");
                return 0;

            default:
                printf("\nInvalid Choice! Please try again.\n");
        }
    }

    return 0;
}
