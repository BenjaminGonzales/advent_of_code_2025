#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static int total_ranges = 0;
static int buff[100];

typedef struct id
{
    long long as_number;
    int *num_at;
    int length;
} id_t;

typedef struct range
{
    long long start;
    long long end;
} range_t;

long long long_from_nums(const int* nums, const size_t length)
{
    long long solution = 0;
    for (int i = 0; i < length; i++)
    {
        solution = solution * 10 + *nums;
        nums++;
    }
    return solution;
}

long long arrayify(id_t *id)
{
    int temp = 0;
    id->length = 0;
    long long orig_num = id->as_number;
    while (orig_num > 0)
    {
        id->num_at[id->length++] = (int) (orig_num % 10);
        orig_num /= 10;
    }
    for (int i = 0; i < id->length / 2; i++)
    {
        temp = id->num_at[id->length - 1 - i];
        id->num_at[id->length - 1 - i] = id->num_at[i];
        id->num_at[i] = temp;
    }
    return long_from_nums(id->num_at, id->length);
}

long long validate_id_dupe(id_t *id)
{
    long long id_val = 0;
    if (id->length % 2 == 0)
    {
        const int middle = id->length / 2;
        bool id_valid = false;
        for (int i = 0; i < middle; i++)
        {
            if(id->num_at[i] != id->num_at[middle + i])
            {
                id_valid = true;
            }
        }
        if (!id_valid)
        {
            id_val = id->as_number;
        }
    }
    return id_val;
}

long long validate_id_any(id_t *id)
{
    if (!id) return 0;
    for (int i = 1; i < id->length / 2; i++)
    {
        // [0,i), [i, i + i)
    }
}

long long process_range(const range_t *range)
{
    // printf("\ntesting range (%lld - %lld)\n", range->start.as_number, range->end.as_number);
    long long total = 0;

    id_t id = {range->start, buff, 0};
    long long test = 0;

    while(arrayify(&id) <= range->end)
    {
        total += validate_id_dupe(&id);
        id.as_number++;
    }
    return total;
}

void process_input(const char *filepath, range_t *ranges)
{
    FILE *infile = NULL;
    infile = fopen(filepath, "r");
    bool start = true;
    int start_length = 0;
    int end_length   = 0;

    int curr_char = 0;
    int ranges_index = 0;
    while ((curr_char = fgetc(infile)) != EOF)
    {
        if (curr_char == '-')
        {
            start = false;
        }
        else if (curr_char == ',' || curr_char == '\n')
        {
            range_t *range = &ranges[ranges_index++];
            range->start = long_from_nums(buff, start_length);
            range->end   = long_from_nums(buff + start_length, end_length);
            start = true;
            start_length = 0;
            end_length   = 0;
            total_ranges++;
        }
        else if (curr_char >= '0' && curr_char <= '9')
        {
            buff[start_length + end_length] = curr_char - '0';
            if (start) start_length++; else end_length++;
        }
    }
    fclose(infile);
}

int main(int argc, const char *argv[])
{
    if (argc != 2)
    {
        printf("usage: day_2 input.txt\n");
    }
    range_t ranges[100];

    process_input(argv[1], ranges);

    long long total = 0;
    for (int i = 0; i < total_ranges; i++)
    {
        total += process_range(&ranges[i]);
    }
    printf("total: %lld\n", total);
    return 0;
}