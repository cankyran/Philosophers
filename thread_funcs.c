/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_funcs.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mucankir <mucankir@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/02 06:51:25 by mucankir          #+#    #+#             */
/*   Updated: 2025/08/06 05:41:10 by mucankir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"
#include <stdlib.h>
#include <stdio.h>

// void	init_mutexes(t_data *data)
// {
//     int i;

//     pthread_mutex_init(&data->print_lock, NULL);        	// Initialize print lock mutex
//     pthread_mutex_init(&data->done_mutex, NULL);        	// Initialize done mutex

//     i = 0; 
//     while (i < data->args.number_of_philosophers)       	// Initialize each fork mutex 
//         pthread_mutex_init(&data->forks[i++], NULL);
// 	pthread_mutex_init(&data->philos[i].meal_lock, NULL); 	// Initialize meal lock mutex for each philosopher
// }


void init_mutexes(t_data *data)
{
    int ret;
	int i;

	// Initialize the mutexes for print lock, done mutex, and stop lock
    ret = pthread_mutex_init(&data->print_lock, NULL);
    if (ret) 
	{
		printf("Error: print_lock init failed (%d)\n", ret);
		free_everything(data);
		exit(EXIT_FAILURE);
	}

    ret = pthread_mutex_init(&data->stop_lock, NULL); 			 // done_mutex değil stop_lock
    if (ret)
	{
		printf("Error: stop_lock init failed (%d)\n", ret);
		free_everything(data);
		exit(EXIT_FAILURE);
	}

    // her filozof için meal_lock init
    i = 0;
	while (i < data->args.number_of_philosophers)
    {
        ret = pthread_mutex_init(&data->philos[i].meal_lock, NULL);
        if (ret)
		{
			printf("Error: meal_lock[%d] init failed (%d)\n", i, ret);
			free_everything(data);
			exit(EXIT_FAILURE);
		}
        i++;
    }

    // her çatal için fork mutex init
    i = 0;
	while (i < data->args.number_of_philosophers)
    {
        ret = pthread_mutex_init(&data->forks[i], NULL);
        if (ret)
		{
			printf("Error: fork[%d] init failed (%d)\n", i, ret);
			free_everything(data);
			exit(EXIT_FAILURE);
		}
        i++;
    }
}


// void wait_for_threads(t_data *data)
// {
// 	int i;

// 	i = 0;
// 	while (i < data->args.number_of_philosophers)        			// Wait for each philosopher thread to finish
// 	{
// 		if (pthread_join(data->threads[i], NULL) != 0)   			// Join each thread
// 		{
// 			printf("Thread %d could not be joined\n", i + 1);		// If thread join fails, print an error message
// 			free_everything(data);                          		// Free all allocated resources
// 			exit(EXIT_FAILURE);                             		// Exit the program with failure status
// 		}
// 		i++;
// 	}
// 	if (pthread_join(data->monitor_thread, NULL) != 0)    			// Wait for the monitor thread to finish
// 	{                                                      
// 		printf("Monitor thread could not be joined\n");     		// If thread join fails, print an error message
// 		free_everything(data);                              		// Free all allocated resources
// 		exit(EXIT_FAILURE);                                 		// Exit the program with failure status
// 	}
// }


void wait_for_threads(t_data *data)
{
    int ret;
	int i;

	i = 0; 
    while (i < data->args.number_of_philosophers)
    {
        ret = pthread_join(data->threads[i], NULL);
        if (ret)
		{
			printf("Error: pthread_join philo[%d] failed (%d)\n", i, ret);
			free_everything(data);
			exit(EXIT_FAILURE);
		}
        i++;
    }
    ret = pthread_join(data->monitor_thread, NULL);
    if (ret)
	{
		printf("Error: pthread_join monitor failed (%d)\n", ret);
		free_everything(data);
		exit(EXIT_FAILURE);
	}
}



// void	create_threads(t_data *data)
// {
//     int i;
    
//     i = 0;
//     while (i < data->args.number_of_philosophers)						
//     {
//         if (pthread_create(&data->threads[i], NULL, philosopher_routine, &data->philos[i]) != 0)  // Create a thread for each philosopher.
//         {																						  //For each philosopher, pass the philosopher's data to the thread routine
// 	        printf("Thread %d başlatılamadı\n", i + 1);		 									  // If thread creation fails, print an error message								
//             free_everything(data); 
//         	exit(EXIT_FAILURE);
//         }
//         i++;
//     }

// 	if (pthread_create(&data->monitor_thread, NULL, monitor_routine, data) != 0) 				 // Create the monitor thread to check for death/eating conditions
// 	{																						  	 // If thread creation fails, print an error message
// 		printf("Monitor thread could not be created\n");                                   		 // If thread creation fails, print an error message
// 		free_everything(data);
// 		exit(EXIT_FAILURE);
// 	}
// }


void create_threads(t_data *data)
{
    int ret;
	int i;
	
	i = 0; 
    while (i < data->args.number_of_philosophers)
    {
        ret = pthread_create(&data->threads[i], NULL, philosopher_routine, &data->philos[i]);
        if (ret)
		{
			printf("Error: pthread_create philo[%d] failed (%d)\n", i, ret);
			free_everything(data);
			exit(EXIT_FAILURE);
		}
		i++;
    }

    ret = pthread_create(&data->monitor_thread, NULL, monitor_routine, data);
    if (ret)
    {
		printf("Error: pthread_create monitor failed (%d)\n", ret);
		free_everything(data);
		exit(EXIT_FAILURE);
	}
}
