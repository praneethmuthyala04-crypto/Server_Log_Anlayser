
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 5000

// Structure to store server log details
struct Log
{
    char ip[50];
    char date[30];
    char time[20];
    char page[200];
    int status;
    int hour;
};

// Structure to count IP addresses and pages
struct Count
{
    char name[200];
    int count;
};

// Structure to count errors
struct ErrorCount
{
    char ip[50];
    int error404;
    int error500;
};

struct Log logs[MAX];
int n = 0;

// Function to read log file
void loadLogs()
{
    FILE *fp;
    char line[500];
    char timestamp[40];
    char method[20], protocol[40];
    char *p, *end;

    fp = fopen("server.log", "r");

    if (fp == NULL)
    {
        printf("\nError: server.log file not found!\n");
        printf("Place server.log in the same folder as main.c\n");
        return;
    }

    n = 0;

    while (fgets(line, sizeof(line), fp) != NULL && n < MAX)
    {

        if (sscanf(line, "%49s %39s \"%19s %199s %39[^\"]\" %d",
                   logs[n].ip,
                   timestamp,
                   method,
                   logs[n].page,
                   protocol,
                   &logs[n].status) == 6)
        {

            // Remove opening bracket
            if (timestamp[0] == '[')
            {
                memmove(timestamp, timestamp + 1,
                        strlen(timestamp));
            }

            // Separate date and time
            p = strchr(timestamp, ':');

            if (p == NULL)
                continue;

            *p = '\0';

            strcpy(logs[n].date, timestamp);

            strcpy(logs[n].time, p + 1);

            // Remove closing bracket
            end = strchr(logs[n].time, ']');

            if (end != NULL)
                *end = '\0';

            // Extract hour
            logs[n].hour = atoi(logs[n].time);

            n++;
        }
    }

    fclose(fp);

    printf("\nLogs loaded successfully!");
    printf("\nTotal records: %d\n", n);
}

// Function to display all logs
void displayLogs(FILE *out)
{

    if (out == stdout)
        printf("\033[1;36m");

    fprintf(out, "\nIP ADDRESS       DATE          TIME       PAGE                 STATUS\n");
    fprintf(out, "--------------------------------------------------------------------------\n");

    if (out == stdout)
        printf("\033[0m");

    for (int i = 0; i < n; i++)
    {

        if (out == stdout)
        {
            if (logs[i].status == 200)
                printf("\033[1;32m");
            else if (logs[i].status == 404)
                printf("\033[1;33m");
            else if (logs[i].status == 500)
                printf("\033[1;31m");
        }

        fprintf(out, "%-16s %-12s %-10s %-20s %d\n",
                logs[i].ip,
                logs[i].date,
                logs[i].time,
                logs[i].page,
                logs[i].status);

        if (out == stdout)
            printf("\033[0m");
    }
}

// Function to count status codes
void statusCount(FILE *out)
{

    int status[1000] = {0};

    fprintf(out, "\nSTATUS CODE REPORT\n");
    fprintf(out, "------------------\n");

    for (int i = 0; i < n; i++)
    {

        if (logs[i].status >= 0 &&
            logs[i].status < 1000)
        {

            status[logs[i].status]++;
        }
    }

    for (int i = 0; i < 1000; i++)
    {

        if (status[i] > 0)
        {
            fprintf(out, "Status %d : %d requests\n",
                    i, status[i]);
        }
    }
}

