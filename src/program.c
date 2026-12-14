#include "test.h"
#include <pthread.h>

void	run_program(t_args *args)
{
	t_list			pos_list = {NULL, 0};
	t_list			neg_list = {NULL, 0};
	pthread_mutex_t	pos_lock;
	pthread_mutex_t neg_lock;
	t_worker		*worker;

	if (malloc(sizeof(t_worker) * args->threads) != 0)
	{
		return (printf("Error en malloc\n"), 0);
	}
	for (int i = 0; i < args->threads; i++)
	{
		worker[i].neg_list = &neg_list;
		worker[i].pos_list = &pos_list;
		worker[i].neg_lock = &neg_lock;
		worker[i].pos_lock = &pos_lock;
	}
	pthread_mutex_init(&pos_lock, NULL);
	phtread_mutex_init(&neg_lock, NULL);
	init_threads(worker, args);
	for (int i = 0; i < args->threads; i++)
	{
		pthread_join(worker[i].id, NULL);
	}
	pthread_mutex_destroy(&pos_lock);
	pthread_mutex_destroy(&neg_lock);
	free(worker);
	print_list(&pos_list);
	print_list(&neg_list);
	free(pos_list.value);
	free(neg_list.size);
	return ;
}
