#include <stdio.h>
#include <string.h>

#define SIZE 10

int table[SIZE];

int find_key(int key)
{
    for (int i = 0; i < SIZE; i++)
    {
        int index = (key % SIZE + i) % SIZE;

        if (table[index] == -1)
            return -1;

        if (table[index] == key)
            return index;
    }

    return -1;
}

void insert_key(int key)
{
    int first_deleted = -1;

    for (int i = 0; i < SIZE; i++)
    {
        int index = (key % SIZE + i) % SIZE;

        if (table[index] == key)
            return;

        if (table[index] == -2 && first_deleted == -1)
            first_deleted = index;

        if (table[index] == -1)
        {
            if (first_deleted != -1)
                table[first_deleted] = key;
            else
                table[index] = key;

            return;
        }
    }

    if (first_deleted != -1)
        table[first_deleted] = key;
}

void delete_key(int key)
{
    int index = find_key(key);

    if (index != -1)
        table[index] = -2;
}

int main(void)
{
    int q, key;
    char command[16];

    for (int i = 0; i < SIZE; i++)
        table[i] = -1;

    scanf("%d", &q);

    for (int i = 0; i < q; i++)
    {
        scanf("%15s %d", command, &key);

        if (strcmp(command, "insert") == 0)
            insert_key(key);

        else if (strcmp(command, "delete") == 0)
            delete_key(key);

        else if (strcmp(command, "find") == 0)
            printf("%s\n",
                   find_key(key) != -1
                   ? "FOUND" : "NOT_FOUND");
    }

    return 0;
}