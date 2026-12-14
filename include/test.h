#ifndef TEST_H
# define TEST_H
# include <stddef.h>

typedef struct s_list
{
	int		*value;
	size_t	size;
}	t_list;

typedef struct s_args
{
	int		threads;
	int		qty_numbers;
}	t_args;



#endif