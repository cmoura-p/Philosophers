/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 15:18:09 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/03/26 20:42:00 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <pthread.h>

int	main(int argc, char **argv)
{
	int	fd[2];
	//	fd[0] read
	//	fd[1] write
	int arr[] =	{3, 4, 8, 1, 2, 10, 7};
	int arrsize;
	int	id;
	int inicio;
	int fim;
	int	r;
	int	w;

	arrsize = sizeof(arr) / sizeof(int);
	if (pipe(fd) == -1)
	{
		printf("Deu ruim no PIPE\n");
		return (1);
	}
	id = fork();		// criando um novo processo
	if (id == -1)
	{
		printf("Erro no FORK");
		return (2);
	}
	if (id == 0)		// processo filho
	{
		inicio = 0;
		fim = arrsize / 2;
	}
	else				// processo pai
	{
		inicio = arrsize / 2;
		fim = arrsize;
	}
	int sum;
	int i;

	sum = 0;
	i = inicio;
	while (i < fim)
	{
		sum += arr[i];
		i++;
	}
	printf("calculo parcial da soma %d\n", sum);

	if (id == 0)
	{
		close(fd[0]);
		write(fd[1], &sum, sizeof(sum));
		close(fd[1]);
	}
	else
	{
		int sumfromchild;
		close(fd[1]);
		read(fd[0], &sumfromchild, sizeof(sumfromchild));
		close(fd[0]);

		int	totalsum;
		totalsum = sum + sumfromchild;
		printf("total no fork usando o pipe: %d\n", totalsum);
		wait(NULL);
	}
	return (0);
}
