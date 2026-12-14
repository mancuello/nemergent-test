#include "test.h"
#include <stdio.h>

int	main(int argc, char **argv)
{
	(void)argv;
	if (argc != 3)
		return (printf("Error"), 0);
	printf("working");
	return (0);
}