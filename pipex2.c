/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 20:09:08 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/03/26 20:36:47 by cmoura-p         ###   ########.fr       */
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
	//	[0] read
	//	[1] write
	int	fdx[2];
	int	fdy[2];
	char *name;
	int	arr[] = {3, 7, 11, 2, 5, 9};
	int arrsize;
	int	id;
	int	inicio;
	int fim;
	int	totalsum;

	arrsize = sizeof(arr) / sizeof(int);
	if (pipe(fdx) == -1 || pipe(fdy) == -1)
	{
		printf("Deu ruim nos PIPE\n");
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
		name = "child ";
	}
	else				// processo pai
	{
		inicio = arrsize / 2;
		fim = arrsize;
		name = "parent";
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
	printf("calculo parcial da soma %s - %d\n", name, sum);

	if (id == 0)
	{
		int sumfromparent;
		close(fdx[0]);
		close(fdy[1]);
		write(fdx[1], &sum, sizeof(sum));
		read(fdy[0], &sumfromparent, sizeof(sumfromparent));
		close(fdx[1]);
		close(fdy[0]);

		totalsum = sum + sumfromparent;
		printf("Eu sou o processo %s\n", name);
		printf("Meus numeros no pipe sao: %d + %d\n", sum, sumfromparent);
		printf("total no fork usando o pipe: %d\n", totalsum);
	}
	else
	{
		int sumfromchild;
		close(fdx[1]);
		close(fdy[0]);
		write(fdy[1], &sum, sizeof(sum));
		read(fdx[0], &sumfromchild, sizeof(sumfromchild));			
		close(fdy[1]);
		close(fdx[0]);

		totalsum = sum + sumfromchild;
		printf("Eu sou o processo %s\n", name);
		printf("Meus numeros no pipe sao: %d + %d\n", sum, sumfromchild);
		printf("total no fork usando o pipe: %d\n", totalsum);
		wait(NULL);
	}
	return (0);
}
