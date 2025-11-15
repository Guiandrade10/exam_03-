#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#define BUFFER_SIZE 200

// ------------------------------------------------------------
// Searches for the first occurrence of the character 'c' in the string 's'.
// Returns a pointer to its position or NULL if not found.
// ------------------------------------------------------------
char *ft_strchr(char *s, int c)
{
    int i = 0;
    while (s[i] != '\0' && s[i] != c)
        i++;
    if (s[i] == c)
        return s + i;
    else
        return NULL;
}

// ------------------------------------------------------------
// Copies 'n' bytes from 'src' to 'dest'.
// Does not handle overlaps (use ft_memmove for that).
// ------------------------------------------------------------
void *ft_memcpy(void *dest, const void *src, size_t n)
{
    size_t i = 0;
    while (i < n)
    {
        ((char*)dest)[i] = ((char*)src)[i];
        i++;
    }
    return dest;
}

// ------------------------------------------------------------
// Returns the length of a string (excluding the '\0').
// ------------------------------------------------------------
size_t ft_strlen(char *s)
{
    size_t ret = 0;
    while (s[ret])
    {
        ret++;
    }
    return (ret);
}

// ------------------------------------------------------------
// Appends 'size2' bytes from s2 to the end of *s1.
// If *s1 is NULL, simply duplicates s2.
// Frees *s1 and updates its value with the new string.
// Returns 1 if successful, 0 if a malloc error occurs.
// ------------------------------------------------------------
int str_append_mem(char **s1, char *s2, size_t size2)
{
    size_t size1;
    if (*s1 == NULL)
        size1 = 0;
    else
        size1 = ft_strlen(*s1);

    char *tmp = malloc(size2 + size1 + 1);
    if (!tmp)
        return 0;

    // Copies the previous content (if it existed)
    if (*s1)
        ft_memcpy(tmp, *s1, size1);

    // Adds the new content at the end
    ft_memcpy(tmp + size1, s2, size2);

    tmp[size1 + size2] = 0; // null terminator

    free(*s1);
    *s1 = tmp;
    return 1;
}

// ------------------------------------------------------------
// Same as str_append_mem, but appends the entire string s2
// (uses ft_strlen to compute its length).
// ------------------------------------------------------------
int str_append_str(char **s1, char *s2)
{
    return str_append_mem(s1, s2, ft_strlen(s2));
}

// ------------------------------------------------------------
// Copies 'n' bytes from 'src' to 'dest', handling overlap.
// If the regions overlap, performs a safe copy.
// ------------------------------------------------------------
void *ft_memmove(void *dest, const void *src, size_t n)
{
    unsigned char *d = dest;
    const unsigned char *s = src;

    if (d == s || n == 0)
        return dest;

    if (d < s) // Copy forward
    {
        size_t i = 0;
        while (i < n)
        {
            d[i] = s[i];
            i++;
        }
    }
    else // Copy backward if there is overlap
    {
        size_t i = n;
        while (i > 0)
        {
            d[i - 1] = s[i - 1];
            i--;
        }
    }
    return dest;
}

// ------------------------------------------------------------
// Reads the next full line from the file descriptor 'fd'.
// Maintains a static buffer 'chunk' between calls
// to store what remains after the newline.
// ------------------------------------------------------------
char *get_next_line(int fd)
{
    static char chunk[BUFFER_SIZE + 1] = ""; // Persistent storage
    char *ret = NULL; // Resulting string to return

    // If the buffer is empty, read from the file
    if (chunk[0] == '\0')
    {
        int read_ret = read(fd, chunk, BUFFER_SIZE);
        if (read_ret <= 0)
            return NULL; // EOF o error
        chunk[read_ret] = '\0';
    }

    // Search for a newline in the current buffer
    char *tmp = ft_strchr(chunk, '\n');

    // Mientras no haya salto de línea, seguimos leyendo
    while (!tmp)
    {
        if (!str_append_str(&ret, chunk)) // Añadimos lo leído a 'ret'
            return NULL;

        int read_ret = read(fd, chunk, BUFFER_SIZE);
        if (read_ret <= 0)
        {
            // Si no hay más datos, devolvemos lo que tengamos (última línea)
            if (ret && *ret)
                return ret;
            free(ret);
            return NULL;
        }

        chunk[read_ret] = '\0';
        tmp = ft_strchr(chunk, '\n'); // Buscamos otra vez salto de línea
    }

    // Copiamos desde chunk hasta '\n' (incluido) en ret
    if (!str_append_mem(&ret, chunk, tmp - chunk + 1))
    {
        free(ret);
        return NULL;
    }

    // Movemos el resto del chunk (lo que queda después del '\n') al principio
    ft_memmove(chunk, tmp + 1, ft_strlen(tmp + 1) + 1);

    return ret;
}

// ------------------------------------------------------------
// Programa principal: abre un archivo, lee línea por línea
// con get_next_line y muestra cada una con su número.
// ------------------------------------------------------------

int main(void)
{
    int fd = open("subject.txt", O_RDONLY);
    char *line;

    while ((line = get_next_line(fd)))
    {
        printf("%s", line);
        free(line);
    }

    close(fd);
    return 0;
}