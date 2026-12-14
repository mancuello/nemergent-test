#include "test.h"
#include <stdio.h>
#include <stdlib.h>

static void init_args(char **argv, t_args *args)
{
	args->threads = atoi(argv[1]);
	args->qty_numbers = atoi(argv[2]);
	return ;
}

int	main(int argc, char **argv)
{
	t_args	args;
	if (argc != 3)
	{
		fprintf(stderr, "Uso: program <threads> <numbers_per_thread>\n");
		return (0);
	}
	init_args(argv, &args);
	srand(time(NULL));
	run_program(&args);
	return (0);
}

//no olvidar manejo de error y validacion de argumentos, error de atoi