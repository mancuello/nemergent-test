#include "test.h"
void	print_list(t_list *list)
{
	for(int i = 0; i < list->size; i++)
	{
		printf("pos_list[%d]: %d", i, list->value);
	}
}


void	list_add(t_list *list, pthread_mutex_t *mutex, int n)
{
	pthread_mutex_lock(mutex);
	int	*tmp = realloc(list->value, sizeof(int) * list->size + 1);
	list->value = tmp; //liberar previa list?
	list->value[list->size] = n;
	list->size++;
	pthread_mutex_unlock(mutex);
}