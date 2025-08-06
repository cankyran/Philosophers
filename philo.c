/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mucankir <mucankir@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 03:54:41 by mucankir          #+#    #+#             */
/*   Updated: 2025/08/06 05:41:13 by mucankir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"
#include <stdlib.h>

int main(int ac, char **av)
{
    t_data	data;                       // 1. Create a data structure to hold all the information
    
    if (!check_arguments(ac, av))  	    // 2. Check the arguments passed from the command line	
		return (EXIT_FAILURE);

    set_args(&data.args, ac, av);       // 3. Set the arguments
    philo_alloc(&data);                 // 4. Allocate memory for philosophers, threads, and forks
    init_mutexes(&data);                // 5. Initialize mutexes
    data.start_time = get_time_ms();    // 6. Set the start time for the simulation
    data.stop = 0;                      // Initialize the stop flag to 0
    data.done_eating = 0;

    set_philosophers(&data);            // 7. Set up the philosophers with their IDs, forks, and arguments
    create_threads(&data);              // 8. Create and start the threads for each philosopher and the monitor thread

	wait_for_threads(&data);            // 9. Wait for all threads to finish


	free_everything(&data);             // 10. Free all allocated resources

    return (EXIT_SUCCESS); 
}




