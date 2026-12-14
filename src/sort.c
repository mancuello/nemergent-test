#include "test.h"
#include <stdlib.h>

static int	ft_comp(const void *a, const void *b)
{
	int	x = *(const int *)a;
	int	y = *(const int *)b;

	if (x > y)
		return (1);
	if (x < y)
		return (-1);
	return (0);
}

void	sort_list(t_list *list)
{
	if (list->size > 1)
		qsort(list->value, list->size, sizeof(int), ft_comp);
	return ;
}