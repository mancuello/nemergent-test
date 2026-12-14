#include "test.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>

static int	parse_args(char *argv, int *n)
{
	char	*end;
	long	val;

	if (argv == NULL || *argv == '\0')
		return (0);
	errno = 0;
	val = strtol(argv, &end, 10);
	if (end == argv || *end != '\0')
		return (0);
	if (errno == ERANGE || val < INT_MIN || val > INT_MAX)
			return (0);
	*n = (int)val;
	return (1);
}

static int init_args(char **argv, t_args *args)
{
	if(!parse_args(argv[1], &args->threads) || args->threads <= 0 || args->threads > MAX_THREADS)
	{
		fprintf(stderr, "Error: threads must be between 1 and %d", MAX_THREADS);
		return (0);
	};
	if(!parse_args(argv[2], &args->qty_numbers) || args->qty_numbers <= 0)
	{
		fprintf(stderr, "Error: quantity numbers must be a number mayor than 0");
		return (0);
	};
	return (1);
}

int	main(int argc, char **argv)
{
	t_args	args;
	if (argc != 3)
	{
		fprintf(stderr, "Uso: program <threads> <numbers_per_thread>\n");
		return (1);
	}
	if (!init_args(argv, &args))
		return (1);
	srand(time(NULL));
	run_program(&args);
	return (0);
}

//no olvidar manejo de error y validacion de argumentos, error de atoi