#include "test.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

static void	*routine(void *args)
{
	t_worker *w = (t_worker *)args;
	for (int i = 0; i < w->qty_numbers; i++)
	{
		int n = rand();
		if (rand() % 2)
			n = -n;
		if (n < 0)
			list_add(w->neg_list, w->neg_lock, n);
		else
			list_add(w->pos_list, w->pos_lock, n);
	}
	return (NULL);
}

static int	init_threads(t_worker *worker, t_args *args)
{
	for (int i = 0; i < args->threads; i++)
	{
		if (pthread_create(&worker[i].id, NULL, routine, (void *)&worker[i]) != 0)
		{
			fprintf(stderr, "Error: pthread create failed.\n");
			return (0);
		}
	}
	return (1);
}

void	run_program(t_args *args)
{
	t_list			pos_list = {NULL, 0};
	t_list			neg_list = {NULL, 0};
	pthread_mutex_t	pos_lock;
	pthread_mutex_t neg_lock;
	t_worker		*worker;

	worker = malloc(sizeof(t_worker) * args->threads);
	if (!worker)
	{
		fprintf(stderr, "Error: memory allocaction failed.\n");
		return ;
	}
	for (int i = 0; i < args->threads; i++)
	{
		worker[i].neg_list = &neg_list;
		worker[i].pos_list = &pos_list;
		worker[i].neg_lock = &neg_lock;
		worker[i].pos_lock = &pos_lock;
		worker[i].qty_numbers = args->qty_numbers;
	}
	pthread_mutex_init(&pos_lock, NULL);
	pthread_mutex_init(&neg_lock, NULL);
	if (!init_threads(worker, args))
	{
		pthread_mutex_destroy(&pos_lock);
		pthread_mutex_destroy(&neg_lock);
		free(worker); //podria liberarse la lista inicializada y algun hilo que se haya creado
		return ;
	}
	for (int i = 0; i < args->threads; i++)
	{
		pthread_join(worker[i].id, NULL);
	}
	pthread_mutex_destroy(&pos_lock);
	pthread_mutex_destroy(&neg_lock);
	free(worker);
	sort_list(&pos_list);
	sort_list(&neg_list);
	print_list(&pos_list, 1);
	print_list(&neg_list, 0);
	free(pos_list.value);
	free(neg_list.value);
	return ;
}