// Function to find top 10 IP addresses and pages
void topTen(FILE *out, int type)
{

    static struct Count arr[MAX];

    int size = 0;
    int found;

    for (int i = 0; i < n; i++)
    {

        char *value;

        if (type == 1)
            value = logs[i].ip;
        else
            value = logs[i].page;

        found = 0;

        for (int j = 0; j < size; j++)
        {

            if (strcmp(arr[j].name, value) == 0)
            {
                arr[j].count++;
                found = 1;
                break;
            }
        }

        if (!found && size < MAX)
        {

            strcpy(arr[size].name, value);
            arr[size].count = 1;
            size++;
        }
    }

    // Sort using bubble sort
    for (int i = 0; i < size - 1; i++)
    {

        for (int j = 0; j < size - i - 1; j++)
        {

            if (arr[j].count < arr[j + 1].count)
            {

                struct Count temp = arr[j];

                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    if (type == 1)
        fprintf(out, "\nTOP 10 IP ADDRESSES\n");
    else
        fprintf(out, "\nTOP 10 REQUESTED PAGES\n");

    fprintf(out, "--------------------\n");

    for (int i = 0; i < size && i < 10; i++)
    {

        fprintf(out, "%-25s : %d requests\n",
                arr[i].name, arr[i].count);
    }
}

// Function to filter logs by date
void filterDate()
{

    char date[30];
    int found = 0;

    printf("\nEnter date (DD/Mon/YYYY): ");
    scanf("%29s", date);

    printf("\nFILTERED LOGS BY DATE\n");

    for (int i = 0; i < n; i++)
    {

        if (strcmp(logs[i].date, date) == 0)
        {

            printf("%s %s %s %d\n",
                   logs[i].ip,
                   logs[i].time,
                   logs[i].page,
                   logs[i].status);

            found = 1;
        }
    }

    if (!found)
        printf("No records found!\n");
}

// Function to filter logs by status
void filterStatus()
{

    int code;
    int found = 0;

    printf("\nEnter status code: ");
    scanf("%d", &code);

    printf("\nFILTERED LOGS BY STATUS\n");

    for (int i = 0; i < n; i++)
    {

        if (logs[i].status == code)
        {

            printf("%s %s %s %d\n",
                   logs[i].ip,
                   logs[i].time,
                   logs[i].page,
                   logs[i].status);

            found = 1;
        }
    }

    if (!found)
        printf("No records found!\n");
}

// Function to find busiest hour
void busiestHour(FILE *out)
{

    int hours[24] = {0};

    for (int i = 0; i < n; i++)
    {

        if (logs[i].hour >= 0 &&
            logs[i].hour < 24)
        {

            hours[logs[i].hour]++;
        }
    }

    int max = 0;
    int busy = 0;

    for (int i = 0; i < 24; i++)
    {

        if (hours[i] > max)
        {
            max = hours[i];
            busy = i;
        }
    }

    fprintf(out, "\nBUSIEST HOUR\n");

    if (max == 0)
    {
        fprintf(out, "No valid hour data found.\n");
    }
    else
    {
        fprintf(out, "Hour: %02d:00 - %02d:00\n",
                busy, busy + 1);

        fprintf(out, "Total requests: %d\n", max);
    }
}

// Function to detect IP addresses causing errors
void errorIPs(FILE *out)
{

    static struct ErrorCount arr[MAX];

    int size = 0;

    for (int i = 0; i < n; i++)
    {

        if (logs[i].status == 404 ||
            logs[i].status == 500)
        {

            int found = 0;

            for (int j = 0; j < size; j++)
            {

                if (strcmp(arr[j].ip, logs[i].ip) == 0)
                {

                    if (logs[i].status == 404)
                        arr[j].error404++;

                    if (logs[i].status == 500)
                        arr[j].error500++;

                    found = 1;
                    break;
                }
            }

            if (!found && size < MAX)
            {

                strcpy(arr[size].ip, logs[i].ip);

                arr[size].error404 =
                    (logs[i].status == 404) ? 1 : 0;

                arr[size].error500 =
                    (logs[i].status == 500) ? 1 : 0;

                size++;
            }
        }
    }

    fprintf(out, "\nIP ADDRESSES WITH REPEATED ERRORS\n");
    fprintf(out, "---------------------------------\n");

    int found = 0;

    for (int i = 0; i < size; i++)
    {

        if (arr[i].error404 >= 3 ||
            arr[i].error500 >= 3)
        {

            if (out == stdout)
                printf("\033[1;31m");

            fprintf(out,
                    "WARNING: %s | 404 Errors: %d | 500 Errors: %d\n",
                    arr[i].ip,
                    arr[i].error404,
                    arr[i].error500);

            if (out == stdout)
                printf("\033[0m");

            found = 1;
        }
    }

    if (!found)
        fprintf(out, "No IP has 3 or more errors of one type.\n");
}

// Function to generate report
void generateReport()
{

    FILE *fp;

    fp = fopen("report.txt", "w");

    if (fp == NULL)
    {
        printf("\nUnable to create report file!\n");
        return;
    }

    fprintf(fp, "========== SERVER LOG ANALYSER REPORT ==========\n");

    fprintf(fp, "\nTotal log records: %d\n", n);

    displayLogs(fp);

    statusCount(fp);

    topTen(fp, 1);

    topTen(fp, 2);

    busiestHour(fp);

    errorIPs(fp);

    fprintf(fp, "\n========== END OF REPORT ==========\n");

    fclose(fp);

    printf("\nReport generated successfully!");
    printf("\nSaved as report.txt\n");
}

// Main function
int main()
{

    int choice;

    loadLogs();

    if (n == 0)
    {
        printf("\nNo valid log records loaded.\n");
        printf("Please check your server.log file.\n");
    }

    do
    {

        printf("\n\n");

        printf("\033[1;36m");
        printf("====================================\n");
        printf("        SERVER LOG ANALYSER         \n");
        printf("====================================\n");
        printf("\033[0m");

        printf("\033[1;32m");

        printf("1. Display All Logs\n");
        printf("2. Count Status Codes\n");
        printf("3. Top 10 IP Addresses\n");
        printf("4. Top 10 Requested Pages\n");
        printf("5. Filter Logs by Date\n");
        printf("6. Filter Logs by Status\n");
        printf("7. Find Busiest Hour\n");
        printf("8. Detect Error IP Addresses\n");
        printf("9. Generate Report\n");
        printf("10. Reload Log File\n");
        printf("0. Exit\n");

        printf("\033[0m");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {

            printf("Invalid input!\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;

            continue;
        }

        switch (choice)
        {

        case 1:
            displayLogs(stdout);
            break;

        case 2:
            statusCount(stdout);
            break;

        case 3:
            topTen(stdout, 1);
            break;

        case 4:
            topTen(stdout, 2);
            break;

        case 5:
            filterDate();
            break;

        case 6:
            filterStatus();
            break;

        case 7:
            busiestHour(stdout);
            break;

        case 8:
            errorIPs(stdout);
            break;

        case 9:
            generateReport();
            break;

        case 10:
            loadLogs();
            break;

        case 0:
            printf("\nThank you for using Server Log Analyser!\n");
            break;

        default:
            printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}

