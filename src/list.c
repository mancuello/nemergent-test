#include "test.h"
#include <stdio.h>
#include <stdlib.h>

void	print_list(t_list *list, int positive)
{
	char *msg = "neg_list";
	if (positive)
	{
		msg = "pos_list";
	}
	for(int i = 0; i < (int)list->size; i++)
	{
		printf("%s[%d]: %d\n", msg, i, list->value[i]);
	}
}


void	list_add(t_list *list, pthread_mutex_t *mutex, int n)
{
	pthread_mutex_lock(mutex);
	int	*tmp = realloc(list->value, sizeof(int) * (list->size + 1));
	list->value = tmp; //liberar previa list?
	list->value[list->size] = n;
	list->size++;
	pthread_mutex_unlock(mutex);
}