#include <stdio.h>
#include <string.h>

enum Direction
{
    RIGHT = 1,
    LEFT = -1
};

int rotate(int start_position, int movement, enum Direction direction, int *rotations)
{
    int full_rotations = movement / 100;
    int movement_remaining = movement % 100;
    *rotations += full_rotations;

    int end_position = start_position + movement_remaining * direction;
    end_position = (end_position + 100) % 100;

    if (start_position != 0
        && ((direction == RIGHT && end_position < start_position)
            || (direction == LEFT && end_position > start_position)
            || end_position == 0))
    {
        (*rotations)++;
    }
    return end_position;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        return -1;
    }

    FILE *infile = NULL;
    infile = fopen(argv[1], "r");
    char line[10];
    int current_position = 50, password_counter = 0;
    while (fgets(line, sizeof(line), infile))
    {
        // printf("\nline is %s", line);
        enum Direction dir = line[0] == 'R' ? RIGHT : LEFT;
        int movement = 0;
        int length = 1;
        char buffer[10];
        char cur_value = line[length];
        while (!(cur_value == '\n' || cur_value == EOF || cur_value == '\0'))
        {
            buffer[length - 1] = cur_value;
            length++;
            cur_value = line[length];
        }
        length -= 1;
        for (int i = 0; i < length; i++)
        {
            int modifier = 1;
            for (int j = i + 1; j < length; j++)
            {
                modifier *= 10;
            }
            movement += (buffer[i] - 48) * modifier;
        }
        current_position = rotate(current_position, movement, dir, &password_counter);
    }
    fclose(infile);
    printf("\npassword is: %d\n", password_counter); // 5772
    return 0;
}
