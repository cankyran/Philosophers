/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philosophers.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mucankir <mucankir@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 03:56:32 by mucankir          #+#    #+#             */
/*   Updated: 2025/08/06 06:14:16 by mucankir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILOSOPHERS_H
#define PHILOSOPHERS_H

#include <pthread.h>										// Include pthread library for multithreading

typedef struct s_data t_data;								// Forward declaration of t_philo structure

typedef struct s_args  // Structure to hold the arguments for the simulation
{
	int number_of_philosophers;								// Number of philosophers
	int time_to_die;										// Time in milliseconds before a philosopher dies if they don't eat
	int time_to_eat;										// Time in milliseconds it takes for a philosopher to eat
	int time_to_sleep;										// Time in milliseconds a philosopher sleeps after eating
	int must_eat_count;										// Number of times a philosopher must eat before the simulation ends
	int must_eat_enabled;									// Flag to indicate if the must_eat_count is enabled
}	t_args;

typedef struct s_philo  // Structure representing a philosopher
{
	int				id;										// Philosopher ID
	t_args			*args;									// Pointer to the arguments structure
	t_data			*data;									// Pointer to the data structure containing all philosophers and mutexes
	pthread_mutex_t	*left_fork;								// Pointer to the left fork mutex
	pthread_mutex_t	*right_fork;							// Pointer to the right fork mutex
	long			last_meal_time;							// Timestamp of the last meal
	int				eat_count;								// Count of meals eaten by the philosopher
	pthread_mutex_t meal_lock;								// Mutex to protect the last meal time and eat count
}	t_philo;

typedef struct s_data   // Structure to hold the simulation data
{
	t_args			args;									// Arguments for the simulation
	t_philo			*philos;								// Array of philosophers
	pthread_t		*threads;								// Array of threads for philosophers
	pthread_mutex_t	*forks;									// Array of mutexes for forks
	pthread_mutex_t	print_lock;								// Mutex for managing print statements
	pthread_mutex_t	done_mutex;								// Mutex for managing the done_eating flag
	int				done_eating; 							// Flag to indicate if all philosophers have eaten enough
	long			start_time;   							// Start time for the simulation
	pthread_t		monitor_thread;							// Thread for monitoring the philosophers
	int             stop;	 								// Flag to stop the simulation
	pthread_mutex_t	stop_lock;								// Mutex for managing the stop flag
}	t_data;

int		check_arguments(int ac, char **av);					// Check if the arguments are valid
void 	set_args(t_args *args, int ac, char **av);			// Set the arguments from command line input
void	philo_alloc(t_data *data);							// Allocate memory for philosophers, threads, and forks
void	init_mutexes(t_data *data);							// Initialize mutexes for print lock, done mutex, and forks
void	set_philosophers(t_data *data);						// Set up the philosophers with their IDs, forks, and arguments
void	create_threads(t_data *data);						// Create and start the threads for each philosopher

void	*philosopher_routine(void *arg);				    // Routine for each philosopher thread
void	*monitor_routine(void *arg);						// Monitor routine to check for death/eating conditions
void 	wait_for_threads(t_data *data);  						// Wait for all philosopher threads to finish

void	free_everything(t_data *data);						// Free allocated memory for philosophers, threads, and forks
long	get_time_ms(void);	                                // Get the current time in milliseconds since epoch

int     ft_atoi(const char *str);							// Convert a string to an integer	
int     ft_is_digit(char *s);								// Check if a string contains only digits
void    set_stop(t_data *data);								// Set the stop flag to 1 to stop the simulation
int     get_stop_flag(t_data *data);						// Get the current value of the stop flag

#endif

