#include "test.h"

void	list_add(t_list *list, pthread_mutex_t *mutex, int n)
{
	pthread_mutex_lock(mutex);
	int	*tmp = realloc(list->value, sizeof(int) * list->size + 1);
	list->value = tmp; //liberar previa list?
	list->value[list->size] = n;
	list->size++;
	pthread_mutex_unlock(mutex);
}