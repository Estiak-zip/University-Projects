/*
    F: Main menu, main() function and loadData()
    E: Structure, Global Variables and addItem()
    S: viewItems() and searchItem()
    H: updateStatus() and saveData()
*/
#include <stdio.h>
#include <string.h>

//E: Structure and Global Variables //
struct Item
{
    int id;
    char name[30];
    char type[10];
    char location[30];
    char status[15];
};

struct Item items[50];
int count = 0;

void loadData();
void saveData();
void addItem();
void viewItems();
void searchItem();
void updateStatus();


// F: Load saved items from file //
void loadData()
{
    FILE *fp;
    fp = fopen("items.txt", "r");
    if (fp == NULL)
    {
        return;
    }
    while (count < 50 &&
           fscanf(fp, "%d %s %s %s %s",
                  &items[count].id,
                  items[count].name,
                  items[count].type,
                  items[count].location,
                  items[count].status) == 5)
    {
        count++;
    }
    fclose(fp);
}
// E: Add a new & lost or found item //
void addItem()
{
    int choice;

    if (count >= 50)
    {
        printf("\nItem storage is full!\n");
        return;
    }

    printf("\nEnter item name: ");
    scanf("%s", items[count].name);

    printf("Enter location: ");
    scanf("%s", items[count].location);

    printf("1. Lost\n");
    printf("2. Found\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        strcpy(items[count].type, "Lost");
        strcpy(items[count].status, "Lost");
    }
    else if (choice == 2)
    {
        strcpy(items[count].type, "Found");
        strcpy(items[count].status, "Found");
    }
    else
    {
        printf("\nInvalid choice!\n");
        return;
    }

    items[count].id = count + 1;
    count++;

    saveData();

    printf("\nItem added successfully!\n");
}
//S: Show all items //
void viewItems()
{
    int i;

    if (count == 0)
    {
        printf("\nNo items available.\n");
    }
    else
    {
        printf("\nID\tName\tType\tLocation\tStatus\n");

        for (i = 0; i < count; i++)
        {
            printf("%d\t%s\t%s\t%s\t\t%s\n",
                   items[i].id,
                   items[i].name,
                   items[i].type,
                   items[i].location,
                   items[i].status);
        }
    }
}
//S: Search an item by ID //
void searchItem()
{
    int id;
    int i;
    int found = 0;

    printf("\nEnter item ID: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (items[i].id == id)
        {
            printf("\nItem found!\n");
            printf("Name: %s\n", items[i].name);
            printf("Type: %s\n", items[i].type);
            printf("Location: %s\n", items[i].location);
            printf("Status: %s\n", items[i].status);

            found = 1;
        }
    }

    if (found == 0)
    {
        printf("\nItem not found.\n");
    }
}
//H: Update item status //
void updateStatus()
{
    int id;
    int choice;
    int i;
    int found = 0;

    printf("\nEnter item ID: ");
    scanf("%d", &id);

    for (i = 0; i < count; i++)
    {
        if (items[i].id == id)
        {
            printf("1. Lost\n");
            printf("2. Found\n");
            printf("3. Claimed\n");
            printf("Enter new status: ");
            scanf("%d", &choice);

            if (choice == 1)
            {
                strcpy(items[i].status, "Lost");
            }
            else if (choice == 2)
            {
                strcpy(items[i].status, "Found");
            }
            else if (choice == 3)
            {
                strcpy(items[i].status, "Claimed");
            }
            else
            {
                printf("\nInvalid choice!\n");
                return;
            }
            saveData();
            printf("\nStatus updated!\n");
            found = 1;
        }
    }
    if (found == 0)
    {
        printf("\nItem not found.\n");
    }
}
//H: Save items //
void saveData()
{
    FILE *fp;
    int i;
    fp = fopen("items.txt", "w");

    if (fp == NULL)
    {
        printf("\nError saving data!\n");
        return;
    }
    for (i = 0; i < count; i++)
    {
        fprintf(fp, "%d %s %s %s %s\n",
                items[i].id,
                items[i].name,
                items[i].type,
                items[i].location,
                items[i].status);
    }
    fclose(fp);
}
//F: Main menu and program control //

int main()
{
    int choice;

    loadData();

    do
    {
        printf("\n===== CAMPUS LOST AND FOUND =====\n");
        printf("1. Add Item\n");
        printf("2. View Items\n");
        printf("3. Search Item\n");
        printf("4. Update Status\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addItem();
                break;

            case 2:
                viewItems();
                break;

            case 3:
                searchItem();
                break;

            case 4:
                updateStatus();
                break;

            case 5:
                printf("\nThank you!\n");
                break;

            default:
                printf("\nInvalid choice.\n");
        }

    } while (choice != 5);
    return 0;
}
