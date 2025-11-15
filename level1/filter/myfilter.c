#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>


#define SIZE_BUFFER (10000 +1)

int ft_strncmp(char *s1, char *s2, int n)
{
    int i = 0;
    while(s1[i] == s2[i] && i < n)
        i++;
    if(i == n)
        return 1;
    else
        return 0;
}

int main(int argc, char** argv)
{
    if(argc != 2 || argv[1][0] == '\0')
        return 1;

    char *buff = (char*)malloc(SIZE_BUFFER);
    if(buff == NULL)
    {
        fprintf(stderr, "Error: ");
        perror("");
        return 1;
    }

    char *search_str = argv[1];
    char current_char;
    ssize_t bytes_read;
    int buff_idx = 0;
    int search_len = strlen(search_str);

    while(bytes_read = read(STDIN_FILENO, &current_char, 1))
    {
        if(buff_idx >= SIZE_BUFFER - 1)
            break;
        buff[buff_idx] = current_char;
        buff_idx++;
    }
    if(bytes_read < 0)
    {
        fprintf(stderr, "Error: ");
        perror("");
        return 1;
    }
    buff[buff_idx] = '\0';

    int process_idx = 0;
    while(buff[process_idx])
    {
        if(process_idx + search_len <= buff_idx && ft_strncmp(&buff[process_idx], search_str, search_len) == 1)
        {
            int y = search_len;
            while(y > 0)
            {
                write(1, "*", 1);
                y--;
            }
            process_idx += search_len;    
        }
            write(1, &buff[process_idx], 1);
            process_idx++;
    }
    free(buff);
    return(0);
}