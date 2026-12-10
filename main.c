#include "get_next_line.h"
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main()
{
	int fd = open("text.txt", O_RDWR);
	char *str;
	while ((str = get_next_line(fd)))
	{
		printf("|%s|\n", str);
	}
	close(fd);
	return 0;
}