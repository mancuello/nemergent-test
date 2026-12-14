#ifndef TEST_H
# define TEST_H
# include <stddef.h>
# include <pthread.h>
# define MAX_THREADS 1000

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

typedef struct s_worker
{
	pthread_t		id;
	t_list			*pos_list;
	t_list			*neg_list;
	pthread_mutex_t	*pos_lock;
	pthread_mutex_t	*neg_lock;
	int				qty_numbers;
}	t_worker;

void	list_add(t_list *list, pthread_mutex_t *lock, int n);
void	run_program(t_args *args);
void	print_list(t_list *list, int i);
void	sort_list(t_list *list);



#endif