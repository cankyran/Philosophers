/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mucankir <mucankir@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 09:16:01 by mucankir          #+#    #+#             */
/*   Updated: 2025/08/06 05:55:27 by mucankir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"
#include <sys/time.h>
#include <stdio.h>
#include <stdlib.h>

int ft_atoi(const char *str) 
{
    int i = 0;
    int sign = 1;
    int result = 0;

    while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))		
        i++;
    if (str[i] == '-' || str[i] == '+')							
    {
        if (str[i] == '-')
            sign = -1;
        i++;
    }
    while (str[i] >= '0' && str[i] <= '9')		
    {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return (result * sign);
}



int	ft_is_digit(char *s) 													  									
{
	int i = 0;
	if (!s || s[0] == '-')
		return (0);
	if (s[0] == '+')
		i++;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}


int	check_arguments(int ac, char **av)
{
    int i;

	if (ac != 5 && ac != 6)														// Check if the number of arguments is either 5 or 6					
	{
		printf("Error: Argument count must be 4 or 5.\n");
		return (0);
	}

    i = 1;
	while (i < ac)
	{
		if (!ft_is_digit(av[i]))											     // Check if each argument is a positive number
		{
			printf("Error: All arguments must be positive number.\n");
			return (0);
		}
		if (ft_atoi(av[i]) <= 0)											     // Check if each argument is greater than 0
		{
			printf("Error: All arguments must be greater than 0.\n");
			return (0);
		}
        i++;
	}
	return (1);
}

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	free_everything(t_data *data)
{
	if (data->forks)											   // If the forks array is allocated, free each mutex in the forks array
	{
		int i;
		i = 0; 
		while (i < data->args.number_of_philosophers)
			pthread_mutex_destroy(&data->forks[i++]);			   // Destroy each mutex in the forks array
		free(data->forks);
	}

	if (data->philos)
	{
		int i;
		i = 0;
		while (i < data->args.number_of_philosophers)
		{
			pthread_mutex_destroy(&data->philos[i].meal_lock);
			i++;
		}
		free(data->philos);
	}

	if (data->threads)											   // If the threads array is allocated, free it
		free(data->threads);

	pthread_mutex_destroy(&data->print_lock);					   // Destroy the print lock mutex
	pthread_mutex_destroy(&data->stop_lock);					   // Destroy the stop mutex
	
}
