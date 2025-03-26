/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmoura-p <cmoura-p@students.42porto.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 15:18:09 by cmoura-p          #+#    #+#             */
/*   Updated: 2025/03/26 20:40:45 by cmoura-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// ver o json

// gcc -c -pthread main.c -o main

// CodeVault		- videos 1 a 5
// sobre fork
// creating process (child)
// waiting for a process to end (parent)


// CodeVault	- ver videos de forks and pipes(6, 7 e 8)
//				- principalmente o video 8, sobre FIFOs
// Communicating between process without "copying the memory over"
// ou seja, tenho uma memoria alocada dinamicamente
//			faco um fork e sobrescrevo a memoria
//			NAO eh isso que queremos
// o que seria se tivesse alguma informacao que queremos enviar do
// processo pai para o processo filho? Depois que tenha sio feito o fork
// SOLUCAO para isso: PIPE


// while (wait(NULL) != -1 || errno != ECHILD) {forma de esperar para todos
//												os processos que precisam terminar}
// #include <errno.h>

//				- ver videos de threads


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
		read(fd[0], &sumfromchild, sizeof(sumfromchild));			// quem le, le into
		close(fd[0]);

		int	totalsum;
		totalsum = sum + sumfromchild;
		printf("total no fork usando o pipe: %d\n", totalsum);
		wait(NULL);
	}
	return (0);
}



/* 	close(fd[0]);
	printf("Input(write) a number: ");
	scanf("%d", &w);
	if (write(fd[1], &w, sizeof(int)) == -1)
	{
		printf("Erro na gravacao do pipe");
		return (2);
	}
	close(fd[1]);
*/
/* 	close(fd[1]);
	if (read(fd[0], &r, sizeof(int)) == -1)
	{
		printf("Erro lendo do pipe");
		return (3);
	}
	printf("got from child process, number: %d\n", r);
	close(fd[0]);
*/
