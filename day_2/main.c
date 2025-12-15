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

bool same(const int *a, const int *b, const int length)
{
    for (int i = 0; i < length; i++)
        if (a[i] != b[i])
            return false;
    return true;
}

bool validate_id_any(id_t *id)
{
    if (!id) return true;

    bool is_valid = true;
    for (int divs = 2; divs <= id->length; divs++)
    {
        if (id->length % divs != 0) continue;

        is_valid = false;
        const int div_length = id->length / divs;
        for (int comps = 1; comps < divs; comps++)
        {
            const int *to_comp = id->num_at + (comps * div_length);
            if (!same(id->num_at, to_comp, div_length))
            {
                is_valid = true;
            }
        }

        if (!is_valid) break;
    }
    return is_valid;
}

long long process_range(const range_t *range)
{
    printf("\ntesting range (%lld - %lld)\n", range->start, range->end);
    long long total = 0;
    long long total_any = 0;

    id_t id = {range->start, buff, 0};
    long long test = 0;

    while(arrayify(&id) <= range->end)
    {
        total += validate_id_dupe(&id);
        if (!validate_id_any(&id))
        {
            total_any += id.as_number;
            printf("    id %lld is invalid!\n", id.as_number);
        }
        id.as_number++;
    }
    return total_any;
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
    while ((curr_char = fgetc(infile)))
    {
        if (curr_char == '-')
        {
            start = false;
        }
        else if (curr_char == ',' || curr_char == '\n' || curr_char == EOF)
        {
            range_t *range = &ranges[ranges_index++];
            range->start = long_from_nums(buff, start_length);
            range->end   = long_from_nums(buff + start_length, end_length);
            start = true;
            start_length = 0;
            end_length   = 0;
            total_ranges++;
            if (curr_char == EOF)
            {
                break;
            }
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

    id_t test_id = {12341234, buff, 8};
    arrayify(&test_id);
    bool test = validate_id_any(&test_id);
    printf("%lld result: %d\n\n", test_id.as_number, test);

    process_input(argv[1], ranges);

    long long total = 0;
    for (int i = 0; i < total_ranges; i++)
    {
        total += process_range(&ranges[i]);
    }
    printf("total: %lld\n", total);
    return 0;
}