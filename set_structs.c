/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_structs.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mucankir <mucankir@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 04:02:14 by mucankir          #+#    #+#             */
/*   Updated: 2025/08/06 05:41:10 by mucankir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>


void set_args(t_args *args, int ac, char **av)
{
	args->number_of_philosophers = ft_atoi(av[1]);					  // Set the number of philosophers from the command line argument
	args->time_to_die = ft_atoi(av[2]);							  // Set the time to die from the command line argument
	args->time_to_eat = ft_atoi(av[3]);							  // Set the time to eat from the command line argument
	args->time_to_sleep = ft_atoi(av[4]);							  // Set the time to sleep from the command line argument

	if (ac == 6)												  // If there is a sixth argument, it indicates the number of times each philosopher must eat
	{
		args->must_eat_count = ft_atoi(av[5]);			    		  // Set the must eat count from the command line argument
		args->must_eat_enabled = 1;								  // Enable the must eat feature
	}
	else
		args->must_eat_enabled = 0;								  // If there is no sixth argument, disable the must eat feature
}



void	philo_alloc(t_data *data)
{
	int	n = data->args.number_of_philosophers;				

	data->philos = malloc(sizeof(t_philo) * n);					   // Allocate memory for the philosophers array based on the number of philosophers
	data->threads = malloc(sizeof(pthread_t) * n);				   // Allocate memory for the threads array based on the number of philosophers	
	data->forks = malloc(sizeof(pthread_mutex_t) * n);			   // Allocate memory for the forks array based on the number of philosophers
	if (!data->philos || !data->threads || !data->forks)	       // Check if any of the memory allocations failed
	{
		printf("Allocation failed in philo_alloc function.\n");       
		free_everything(data);									   // Free allocated memory before exiting
		exit(EXIT_FAILURE);
	}
}

void set_philosophers(t_data *data)								   // Set up the philosophers with their IDs, forks, and arguments
{
	int i;
	int nop = data->args.number_of_philosophers;
	
	i = 0; 
	while (i < nop) 								      	
	{
		data->philos[i].id = i + 1; 								// Set the philosopher ID (1-indexed)
		data->philos[i].args = &data->args;							// Set the arguments pointer for each philosopher
		data->philos[i].data = data;  								// Set the data pointer for each philosopher
		data->philos[i].left_fork = &data->forks[i];				// Set the left fork mutex for each philosopher.Because each philosopher will use the fork at their index as the left fork.
		data->philos[i].right_fork = &data->forks[(i + 1) % nop];	// Set the right fork mutex for each philosopher.The right fork is the next fork in the array, wrapping around to the first fork if necessary.
		data->philos[i].last_meal_time = get_time_ms();				// Initialize the last meal time to the current time. This is important to track when the philosopher last ate.
		data->philos[i].eat_count = 0;								// Initialize the eat count to 0. Because each philosopher starts with no meals eaten.
		i++;
	}
}

