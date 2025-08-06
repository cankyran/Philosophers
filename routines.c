/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mucankir <mucankir@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/03 09:21:48 by mucankir          #+#    #+#             */
/*   Updated: 2025/08/06 07:57:28 by mucankir         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philosophers.h"
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>


void set_stop(t_data *data) {
    pthread_mutex_lock(&data->stop_lock);
    data->stop = 1;
    pthread_mutex_unlock(&data->stop_lock);
}


int get_stop_flag(t_data *data) 
{
    int val;
    pthread_mutex_lock(&data->stop_lock);
    val = data->stop;
    pthread_mutex_unlock(&data->stop_lock);
    return val;
}


void	*philosopher_routine(void *arg)
{
	t_philo	*philo = (t_philo *)arg;
	t_args	*args = philo->args;

	if (args->number_of_philosophers == 1)			// Eğer sadece 1 filozof varsa
	{
		// Tek bir çatalı al
		pthread_mutex_lock(philo->left_fork);
		if (!get_stop_flag(philo->data))            // Eğer simülasyon durmamışsa       
		{
			pthread_mutex_lock(&philo->data->print_lock);
			printf("%ld %d has taken a fork\n", get_time_ms() - philo->data->start_time, philo->id);
		    pthread_mutex_unlock(&philo->data->print_lock);
		}

		pthread_mutex_unlock(philo->left_fork);  // Çatalı bırak
		


		// Ölüm süresince bekle ve “died” mesajı bas

		while (!get_stop_flag(philo->data))
		{
			usleep(args->time_to_die * 1000);
		}	

		return (NULL);
	}

	while (!get_stop_flag(philo->data))  // Monitor döngüsü, stop flag'i kontrol eder 			
	{
		// 1. DÜŞÜNÜYOR
		pthread_mutex_lock(&philo->data->print_lock);
		
		if (!get_stop_flag(philo->data))  // Eğer simülasyon durmamışsa
		{
			printf("%ld %d is thinking\n",
			       get_time_ms() - philo->data->start_time,
			       philo->id);
		}
		pthread_mutex_unlock(&philo->data->print_lock);

		if (get_stop_flag(philo->data))  // Eğer simülasyon durduysa, döngüden çık
			break;

		// 2. ÇATAL ALMA (tek/çift ayrımıyla)
		if (philo->id % 2 == 1)
		{
			// Tek sayılı önce sağ çatal
			pthread_mutex_lock(philo->right_fork);
			if (!get_stop_flag(philo->data))  // Eğer simülasyon durmamışsa
			{
				pthread_mutex_lock(&philo->data->print_lock);
			    printf("%ld %d has taken a fork\n", get_time_ms() - philo->data->start_time, philo->id);
			    pthread_mutex_unlock(&philo->data->print_lock);
			}
			if (get_stop_flag(philo->data))  // Eğer simülasyon durduysa, döngüden çık
			{
				pthread_mutex_unlock(philo->right_fork);
				break;
			}

			pthread_mutex_lock(philo->left_fork);
			if (!get_stop_flag(philo->data))  // Eğer simülasyon durmamışsa
			{
				pthread_mutex_lock(&philo->data->print_lock);
			    printf("%ld %d has taken a fork\n", get_time_ms() - philo->data->start_time, philo->id);
				pthread_mutex_unlock(&philo->data->print_lock);
			}
		}
		else
		{
			// Çift sayılı önce sol çatal
			pthread_mutex_lock(philo->left_fork);
			if (!get_stop_flag(philo->data))  // Eğer simülasyon durmamışsa
			{
				pthread_mutex_lock(&philo->data->print_lock);
				printf("%ld %d has taken a fork\n", get_time_ms() - philo->data->start_time, philo->id);
				pthread_mutex_unlock(&philo->data->print_lock);
			}

			if (get_stop_flag(philo->data))  // Eğer simülasyon durduysa, döngüden çık
			{
				pthread_mutex_unlock(philo->left_fork);
				break;
			}

			pthread_mutex_lock(philo->right_fork);

			if (!get_stop_flag(philo->data))  // Eğer simülasyon durmamışsa
			{
				pthread_mutex_lock(&philo->data->print_lock);
				printf("%ld %d has taken a fork\n",
				       get_time_ms() - philo->data->start_time,
				       philo->id);
				pthread_mutex_unlock(&philo->data->print_lock);
			}
		}

		if (get_stop_flag(philo->data))  // Eğer simülasyon durduysa, döngüden çık
		{
			pthread_mutex_unlock(philo->right_fork);
			pthread_mutex_unlock(philo->left_fork);
			break;
		}


		// 4. YEMEK YİYOR
		pthread_mutex_lock(&philo->data->print_lock);
		if (!get_stop_flag(philo->data))  // Eğer simülasyon durmamışsa
		{
			printf("%ld %d is eating\n", get_time_ms() - philo->data->start_time, philo->id);
		}
		pthread_mutex_unlock(&philo->data->print_lock);

		pthread_mutex_lock(&philo->meal_lock);
		philo->last_meal_time = get_time_ms();
		philo->eat_count++;
		pthread_mutex_unlock(&philo->meal_lock);

		usleep(args->time_to_eat * 1000);  // Yeme süresi


		// 5. ÇATAL BIRAK
		pthread_mutex_unlock(philo->right_fork);
		pthread_mutex_unlock(philo->left_fork);

		if (get_stop_flag(philo->data))  // Eğer simülasyon durduysa, döngüden çık
			break;


		// 6. UYUYOR
		pthread_mutex_lock(&philo->data->print_lock);
		if (!get_stop_flag(philo->data))  // Eğer simülasyon durmamışsa
		{
			printf("%ld %d is sleeping\n", get_time_ms() - philo->data->start_time, philo->id);
		}
		pthread_mutex_unlock(&philo->data->print_lock);
		usleep(args->time_to_sleep * 1000);
	}
	return (NULL);
}



void	*monitor_routine(void *arg)
{
	t_data	*data = (t_data *)arg;
	int		i;
	long	now;

	while (!get_stop_flag(data))  // Monitor döngüsü, stop flag'i kontrol eder
	{
		i = 0;
		while (i < data->args.number_of_philosophers)
		{

			// Her filozofun son yemek zamanını kontrol et
			pthread_mutex_lock(&data->philos[i].meal_lock);		
			long last = data->philos[i].last_meal_time;
			pthread_mutex_unlock(&data->philos[i].meal_lock);

			// Eğer son yemek zamanı, ölüm süresinden fazlaysa, filozof öldü
			now = get_time_ms();
			if (now - last > data->args.time_to_die)
			{
				pthread_mutex_lock(&data->print_lock);
				printf("%ld %d died\n", now - data->start_time, data->philos[i].id);
				pthread_mutex_unlock(&data->print_lock);

				set_stop(data);    // bayrağı 1 yap
				return (NULL);     // monitor thread’i sonlandır
			}
			i++;
		}
		// Her filozof en az must_eat_count kadar yedi mi?
		if (data->args.must_eat_enabled)
		{
			int full = 0;
			int j = 0;
			while (j < data->args.number_of_philosophers)
			{
				// Her filozofun yemek sayısını kontrol et
				pthread_mutex_lock(&data->philos[j].meal_lock); 
				int eaten = data->philos[j].eat_count;
				pthread_mutex_unlock(&data->philos[j].meal_lock);

				// Eğer bir filozof yeterince yediyse, full sayısını artır
				if (eaten >= data->args.must_eat_count)
					full++;
				j++;
			}

			// Eğer tüm filozoflar yeterince yediyse, simülasyonu bitir
			if (full == data->args.number_of_philosophers)
			{
				printf("All philosophers have eaten %d times. Simulation is ending.\n", data->args.must_eat_count);
				set_stop(data);    // bayrağı 1 yap
				return (NULL);     // monitor thread’i sonlandır
			}
		}
		usleep(100); // çok sık kontrol etmesin diye küçük bekleme
	}
	return (NULL);
}